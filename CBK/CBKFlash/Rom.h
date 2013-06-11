////////////////////////////////////////////////////////////////////
// Rom.h

#ifndef _ROM_H_
#define _ROM_H_

#if defined(CBKFLASH_DLL) // inside DLL
#   define CBKFLASH_API   __declspec(dllexport)
#else // outside DLL
#   define CBKFLASH_API   __declspec(dllimport)
#endif

#if defined(CBKFLASH_DLL)
#include "..\Common_lib\Rom\Model.h"
#else 
typedef void (*LogProc)(LPCSTR log);
#endif
#include "..\cbk_pkodll\RomChip.h"

#define _THROW_STOP_PRESSED(val)	if(m_pStopPressed&&(*m_pStopPressed)){pRomInterface->ClearOsBuf();throw(int)val;}

class RomInteractionInterface
{
public:
	virtual ~RomInteractionInterface() {};
	virtual void PlainMessageOut(char* pMessage) = 0;
	virtual bool ClearOsBuf() = 0;  // legacy
	virtual bool CleanChip() = 0;
	virtual bool CleanSector(ULONG index) = 0;
	virtual bool BlockRead(ULONG *block, ULONG adr, ULONG sizeW) = 0;
	virtual bool BlockWrite(ULONG *block, ULONG adr, ULONG sizeW) = 0;

	void MessageOut(char* pMessage, ...)
	{
		static char pmess[0x20000]; 
		memset(pmess,0,0x20000);

		va_list args;
		va_start(args, pMessage);
		vsprintf(pmess, pMessage, args);
		va_end(args);

		PlainMessageOut(pmess);
	}
};

class PkoRomInterface : public RomInteractionInterface
{
	//typedef void (*LogProc)(char* log);
private:
	CRomChip* pRomChip;
	CPko* pPko;
	LogProc pLogProc;
	bool highSpeed;
public:
	PkoRomInterface(CPko* p_Pko, int vmNumber, bool doSpeedSwitch, LogProc p_LogProc) : pPko(p_Pko), pLogProc(p_LogProc), highSpeed(doSpeedSwitch)
	{
		pPko->SwitchVM(VMs[vmNumber]);
		if (highSpeed && (pPko->ChangeRate(115200) == FALSE))
				throw ;

		pRomChip = GetRomChipInstance();
		if (pRomChip->Init(pPko, pLogProc) == FALSE)
			throw ; // TODO(hedger): throw blabla;
	};

	~PkoRomInterface()
	{ 
		FreeRomChipInstance(pRomChip);
		if (highSpeed && (pPko->ChangeRate(9600) == FALSE))
			throw ;
	};

	void PlainMessageOut(char* pMessage) override
	{
		pLogProc(pMessage);
	};

	bool ClearOsBuf() override
	{
		pRomChip->clearOsBuf();
		return true;
	};

	bool CleanChip() override
	{
		return (pRomChip->chipClean() != FALSE);
	};

	bool CleanSector(ULONG index) override
	{
		return (pRomChip->sectorClean(index) != FALSE);
	};

	bool BlockRead(ULONG *block, ULONG adr, ULONG sizeW) override
	{
		ULONG i=0;
	
		while(sizeW>0)
		{	
			if(!WordRead(block[i], adr)) return false;
			i++;
			adr+=4;
			sizeW--;
		}
		
		return true;
	};

	bool BlockWrite(ULONG *block, ULONG adr, ULONG sizeW) override
	{
		ULONG i=0;
		ULONG origSize = sizeW, prevSize = sizeW;
		time_t prevTime = time(NULL);
		MessageOut("Начало записи блока");
		while(sizeW>0)
		{
			if(!WordWrite(block[i], adr)) return false;
			i++;
			adr+=4;
			sizeW--;
			if ((sizeW % 100) == 0)
			{
				// FIXME(hedger): formatting 
				MessageOut("Выполнено %i%%, %i слов/сек", 
					(origSize - sizeW) * 100 / (origSize + 1),
					(prevSize - sizeW) / (time(NULL) - prevTime + 1)
				);

				prevTime = time(NULL);
				prevSize = sizeW;
			}
		}
		
		MessageOut("Завершено 100%%");
		return true;
	};
private:
	bool WordRead(ULONG &word, ULONG adr)
	{
		BOOL res = pRomChip->wordRead(word, adr);	
		if(!res)
			MessageOut("  #E> Ошибка чтения слова по адресу %.8X",adr); 

		return (res != FALSE);
	}

	////////////////////////////////////////////////////////////////////////////////
	bool WordWrite(ULONG word, ULONG adr)
	{
		BOOL res = pRomChip->wordWrite(word, adr);	
		if(!res)
			MessageOut("  #E> Ошибка записи слова по адресу %.8X",adr); 
			
		return (res != FALSE);
	}
};

class CBKFLASH_API CRom
{
// Construction
public:
	CRom(LogProc pLogProc, BOOL* pStopPressed);
	~CRom();

// Functions
public:
	BOOL	Init(RomInteractionInterface* pRom);

	BOOL	ModelOpen(LPCSTR  mName);
	BOOL	ModelClose();
	BOOL	IsModelOpened();

	BOOL	ChipClean();

	BOOL	SectorClean(ULONG index);
	ULONG	SectorRead(ULONG index, ULONG* &block);
	BOOL	SectorWrite(ULONG index);

	ULONG	SegmentRead(int index, ULONG* &block);
	BOOL	SegmentWrite(int index);
	
	ULONG	TopSegRead(ULONG* &block);
	BOOL	TopSegWrite();
	
	BOOL	ModelWrite();
	BOOL	ModelCompare(bool fast = false);
	BOOL	ModelSectorsClean();

	void	GetModelSectors(int *sectors);

#if defined(CBKFLASH_DLL)
protected:
	RomInteractionInterface* pRomInterface;

	ULONG	GetModelSegmentCount(){ return m_pModel->GetSegmentCount(); }
	ULONG	GetSectorCount(){ return CRomChip::getSectorCount(); /*pRomChip->getSectorCount();*/ }
	ULONG	GetSectorSize(){ return CRomChip::getSectorSize(); /*pRomChip->getSectorSize();*/ }
	ULONG	GetSectorAdr(ULONG index){ return CRomChip::getSectorAdr(index); /*pRomChip->getSectorAdr(index);*/ }

	int		GetErrCnt(){ return m_errCnt;}
	void	ResetErrCnt(){ m_errCnt=0;}

	void	GetSegmentSectors(int index, CArray<int,int> &sectList);
	void	GetTopSegSectors(CArray<int,int> &sectList);
	CSettings	GetModelSettings(){ return m_pModel->GetSettings(); }
	CProgram	GetModelSegment(int index){	return m_pModel->GetSegment(index);	}
	CString		GetModelName(){ return m_pModel->GetModelName(); }

// Members
public:
	BOOL*		m_pStopPressed;

protected:
	int			m_lastIndex;
	CModel*		m_pModel;
	//CWnd*		m_pOutWnd;
	LogProc		m_LogProc;
	int			m_errCnt;
#endif
};

CBKFLASH_API CRom*  GetRomInstance(LogProc pLogProc);
CBKFLASH_API void FreeRomInstance(CRom* ptr);

#endif


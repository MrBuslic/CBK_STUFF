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

class CBKFLASH_API RomInteractionInterface
{
public:
	virtual ~RomInteractionInterface() {};
	virtual void PlainMessageOut(char* pMessage) = 0;
	virtual bool ClearOsBuf() = 0;  // legacy
	virtual bool CleanChip() = 0;
	virtual bool CleanSector(ULONG index) = 0;
	virtual bool BlockRead(ULONG *block, ULONG adr, ULONG sizeW) = 0;
	virtual bool BlockWrite(ULONG *block, ULONG adr, ULONG sizeW) = 0;
	virtual bool CommitWriteOps() = 0;

	void MessageOut(char* pMessage, ...)
	{
		static char pmess[0x20000]; 
		memset(pmess, 0, 0x20000);

		va_list args;
		va_start(args, pMessage);
		vsprintf(pmess, pMessage, args);
		va_end(args);

		PlainMessageOut(pmess);
	}

	static const ULONG ROM_ADDRESS_MASK = 0x1FFFFFFF;
	static const ULONG ROM_SECTOR_COUNT = 8;
	static const ULONG ROM_SECTOR_SIZE  = 0x40000;
	static const ULONG ROM_ADDRESS_MIN  = 0x1FC00000;
	static const ULONG ROM_ADDRESS_MAX  = ROM_ADDRESS_MIN + ROM_SECTOR_COUNT * ROM_SECTOR_SIZE - 1;

	static void GetSectorBounds(const ULONG sectorId, ULONG& minAddr, ULONG& maxAddr)
	{
		if ((sectorId < 0) || (sectorId > 7))
			throw std::invalid_argument("Wrong sector ID");

		minAddr = ROM_ADDRESS_MIN + sectorId * ROM_SECTOR_SIZE;
		maxAddr = ROM_ADDRESS_MIN + (sectorId + 1) * ROM_SECTOR_SIZE - 1;
	}

	static int GetSectorByAddress(const ULONG addr)
	{
		if ((addr < ROM_ADDRESS_MIN) || (addr > ROM_ADDRESS_MAX))
			throw std::invalid_argument("Wrong address");

		return (addr - ROM_ADDRESS_MIN) / ROM_SECTOR_SIZE;
	}

	static ULONG PtoF(const ULONG progA);
};

class CBKFLASH_API PkoRomInterface : public RomInteractionInterface
{
	//typedef void (*LogProc)(char* log);
private:
	CRomChip* pRomChip;
	CPko* pPko;
	LogProc pLogProc;
	bool highSpeed;
public:
	PkoRomInterface(CPko* p_Pko, int vmNumber, bool doSpeedSwitch, LogProc p_LogProc);
	~PkoRomInterface();
	void PlainMessageOut(char* pMessage) override;
	bool ClearOsBuf() override;
	bool CleanChip() override;
	bool CleanSector(ULONG index) override;
	bool BlockRead(ULONG *block, ULONG adr, ULONG sizeW) override;
	bool BlockWrite(ULONG *block, ULONG adr, ULONG sizeW) override;
	bool CommitWriteOps() override;

private:
	bool WordRead(ULONG &word, ULONG adr);
	bool WordWrite(ULONG word, ULONG adr);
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
	BOOL	IsInit();
	BOOL	DeInit();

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
	int		GetModelDataSize();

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


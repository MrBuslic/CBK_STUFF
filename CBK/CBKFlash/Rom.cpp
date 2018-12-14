////////////////////////////////////////////////////////////////////////////////
// Rom.cpp

#include "stdafx.h"
#include "Rom.h"
#include <MMSystem.h>
#pragma comment (lib, "Winmm.lib")

PkoRomInterface::PkoRomInterface(CPko* p_Pko, int vmNumber, bool doSpeedSwitch, LogProc p_LogProc) : pPko(p_Pko), pLogProc(p_LogProc), highSpeed(doSpeedSwitch)
{
	pPko->SwitchVM(VMs[vmNumber]);
	if (highSpeed && (pPko->ChangeRate(115200) == FALSE))
	{
		MessageOut("Ошибка инициализации интерфейса ПКО (скорость)!");
		throw std::runtime_error("pko_err");
	}

	pRomChip = GetRomChipInstance();
	if (pRomChip->Init(pPko, pLogProc) == FALSE)
	{
		FreeRomChipInstance(pRomChip);
		MessageOut("Ошибка инициализации интерфейса ПКО (romChip)!");
		throw std::runtime_error("pko_err");
	}
};

PkoRomInterface::~PkoRomInterface()
{ 
	FreeRomChipInstance(pRomChip);
	if (highSpeed && (pPko->ChangeRate(9600, TRUE) == FALSE))
		MessageOut("Ошибка деинициализации интерфейса ПКО!");
};

void PkoRomInterface::PlainMessageOut(char* pMessage) 
{
	pLogProc(pMessage);
};

bool PkoRomInterface::ClearOsBuf() 
{
	pRomChip->clearOsBuf();
	return true;
};

bool PkoRomInterface::CleanChip() 
{
	return (pRomChip->chipClean() != FALSE);
};

bool PkoRomInterface::CleanSector(ULONG index) 
{
	return (pRomChip->sectorClean(index) != FALSE);
};

bool PkoRomInterface::BlockRead(ULONG *block, ULONG adr, ULONG sizeW) 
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

bool PkoRomInterface::BlockWrite(ULONG *block, ULONG adr, ULONG sizeW) 
{
	ULONG i=0;
	ULONG origSize = sizeW, prevSize = sizeW;
	DWORD prevTime = timeGetTime();
	MessageOut("Начало записи блока (%d байт)", sizeW * 4);
	while(sizeW>0)
	{
		if(!WordWrite(block[i], adr)) return false;
		i++;
		adr+=4;
		sizeW--;
		if ((sizeW % 100) == 0)
		{
			double approxSpeed = static_cast<double>(prevSize - sizeW) * 4 /*байт */ * 1000 /*мсек*/ / ((timeGetTime() - prevTime + 1) );
			if (approxSpeed * 5 < sizeW * 4) 
			{
				MessageOut("Блок: записано %i%%, %d байт/сек, осталось ~%d секунд", 
					(origSize - sizeW) * 100 / (origSize + 1),
					static_cast<int>(approxSpeed), 
					(sizeW * 4) / static_cast<int>(approxSpeed)
				);
			}
			else
			{
				MessageOut("Блок: записано %i%%, %d байт/сек", 
					(origSize - sizeW) * 100 / (origSize + 1),
					static_cast<int>(approxSpeed)	
				);
			};

			prevTime = timeGetTime();
			prevSize = sizeW;
		}
	}
		
	MessageOut("Завершено 100%%");
	return true;
};

bool PkoRomInterface::WordRead(ULONG &word, ULONG adr)
{
	BOOL res = pRomChip->wordRead(word, adr);	
	if(!res)
		MessageOut("  #E> Ошибка чтения слова по адресу %.8X",adr); 

	return (res != FALSE);
}

////////////////////////////////////////////////////////////////////////////////
bool PkoRomInterface::WordWrite(ULONG word, ULONG adr)
{
	BOOL res = pRomChip->wordWrite(word, adr);	
	if(!res)
		MessageOut("  #E> Ошибка записи слова по адресу %.8X",adr); 
			
	return (res != FALSE);
}

bool PkoRomInterface::CommitWriteOps()
{
	return true;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::ModelOpen(LPCSTR mName)
{
	BOOL res = FALSE;
	//pRomInterface->ClearOsBuf(); //pRomInterface may be null here 
// close model if it's opened
	if(IsModelOpened()) ModelClose();
// open model
	m_pModel = new CModel(m_LogProc,CModel::modeView);
	if(m_pModel->ModelOpen(mName)) res=TRUE;
	else{ delete m_pModel; m_pModel = NULL; }

	return res;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::ModelClose()
{
	if(m_pModel!=NULL)
	{
	//-------------------------------------------------------------	
		m_pModel->MessageOut("------------------------------------------------\n"
							 "Закрытие модели ПЗУ: %s",m_pModel->GetModelName());
	//-------------------------------------------------------------	
		delete m_pModel; m_pModel = NULL;
	}
	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::ChipClean()
{
//-------------------------------------------------------------		
	pRomInterface->MessageOut("Стирание ПЗУ . . . . .");
//-------------------------------------------------------------	
	BOOL res = pRomInterface->CleanChip();

//------------
	if(!res)
	{	pRomInterface->MessageOut("  #I> Невозможно стереть ПЗУ");
		m_errCnt++;	}
	else
		pRomInterface->MessageOut("  #I> Стирание ПЗУ окончено");
//------------

	return res;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::SectorClean(ULONG index)
{
//-------------------------------------------------------------	
	pRomInterface->MessageOut("Стирание сектора %lu . . . . .",index);
//-------------------------------------------------------------	
	pRomInterface->ClearOsBuf();
	BOOL res = pRomInterface->CleanSector(index);
	pRomInterface->ClearOsBuf();
//------------
	if(!res)
	{	pRomInterface->MessageOut("  #I> Невозможно стереть сектор %d",index);
		m_errCnt++;	}
	
//------------

	return res;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::SectorWrite(ULONG index)
{
	if(m_pModel==NULL) return TRUE;
//-------------------------------------------------------------	
	pRomInterface->MessageOut("Запись сектора %lu . . . . .",index);
//-------------------------------------------------------------	
	pRomInterface->ClearOsBuf();
	
	BOOL res = TRUE;
	CError err;
	BYTE* block=NULL;
	try
	{
// write data from model file to rom
	UINT hFile = m_pModel->GetModelHandle();
	ULONG sectAdr = GetSectorAdr(index);
	ULONG sectSizeB = GetSectorSize();	//size in bytes
	ULONG sectSizeW = sectSizeB/4;		//size in words

	CSettings set = m_pModel->GetSettings();
	ULONG offset = MODEL_HEADER_SIZE + sectAdr - set.RomGlobalBegin;

	block = new BYTE[sectSizeB]; memset(block,0,sectSizeB);

_THROW_STOP_PRESSED(1);
// get data from model file
	if(GetBlockFromFile(hFile,m_pModel->GetModelName(),
		offset,sectSizeB,block,&err))
	{
_THROW_STOP_PRESSED(1);
	// write data to rom
		if(!pRomInterface->BlockWrite((ULONG*)block,sectAdr,sectSizeW))
		{	res = FALSE; }
	}
	else
	{	pRomInterface->MessageOut("%s",err.GetErrStr());
		res = FALSE;	}
//------------
	if(!res)
		pRomInterface->MessageOut("  #I> Невозможно записать сектор %d",index);
	
	}
	catch(int)
	{
		pRomInterface->MessageOut("  #I> Запись модели ПРЕРВАНА пользователем");
	}

// clean data block		
	delete []block;
//------------
	pRomInterface->ClearOsBuf();
	return res;
}

////////////////////////////////////////////////////////////////////////////////
ULONG CRom::SectorRead(ULONG index, ULONG* &block)
{
//-------------------------------------------------------------	
	pRomInterface->MessageOut("Чтение сектора %lu . . . . .",index);
//-------------------------------------------------------------	

	ULONG size = 0;
// read sector data from rom
	ULONG sectAdr = GetSectorAdr(index);
	ULONG sectSizeW = GetSectorSize()/4;

	block = new ULONG[sectSizeW]; memset(block,0,4*sectSizeW);
	if(pRomInterface->BlockRead((ULONG*)block,sectAdr,sectSizeW)) size = sectSizeW;
	else { delete []block; block = NULL; }

	return size;
}

////////////////////////////////////////////////////////////////////////////////
ULONG CRom::SegmentRead(int i, ULONG* &block)
{
	if(m_pModel==NULL) return 0;
//-------------------------------------------------------------	
	pRomInterface->MessageOut("Чтение сегмента %lu . . . . .",i);
//-------------------------------------------------------------	
	ULONG size = 0;

// read segment
	ULONG segCount = m_pModel->GetSegmentCount();
	if(i>=0 && i<(int)segCount)
	{
	// get segment codes from rom
		ULONG segAdr = m_pModel->GetSegmentAdr(i);
		ULONG segSizeW = m_pModel->GetSegmentSize(i)/4;

		block = new ULONG[segSizeW]; memset(block,0,4*segSizeW);
		if(pRomInterface->BlockRead(block, segAdr, segSizeW)) size = segSizeW;
		else { delete [segSizeW]block; block = NULL; }
	}
	
	return size;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::SegmentWrite(int i)
{
	if(m_pModel==NULL) return TRUE;
//-------------------------------------------------------------
	pRomInterface->MessageOut("Запись сегмента %lu . . . . .",i);
//-------------------------------------------------------------
	pRomInterface->ClearOsBuf();

	BOOL res = FALSE;
	BYTE* segCodes = NULL;

	try
	{
// write segment
	ULONG segCount = m_pModel->GetSegmentCount();
	if(i>=0 && i<(int)segCount)
	{
		ULONG segAdr = m_pModel->GetSegmentAdr(i);

_THROW_STOP_PRESSED(1);
	// get codes from model		
		ULONG segSizeW = m_pModel->GetSegmentCodes(i, segCodes)/4;

_THROW_STOP_PRESSED(1);
	// write codes to rom
		if(pRomInterface->BlockWrite((ULONG*)segCodes, segAdr, segSizeW)) res = TRUE;
	}
//------------
	if(!res)
		pRomInterface->MessageOut("  #I> Невозможно записать сегмент %d",i);
		
	}
	catch(int)
	{
		pRomInterface->MessageOut("  #I> Запись сегмента ПРЕРВАНА пользователем");
	}

//------------
	if(segCodes!=NULL) delete []segCodes;

	pRomInterface->ClearOsBuf();
	return res;
}

////////////////////////////////////////////////////////////////////////////////
void CRom::GetSegmentSectors(int index, CArray<int,int> &sectList)
{
	if(m_pModel==NULL) return;
	if(m_pModel->GetSegment(index).m_opseg.IsReserve()) return;	//резерв

// 1. Get segment address and size
	ULONG segAdr = (m_pModel->GetSegmentAdr(index))&(0x1FFFFFFF) - GetSectorAdr(0)&(0x1FFFFFFF);
	ULONG segSize = m_pModel->GetSegmentSize(index);

// 2. Get sector size
	ULONG sectSize = GetSectorSize();

// 3. Get sectors
	int fi = segAdr/sectSize;				// first index
	int li = (segAdr+segSize-1)/sectSize;	// last index

	while(li>=fi) sectList.InsertAt(0,li--);
}

////////////////////////////////////////////////////////////////////////////////
void CRom::GetTopSegSectors(CArray<int,int> &sectList)
{
	if(m_pModel==NULL) return;

// 1. Get segment address and size
	ULONG tsAdr = (m_pModel->GetTopSegAdr())&(0x1FFFFFFF) - GetSectorAdr(0)&(0x1FFFFFFF);
	ULONG tsSize = m_pModel->GetTopSegSize();

// 2. Get sector size
	ULONG sectSize = GetSectorSize();

// 3. Get sectors
	int fi = tsAdr/sectSize;				// first index
	int li = (tsAdr+tsSize-1)/sectSize;		// last index

	while(li>=fi) sectList.InsertAt(0,li--);
}


////////////////////////////////////////////////////////////////////////////////
void CRom::GetModelSectors(int *sectors)
{
	pRomInterface->MessageOut("Определение секторов модели");

	if(m_pModel==NULL || sectors==NULL) return;

//segments
	CArray<int,int> sectLst;
	int cntSeg = m_pModel->GetSegmentCount();
	for(int i=0;i<cntSeg;i++)
	{	sectLst.RemoveAll();
		GetSegmentSectors(i,sectLst);
		int cntSect = sectLst.GetSize();
		for(int j=0;j<cntSect;j++) sectors[sectLst[j]]=1;
	}
//topseg
	sectLst.RemoveAll();
	GetTopSegSectors(sectLst);
	int cntSect = sectLst.GetSize();
	for(int j=0;j<cntSect;j++) sectors[sectLst[j]]=1;
}
////////////////////////////////////////////////////////////////////////////////

int CRom::GetModelDataSize()
{
	int ret = 0;
	if(m_pModel==NULL) return 0;
//-------------------------------------------------------------	
	pRomInterface->MessageOut("Расчёт размера модели . . . . .");

	ULONG segCount = m_pModel->GetSegmentCount();
	for(ULONG i=0; i<segCount; i++)
	{
_THROW_STOP_PRESSED(1);
		CProgram cp = m_pModel->GetSegment(i);
		BOOL wasW=FALSE;
		for(ULONG j=0;j<i;j++)
			if(cp==m_pModel->GetSegment(j))
			{	wasW=TRUE; break;	}
		if(wasW)
		{	pRomInterface->MessageOut("Запись сегмента %lu (уже был записан)",i);
			continue;	}
		
		ret += cp.GetTextDataSize();
	}

	ULONG tsBlockSizeW = ((m_pModel->GetSegmentCount() + 1)*sizeof(OPSEG))/4; 

	return ret + tsBlockSizeW;
}

////////////////////////////////////////////////////////////////////////////////
ULONG CRom::TopSegRead(ULONG* &block)
{
	if(m_pModel==NULL) return 0;
//-------------------------------------------------------------	
	pRomInterface->MessageOut("Чтение ТОПСЕГ . . . . .");
//-------------------------------------------------------------	

	ULONG size = 0;
	ULONG tsBlockSizeW = ((m_pModel->GetSegmentCount() + 1)*sizeof(OPSEG))/4; 

	block = new ULONG[tsBlockSizeW]; memset(block,0,4*tsBlockSizeW);
	if(pRomInterface->BlockRead(block, m_pModel->GetTopSegAdr(), tsBlockSizeW)) size = tsBlockSizeW;
	else { delete [tsBlockSizeW]block; block = NULL; }

	return size;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::TopSegWrite()
{
	if(m_pModel==NULL) return TRUE;
//-------------------------------------------------------------	
	pRomInterface->MessageOut("Запись ТОПСЕГ . . . . .");
//-------------------------------------------------------------
	pRomInterface->ClearOsBuf();

	BOOL res = FALSE;
	BYTE* tsCodes = NULL;

	try
	{
_THROW_STOP_PRESSED(1);
// get codes	
	ULONG tsBlockSizeW = m_pModel->GetTopSegCodes(tsCodes)/4;

_THROW_STOP_PRESSED(1);
// write codes
	if(pRomInterface->BlockWrite((ULONG*)tsCodes, m_pModel->GetTopSegAdr(), tsBlockSizeW)) res = TRUE;	
//------------
	if(!res)
		pRomInterface->MessageOut("  #I> Невозможно записать ТОПСЕГ");
	
//------------	
	}
	catch(int)
	{
		pRomInterface->MessageOut("  #I> Запись ТопСег ПРЕРВАНА пользователем");
	}

	if(tsCodes!=NULL) delete []tsCodes;
	pRomInterface->ClearOsBuf();
	return res;
//-------------------------------------------------------------	
	pRomInterface->MessageOut("Запись ТОПСЕГ завершена");
//-------------------------------------------------------------
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::ModelWrite()
{
	if(m_pModel==NULL) return TRUE;
//-------------------------------------------------------------	
	pRomInterface->MessageOut("Запись модели . . . . .");
//-------------------------------------------------------------	
	pRomInterface->ClearOsBuf();
	
	BOOL res = TRUE;
	try
	{
// write segments
	ULONG segCount = m_pModel->GetSegmentCount();
	for(ULONG i=0; i<segCount; i++)
	{
_THROW_STOP_PRESSED(1);
		CProgram cp = m_pModel->GetSegment(i);
		BOOL wasW=FALSE;
		for(ULONG j=0;j<i;j++)
			if(cp==m_pModel->GetSegment(j))
			{	wasW=TRUE; break;	}
		if(wasW)
		{	pRomInterface->MessageOut("Запись сегмента %lu (уже был записан)",i);
			continue;	}
		
		if(!SegmentWrite(i)) res = FALSE;
	}

	_THROW_STOP_PRESSED(1);

	res = (res && pRomInterface->CommitWriteOps());
	if(!res)
		pRomInterface->MessageOut("  #I> Не удалось выполнить запись");	

	_THROW_STOP_PRESSED(1);

// write TopSeg

	res = (res && TopSegWrite());
	if(!res)
		pRomInterface->MessageOut("  #I> Невозможно записать модель");	
//------------
	}
	catch(int)
	{
		pRomInterface->MessageOut("  #I> Запись модели ПРЕРВАНА пользователем");
	}	

	pRomInterface->ClearOsBuf();
	pRomInterface->MessageOut("  #I> Запись модели завершена");	
	return res;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::ModelCompare(bool fast)
{
	if(m_pModel==NULL) return TRUE;
//-------------------------------------------------------------	
	pRomInterface->MessageOut("Сравнение модели и содержимого ПЗУ . . . . .");
//-------------------------------------------------------------
	pRomInterface->ClearOsBuf();
	
	BOOL res = TRUE;
	BYTE* tsBlockInModel = NULL;
	ULONG* tsBlockInRom = NULL;
	BYTE* segCodesInModel = NULL;
	ULONG* segCodesInRom = NULL;
	
	try
	{
// Check TopSeg
//------------
	pRomInterface->MessageOut("Сравнение ТОПСЕГ");
//------------

_THROW_STOP_PRESSED(1);
// get topseg data and control sum from model
	ULONG tsInModelSizeW = m_pModel->GetTopSegCodes(tsBlockInModel)/4;
	ULONG tsBlockInModelCS = GetCsum(tsBlockInModel,tsInModelSizeW*4);

_THROW_STOP_PRESSED(1);
// get topseg data and control sum from rom
	ULONG tsInRomSizeW = TopSegRead(tsBlockInRom);
	ULONG tsBlockInRomCS = GetCsum((BYTE*)tsBlockInRom,tsInRomSizeW*4);

_THROW_STOP_PRESSED(1);
// compare CS
	if(tsBlockInModelCS != tsBlockInRomCS)
	{
		pRomInterface->MessageOut("  #I> ТОПСЕГ: Не совпадают");
		res = FALSE;

	// Compare word with word
		ULONG stopCount = 0xFFFFFFFF;
		ULONG* pBlockInModel = (ULONG*)(&tsBlockInModel[0]);
		ULONG tsAdr = m_pModel->GetTopSegAdr();
		ULONG count = (tsInModelSizeW<tsInRomSizeW) ? tsInModelSizeW:tsInRomSizeW;
		for(ULONG j=0; j<count; j++)
		{
_THROW_STOP_PRESSED(1);
			if(pBlockInModel[j]!=tsBlockInRom[j])
			{
				CString str;
				str.Format( "   Отличие по адресу 0x%.8X Модель: 0x%.8X\n"
							"                                   ПЗУ: 0x%.8X"
										,tsAdr + j*4,pBlockInModel[j],tsBlockInRom[j]);
				pRomInterface->MessageOut(str.GetBuffer());
				if((--stopCount)==0)
				{	pRomInterface->MessageOut("   . . . . . . . . . . . . . . . . ."); break; }
			}				
		}
	}

// delete blocks
	if(tsBlockInRom!=NULL){ delete []tsBlockInRom; tsBlockInRom=NULL;}
	if(tsBlockInModel!=NULL){ delete []tsBlockInModel; tsBlockInModel=NULL;}

_THROW_STOP_PRESSED(1);
//------------------------------------
// Check Segments
	if(res && !fast)	// if TopSeg is good
	{
		ULONG segCount = m_pModel->GetSegmentCount();
		for(ULONG i=0; i<segCount; i++)
		{
_THROW_STOP_PRESSED(1);
		//------------
			CProgram cp = m_pModel->GetSegment(i);
			BOOL wasC=FALSE;
			for(ULONG j=0;j<i;j++)
			{	if(cp==m_pModel->GetSegment(j))
				{	wasC=TRUE; break;	}}
			if(wasC)
			{	pRomInterface->MessageOut("Сравнение сегмента %lu (уже был проверен)",i);
				continue;	}

		//------------
			pRomInterface->MessageOut("Сравнение сегмента(%lu)",i);

		// get segment codes and CS from model
			ULONG segInModelSizeW = m_pModel->GetSegmentCodes(i, segCodesInModel)/4;
			ULONG segCodesInModelCS = GetCsum(segCodesInModel,segInModelSizeW*4);

		// get segment codes and CS from rom
			ULONG segInRomSizeW = SegmentRead(i,segCodesInRom);
			ULONG segCodesInRomCS = GetCsum((BYTE*)segCodesInRom,segInRomSizeW*4);
		
		// compare CS
			if(segCodesInModelCS != segCodesInRomCS)
			{
				pRomInterface->MessageOut("  #I> Сегменты(%lu): Не совпадают",i);
				res = FALSE;
				
			// Compare word with word
				ULONG stopCount = 50;
				ULONG* psegCodesInModel = (ULONG*)(&segCodesInModel[0]);
				ULONG segAdr = m_pModel->GetSegmentAdr(i);
				ULONG count = (segInModelSizeW<segInRomSizeW) ? segInModelSizeW:segInRomSizeW;
				for(ULONG j=0; j<count; j++)
				{
					if(psegCodesInModel[j]!=segCodesInRom[j])
					{
						CString str;
						str.Format( "   Отличие по адресу 0x%.8X Модель: 0x%.8X\n"
									"                                   ПЗУ: 0x%.8X",
									segAdr + j*4,
									psegCodesInModel[j],segCodesInRom[j]);
						pRomInterface->MessageOut(str.GetBuffer());
						if((--stopCount)==0)
						{	pRomInterface->MessageOut("   . . . . . . . . . . . . . . . . ."); break; }
					}				
				}				
			}

		// delete code blocks
			if(segCodesInModel!=NULL){ delete[]segCodesInModel; segCodesInModel=NULL;}
			if(segCodesInRom!=NULL){ delete[]segCodesInRom; segCodesInRom=NULL;}
		// выход из цикла сравнения сегментов
			if(!res) break;
		}
	}
//---------------------
	if(!res) pRomInterface->MessageOut("  #I> Модель и содержимое ПЗУ не совпадают.");
	else pRomInterface->MessageOut("  #I> Модель и содержимое ПЗУ совпадают.");
//---------------------
	}
	catch(int)
	{
		pRomInterface->MessageOut("  #I> Сравнение модели ПРЕРВАНО пользователем");
	}
	pRomInterface->ClearOsBuf();

	return res;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
BOOL CRom::ModelSectorsClean()
{
	if(m_pModel==NULL) return TRUE;

	BOOL res = TRUE;
//-------------------------------------------------------------	
	pRomInterface->MessageOut("Стирание секторов занятых моделью");
//-------------------------------------------------------------
	pRomInterface->ClearOsBuf();

	int cnt = GetSectorCount();
	int* sect = new int[cnt]; memset(sect,0,cnt*sizeof(int));
	
	GetModelSectors(sect);
	for(int i=0;i<cnt;i++)
	{	if(sect[i]!=0)
			if(!SectorClean(i)) res = FALSE;
	}
	if(sect) delete sect;
	pRomInterface->ClearOsBuf();
	return res;
}

BOOL CRom::IsInit()
{
	return (pRomInterface==NULL) ? FALSE : TRUE;
}

BOOL CRom::DeInit()
{
	pRomInterface = NULL;
	return TRUE;
};

BOOL	CRom::Init(RomInteractionInterface* pRom)
{
	//-------------------------------------------------------------	
	//MessageOut("Инициализация канала обмена %s",port->GetPortName());
	//-------------------------------------------------------------	
	//LoadLibAndGetPtrs();
	pRomInterface = pRom;
	pRomInterface->MessageOut("Выбран новый канала обмена");
	//------------
	return TRUE;
}

BOOL	CRom::IsModelOpened()
{ 
	return (m_pModel==NULL) ? FALSE: TRUE; 
}


CRom::CRom(LogProc pLogProc, BOOL* pStopPressed)
{
	//CWnd* pOutWnd = (CWnd*)pvOutWnd;
	//m_pOutWnd = pOutWnd;
	m_LogProc = pLogProc;
	m_pModel = NULL;
	m_pStopPressed=pStopPressed;
	m_errCnt=0;
	//pRomChip = GetRomChipInstance();//new CRomChip();
	pRomInterface = NULL;
}

CRom::~CRom()
{
	if(m_pModel!=NULL) 
		delete m_pModel;
	//if (pRomChip->resetPKO)
	//pRomChip->PkoDeInit();
	//delete pRomChip;
	//FreeRomChipInstance(pRomChip);
}


CBKFLASH_API CRom* GetRomInstance(LogProc pLogProc)
{
	//static CRom rom(pLogProc, NULL);
	//return &rom;

	return (new CRom(pLogProc, NULL));
}

CBKFLASH_API void FreeRomInstance(CRom* ptr)
{
	delete ptr;
	ptr = NULL;
}


ULONG RomInteractionInterface::PtoF(const ULONG progA)
{
	return ::PtoF(progA);
}

#include "stdafx.h"

#include "sharedmem.h"
#include "visawrap.h"

MemMapClient* mclient = NULL;
bool bCleanRun = false;

void BuildVXIAddr(short* ptr, int idx, char* dest)
{	
	short devInfo = ptr[idx];
	short vxiMaster = devInfo & 0xFF;
	short vxiId		= (devInfo & 0xFF00) >> 8;
	sprintf(dest, "VXI%i::%i::INSTR\0", vxiMaster, vxiId);
	//MessageBox(0, dest, "Device", 32);
};

void MemInit()
{
	mclient = new MemMapClient();
	try
	{
		if (!mclient->Init())
			return;
	}
	catch(std::exception e)
	{
		MessageBox(NULL, e.what(), "Автономный режим", 32); //"Не установлена связь с КПА!"
		return;
	}
	Sleep(100);
	mclient->TxMsg()->Clear();
	mclient->TxMsg()->bStart = true;
	mclient->TxMsg()->SetMessage("Hello!");
	mclient->PostData();
	bool valid = false;
	for (int i=0; i<5; i++)
	{
		if (mclient->GetData(4000))
		{
			VisaWrapper::s_bUseAutodetect = false;
			short* sptr = (short* ) &mclient->RxMsg()->data;
			BuildVXIAddr(sptr, 0, VisaWrapper::PkoDev);
			BuildVXIAddr(sptr, 1, VisaWrapper::FoiDev);
			BuildVXIAddr(sptr, 2, VisaWrapper::MezDev);
			valid = true;
			break;
		};
	};
	if (!valid)
	{
		MessageBox(NULL, "Ошибка начального обмена", "Автономный режим", 32);
		return;
	}
	else
	{
		mclient->TxMsg()->Clear();
		mclient->TxMsg()->bSuccess = true;
		mclient->PostData();
	};
};

extern CString StartTimestamp;
void MemDeInit()
{
	if (mclient && mclient->IsValid())
	{
		mclient->TxMsg()->Clear();
		mclient->TxMsg()->bFinal = true;
		mclient->TxMsg()->bSuccess = false;
		mclient->TxMsg()->m_code = DBG_TERM;
		mclient->TxMsg()->SetMessage(StartTimestamp.GetBuffer());
		mclient->PostData();
		delete mclient;
	}
};

void Ping()
{

};
#include "stdafx.h"

#include "sharedmem.h"
#include "visawrap.h"

MemMapClient* mclient = NULL;
bool bCleanRun = false;

DWORD WINAPI KeepAliveThread(LPVOID)
{
	while(1)
	{
		if (mclient && mclient->IsValid())
		{
			mclient->TxMsg()->Clear();
			mclient->TxMsg()->m_code = DBG_KEEPALIVE;
			mclient->PostData();			
		};
		Sleep(1000);
	};
	return 0;
};

void MemInit()
{
	mclient = new MemMapClient();
	try
	{
		if (!mclient->Init())
		{
			MessageBox(NULL, "Не установлена связь", "Автономный режим", 32); //
			return;
		}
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
			int* sptr = (int*) &mclient->RxMsg()->data;
			
			CString otl;
			otl.Format("*0x%X, 0x%X, 0x%X, 0x%X, 0x%X*\n", sptr[0], sptr[1], sptr[2], sptr[3], sptr[4]);
			OutputDebugString(otl.GetString());
			
			VisaWrapper::s_PkoDev.Init(sptr[0]);
			VisaWrapper::s_FoiDev.Init(sptr[1]);
			VisaWrapper::s_MezDev_MFSK_pw.Init(sptr[2]);
			VisaWrapper::s_MezDev_MFSK_hold.Init(sptr[3]);
			VisaWrapper::s_MezDev_MDS.Init(sptr[4]);
			//BuildVXIAddr(sptr, 0, VisaWrapper::s_PkoDev);
			//BuildVXIAddr(sptr, 1, VisaWrapper::s_FoiDev);
			//BuildVXIAddr(sptr, 2, VisaWrapper::s_MezDev_MFSK);
			//BuildVXIAddr(sptr, 3, VisaWrapper::s_MezDev_MDS);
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

		CreateThread(NULL, NULL, &KeepAliveThread, NULL, NULL, NULL);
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
		mclient = NULL;
	}
};
#include "stdafx.h"
#include "visawrap.h"

#include <UNMBase.h>
#include <unmfsk24.h>
#include <unfoi.h>
#include <Vtvm6068.h>
extern "C"
{
	#include <unmds32.h>
}

void MyLogProc(LPCSTR str)
{
	prmdier(CString(str));
}

char VisaWrapper::PkoDev[255] = "VXI0::8::INSTR";
char VisaWrapper::MezDev[255] = "\0";
char VisaWrapper::FoiDev[255] = "\0";
bool VisaWrapper::s_bUseAutodetect = true;

#define HW_AUTODETECT

VisaWrapper::VisaWrapper() : m_pPKO(NULL)
{
	m_pPKO = GetPkoInstance(MyLogProc, true);

//#ifdef HW_AUTODETECT
	try
	{
		if (s_bUseAutodetect)
		{
			prmdier("ОБНАРУЖЕНИЕ УСТРОЙСТВ");
			m_pPKO->InitPko("VXI0::8::INSTR"); // vtvm6068_MODEL_CODE
			DevList devNames = EnumSlots();
			for (DevList::iterator itr = devNames.begin(); itr!= devNames.end(); ++itr)
			{
				if (!m_MezDev.get() && (itr->second == UNMBASE_MODEL_CODE))
				{
					MBaseFabric::OBJ_PTR base = MBaseFabric::GetInstance(itr->first);
					if (base.get() && base->GetMDS())
						m_MezDev = base;
				}
				else if (!m_FoiDev.get() && (itr->second == UNFOI_MODEL_CODE))
				{
					FOIFabric::OBJ_PTR base = FOIFabric::GetInstance(itr->first);
					if (base.get())
						m_FoiDev = base;
				}
				else if (!m_pPKO && (itr->second == vtvm6068_MODEL_CODE))
				{
					//m_pPKO->InitPko(itr->first.data());
				}
				//prmdier(CString((*itr).c_str()));
				//MBase base(*itr);
			}
		}
//	#else
		else
		{
			prmdier("ПОЛУЧЕНИЕ КОНФИГУРАЦИИ");
			if (!strlen(PkoDev) || !strlen(MezDev) || !strlen(FoiDev))
			{
				prmdier("Ошибка: не задана конфигурация оборудования.");
				return;
			}
			CString temp;
			temp.Format("FOI: %s, MEZ: %s, PKO: %s", FoiDev, MezDev, PkoDev);
			prmdier(temp);

			m_pPKO->InitPko(PkoDev);// FIXME "VXI0::8::INSTR"
			m_MezDev = MBaseFabric::GetInstance(std::string(MezDev));
			m_FoiDev = FOIFabric::GetInstance(std::string(FoiDev));
		}
//	#endif
	}
	catch(VISA_Err e)
	{
		CString tmp;
		tmp.Format("err=%s, code=0x%X", e.what(), e.code);
		prmdier(tmp);
	};

	if (!m_MezDev.get())
		prmdier("Ошибка обнаружения: мезонины не найдены.");
	if (!m_FoiDev.get())
		prmdier("Ошибка обнаружения: модуль ФОИ не найден.");
};

VisaWrapper::~VisaWrapper()
{
	if (m_pPKO)
		FreePkoInstance(m_pPKO);
};

CPko* VisaWrapper::GetPko()
{
	return m_pPKO;
};

void VisaWrapper::test()
{
	try
	{
		CString temp;
		temp.Format("Телеметрия: 0x%X", Teledata());
		prmdier(temp);
		MFSKDev* dev2 = m_MezDev->GetMFSK();
		prmdier("Замыкание пары 1");
		dev2->PulseChannel(1,1000);
		prmdier("Пара 1 разомкнута.");
		prmdier("Замыкание пары 2");
		dev2->PulseChannel(2,1000);
		prmdier("Пара 2 разомкнута.");
		//prmdier("Замыкание пар 4,2,1");
		//PulseChannels(0xFFFFFFF);
		//int arr[] = {4,2,1};
		//PulseChannels(arr);
		//prmdier("Пары 4,2,1 разомкнуты.");
	}
	catch(VISA_Err e)
	{
		prmdier(e.what() );
	}
};

bool VisaWrapper::IsValid()
{

	return (m_MezDev.get() && m_FoiDev.get() && m_pPKO);
};

int VisaWrapper::Teledata()
{
	return m_MezDev->GetMDS()->GetTelemetry();
};

bool VisaWrapper::ChannelState(int num) // remove?
{
	assert((num>0) && (num<=32));
	return m_MezDev->GetMFSK()->PollChannel(num);
};

bool VisaWrapper::PulseChannels(int chanMask, int time)
{
	try
	{
		return m_MezDev->GetMFSK()->PulseChannels(chanMask, time);
	}
	catch(VISA_Err e)
	{
		prmdier(e.what());
		return false;
	}
};

bool VisaWrapper::VMState(eCBK_VM vm)
{
	try
	{
		return ((m_MezDev->GetMDS()->GetTelemetry() & (1 << ChannelResolver::TelemetryChan(vm))) != 0);
	}
	catch(VISA_Err e)
	{
		prmdier(e.what());
		return false;
	}
};

bool VisaWrapper::VMMaskOn(UINT mask)
{
	try
	{
		int controlMask = 0;
		for (int i=0; i<CBK_VM_COUNT; i++)
		{
			if (mask & VMs[i])
				controlMask |= (1 << ChannelResolver::ControlOnChan(VMs[i]));
		}

		return PulseChannels(controlMask, ControlDelay);
	}
	catch(VISA_Err e)
	{
		prmdier(e.what());
		return false;
	}
};

bool VisaWrapper::VMMaskOff(UINT mask)
{
	try
	{
		int controlMask = 0;
		for (int i=0; i<CBK_VM_COUNT; i++)
		{
			if (mask & VMs[i])
				controlMask |= (1 << ChannelResolver::ControlOnChan(VMs[i]));
		}

		return PulseChannels(controlMask, ControlDelay);
	}
	catch(VISA_Err e)
	{
		prmdier(e.what());
		return false;
	}
};


bool VisaWrapper::CBKOn()
{
	return PulseChannels(1 << ChannelResolver::ControlOnChan(VM0) | 
						 1 << ChannelResolver::ControlOnChan(VM1) | 
						 1 << ChannelResolver::ControlOnChan(VM2) | 
						 1 << ChannelResolver::ControlOnChan(VM3),
						 ControlDelay);
};

bool VisaWrapper::CBKOff()
{
	return PulseChannels(1 << ChannelResolver::ControlOffChan(VM0) | 
						 1 << ChannelResolver::ControlOffChan(VM1) | 
						 1 << ChannelResolver::ControlOffChan(VM2) | 
						 1 << ChannelResolver::ControlOffChan(VM3),
						 ControlDelay);
};

bool VisaWrapper::SetHold(UINT mask)
{
	try
	{
		for (int i=0; i<CBK_VM_COUNT; i++)
		{
			if (mask & VMs[i])
				m_MezDev->GetMFSK()->SetChannel(ChannelResolver::ControlHoldChan(VMs[i]));
			else
				m_MezDev->GetMFSK()->UnsetChannel(ChannelResolver::ControlHoldChan(VMs[i]));
		}
		return true;
	}
	catch(VISA_Err e)
	{
		prmdier(e.what());
		return false;
	}
};

bool VisaWrapper::HoldOn(eCBK_VM vm)
{
	try
	{
		return (m_MezDev->GetMFSK()->SetChannel(ChannelResolver::ControlHoldChan(vm)));
	}
	catch(VISA_Err e)
	{
		prmdier(e.what());
		return false;
	}
};

bool VisaWrapper::HoldOff(eCBK_VM vm)
{
	try
	{
		return (m_MezDev->GetMFSK()->UnsetChannel(ChannelResolver::ControlHoldChan(vm)));
	}
	catch(VISA_Err e)
	{
		prmdier(e.what());
		return false;
	}
};

bool VisaWrapper::FOIInterrupt(int n, int line, double u, double t)
{
	try
	{
		return this->m_FoiDev->Interrupt(n, line, u, t);
	}
	catch(VISA_Err e)
	{
		prmdier(e.what());
		return false;
	}
}

bool VisaWrapper::Interrupt(int chanNum, double u, double t)
{
	int intChan = chanNum % 16;// / 2; // maps 0..31 to 0-15
	//int foiLine = 3;
	//int foiLine = (chanNum % 2) ? FOI_CHANMODE_RESERVE : FOI_CHANMODE_MAIN; // TODO: test
	int foiLine = chanNum / 16 + 1;
	int foiChan = ChannelResolver::InterruptChan(intChan);
	if (!foiChan)
		return false; // TODO: warn?
	CString tmp;
	tmp.Format("FOI CH#=%i, line mode=%i", foiChan, foiLine);
	prmdier(tmp);
	return FOIInterrupt(foiChan, foiLine, u/1000, t/1000);
};

const float VisaWrapper::default_duration = 4.5f;
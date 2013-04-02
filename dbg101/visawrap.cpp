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
	//static char temp_buf[2048]; 
	//wchar_t* wstr = (wchar_t*)str;
	//wcstombs(temp_buf, wstr, wcslen(wstr));
	//prmdier(CString(temp_buf));
	prmdier(CString(str));
}

VisaWrapper::DeviceLocation VisaWrapper::s_PkoDev("VXI0::8::INSTR"); 
VisaWrapper::DeviceLocation VisaWrapper::s_MezDev_MFSK_pw; 
VisaWrapper::DeviceLocation VisaWrapper::s_MezDev_MFSK_hold; 
VisaWrapper::DeviceLocation VisaWrapper::s_MezDev_MDS; 
VisaWrapper::DeviceLocation VisaWrapper::s_FoiDev; 
bool VisaWrapper::s_bUseAutodetect = true;

bool FileExists(const char* fname)
{
	FILE* f = fopen(fname, "r");
	if (!f)
		return false;
	fclose(f);
	return true;
};

bool VisaWrapper::InitFromConfig()
{
	if (!strlen(s_PkoDev.m_sVXIAddr) || 
		!strlen(s_MezDev_MFSK_pw.m_sVXIAddr) || 
		!strlen(s_MezDev_MFSK_hold.m_sVXIAddr) || 
		!strlen(s_MezDev_MDS.m_sVXIAddr) || 
		!strlen(s_FoiDev.m_sVXIAddr))
	{
		prmdier("Ошибка: не задана конфигурация оборудования.");
		return false;
	}

	CString temp;
	temp.Format("FOI: %s, MFSK (pw): %s / slot %i, MFSK (hold): %s / slot %i, MDS: %s / slot %i, PKO: %s", 
		s_FoiDev.m_sVXIAddr, 
		s_MezDev_MFSK_pw.m_sVXIAddr, s_MezDev_MFSK_pw.m_iSlot,
		s_MezDev_MFSK_hold.m_sVXIAddr, s_MezDev_MFSK_hold.m_iSlot,
		s_MezDev_MDS.m_sVXIAddr, s_MezDev_MDS.m_iSlot,
		s_PkoDev.m_sVXIAddr);
	prmdier(temp);

	m_pPKO->InitPko(s_PkoDev.m_sVXIAddr);// FIXME "VXI0::8::INSTR"
	m_FoiDev = FOIFabric::GetInstance(s_FoiDev.m_sVXIAddr);

	m_MezDev_MDS = MBaseFabric::GetInstance(s_MezDev_MDS.m_sVXIAddr);
	if (!m_MezDev_MDS ||
		!m_MezDev_MDS->InitModule(s_MezDev_MDS.m_iSlot, roleMDS))
		throw VISA_Err("Ошибка инициализации мезонина МДС", 0);

	m_MezDev_MFSK = MBaseFabric::GetInstance(s_MezDev_MFSK_hold.m_sVXIAddr);
	if (!m_MezDev_MFSK ||
		!m_MezDev_MFSK->InitModule(s_MezDev_MFSK_hold.m_iSlot, roleMFSK_hold) || 
		!m_MezDev_MFSK->InitModule(s_MezDev_MFSK_pw.m_iSlot, roleMFSK_pw))
		throw VISA_Err("Ошибка инициализации мезонина МФСК", 0);

	return true;
};

VisaWrapper::VisaWrapper() : m_pPKO(NULL), m_bValid(true)
{
	m_pPKO = GetPkoInstance(MyLogProc, true);

	try
	{
		if (s_bUseAutodetect)
		{
			char path[255];
			GetCurrentDirectory(255, path);
			strcat(path, "\\mvisa.ini");

			if (FileExists(path))
			{
				prmdier("Чтение конфигурации");
				char readBuf[255], readBuf2[255];

				GetPrivateProfileString("hardware", "MFSK_hold", "", readBuf, 255, path);
				GetPrivateProfileString("hardware", "MFSK_hold_slot", "", readBuf2, 255, path);
				s_MezDev_MFSK_hold.Init(readBuf, atoi(readBuf2));

				GetPrivateProfileString("hardware", "MFSK_pw", "", readBuf, 255, path);
				GetPrivateProfileString("hardware", "MFSK_pw_slot", "", readBuf2, 255, path);
				s_MezDev_MFSK_pw.Init(readBuf, atoi(readBuf2));

				GetPrivateProfileString("hardware", "MDS", "", readBuf, 255, path);
				GetPrivateProfileString("hardware", "MDS_slot", "", readBuf2, 255, path);
				s_MezDev_MDS.Init(readBuf, atoi(readBuf2));

				GetPrivateProfileString("hardware", "FOI", "", readBuf, 255, path);
				s_FoiDev.Init(readBuf, 0);

				GetPrivateProfileString("hardware", "RS422", "", readBuf, 255, path);
				s_PkoDev.Init(readBuf, 0);

				if (!InitFromConfig())
					throw VISA_Err("Ошибка обработки конфигурации", 0);

			}
			else
			{
				prmdier("ОБНАРУЖЕНИЕ УСТРОЙСТВ");
				m_pPKO->InitPko(s_PkoDev.m_sVXIAddr); // vtvm6068_MODEL_CODE
				DevList devNames = EnumSlots();
				for (DevList::iterator itr = devNames.begin(); itr!= devNames.end(); ++itr)
				{
					if (itr->second == UNMBASE_MODEL_CODE)
					{
						MBaseFabric::OBJ_PTR base = MBaseFabric::GetInstance(itr->first);
						base->HWAutoDetect();
						if ((!m_MezDev_MDS.get()) && base.get() && base->GetMDS())
							m_MezDev_MDS = base;
						if ((!m_MezDev_MFSK.get()) && base.get() && base->GetMFSK_pw())
						{
							m_MezDev_MFSK = base;
						}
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
				};
			}
		}
		else
		{
			prmdier("ПОЛУЧЕНИЕ КОНФИГУРАЦИИ");
			// TODO: implement
			if (!InitFromConfig())
				throw VISA_Err("Ошибка обработки конфигурации", 0);
		}

		// Инициализация ПКО на повышенной скорости
#ifdef PKO_115200
		for (int i = 0; i < CBK_VM_COUNT; ++i)
		{
			m_pPKO->SwitchVM(VMs[i]);
			m_pPKO->ChangeRate(115200);
		}
#endif
	}
	catch(const VISA_Err& e)
	{
		CString tmp;
		tmp.Format("err=%s, code=0x%X", e.what(), e.code);
		prmdier(tmp);
		m_bValid = false;

		return;
	};

	if (!m_MezDev_MDS.get())
	{
		prmdier("Ошибка обнаружения: носитель с МДС не найден.");
		m_bValid = false;
	}
	if (!m_MezDev_MFSK.get())
	{
		prmdier("Ошибка обнаружения: носитель с МФСК не найден.");
		m_bValid = false;
	}
	if (!m_FoiDev.get())
	{
		prmdier("Ошибка обнаружения: модуль ФОИ не найден.");
		m_bValid = false;
	}
};

VisaWrapper::~VisaWrapper()
{
	if (m_pPKO)
	{
#ifdef PKO_115200
		for (int i=0; i<CBK_VM_COUNT; i++)
		{
			m_pPKO->SwitchVM(VMs[i]);
			m_pPKO->ChangeRate(9600);
		}		
#endif

		FreePkoInstance(m_pPKO);
	};
};

CPko* VisaWrapper::GetPko()
{
	return m_pPKO;
};

bool VisaWrapper::IsValid()
{
	return (m_MezDev_MFSK && m_MezDev_MDS && m_FoiDev && m_pPKO);
};

int VisaWrapper::Teledata()
{
	return m_MezDev_MDS->GetMDS()->GetTelemetry();
};

//bool VisaWrapper::ChannelState(int num) // remove?
//{
//	assert((num>0) && (num<=32));
//	return m_MezDev_MFSK->GetMFSK()->PollChannel(num);
//};

bool VisaWrapper::PulsePowerChannels(int chanMask, int time)
{
	try
	{
		return m_MezDev_MFSK->GetMFSK_pw()->PulseChannels(chanMask, time);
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
		return ((m_MezDev_MDS->GetMDS()->GetTelemetry() & (1 << ChannelResolver::TelemetryChan(vm))) != 0);
	}
	catch(VISA_Err e)
	{
		prmdier(e.what());
		return false;
	}
};

bool VisaWrapper::VMMaskSwitch(UINT mask, eControlChan (*func)(eCBK_VM))
{
	int controlMask = 0;
	for (int i=0; i<CBK_VM_COUNT; i++)
	{
		if (mask & VMs[i])
			controlMask |= (1 << (*func)(VMs[i]));
	}
	if (controlMask != 0)
		controlMask |= (1 << (*func)(VM_Fake));

	return PulsePowerChannels(controlMask, ControlDelay);
}

bool VisaWrapper::VMMaskOn(UINT mask)
{
	try
	{
        VMMaskSwitch(mask, &ChannelResolver::ControlOnChan);
		Sleep(1000); // Время на инициализацию аппаратной части

#ifdef PKO_115200
		// Выставляем повышенную скорость обмена
		eCBK_VM curVM = m_pPKO->GetCurrentVM();
		for (int i=0; i<CBK_VM_COUNT; i++)
		{
			if (mask & VMs[i])
			{
				m_pPKO->SwitchVM(VMs[i]);
				m_pPKO->ChangeRate(115200);
			}
		}
		m_pPKO->SwitchVM(curVM);
#endif
		return true;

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

#ifdef PKO_115200
		// Перед выключением каналов выставляем дефолтную скорость.
		eCBK_VM curVM = m_pPKO->GetCurrentVM();
		for (int i=0; i<CBK_VM_COUNT; i++)
		{
			if (mask & VMs[i])
			{
				controlMask |= (1 << ChannelResolver::ControlOnChan(VMs[i]));
				m_pPKO->SwitchVM(VMs[i]);
				m_pPKO->ChangeRate(9600);
			};
		}
		m_pPKO->SwitchVM(curVM);
#endif

      VMMaskSwitch(mask, &ChannelResolver::ControlOffChan);
	  return true;
    }
	catch(VISA_Err e)
	{
		prmdier(e.what());
		return false;
	}
};


bool VisaWrapper::CBKOn()
{
	bool retval = PulsePowerChannels(1 << ChannelResolver::ControlOnChan(VM0) | 
								1 << ChannelResolver::ControlOnChan(VM1) | 
								1 << ChannelResolver::ControlOnChan(VM2) | 
								1 << ChannelResolver::ControlOnChan(VM3),
								ControlDelay);

#ifdef PKO_115200
	eCBK_VM curVM = m_pPKO->GetCurrentVM();
	for (int i=0; i<CBK_VM_COUNT; i++)
	{
		m_pPKO->SwitchVM(VMs[i]);
		m_pPKO->ChangeRate(115200);
	}					  
    m_pPKO->SwitchVM(curVM);
#endif
	return retval;
};

bool VisaWrapper::CBKOff()
{
	eCBK_VM curVM = m_pPKO->GetCurrentVM();
#ifdef PKO_115200
	for (int i=0; i<CBK_VM_COUNT; i++)
	{
		m_pPKO->SwitchVM(VMs[i]);
		m_pPKO->ChangeRate(9600);
	}		
	m_pPKO->SwitchVM(curVM);
#endif
	return PulsePowerChannels(1 << ChannelResolver::ControlOffChan(VM0) | 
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
				m_MezDev_MFSK->GetMFSK_hold()->SetChannel(ChannelResolver::ControlHoldChan(VMs[i]));
			else
				m_MezDev_MFSK->GetMFSK_hold()->UnsetChannel(ChannelResolver::ControlHoldChan(VMs[i]));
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
		return (m_MezDev_MFSK->GetMFSK_hold()->SetChannel(ChannelResolver::ControlHoldChan(vm)));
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
		return (m_MezDev_MFSK->GetMFSK_hold()->UnsetChannel(ChannelResolver::ControlHoldChan(vm)));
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
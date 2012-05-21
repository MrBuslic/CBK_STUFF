#include "stdafx.h"

#include "visastuff.h"

#include "assert.h"

#include <UNMBase.h>
#include <unmfsk24.h>
#include <unfoi.h>
extern "C"
{
	#include <unmds32.h>
}

/////////////////////////////////// MBase

MBaseModule::MBaseModule(std::string addr) : m_Addr(addr), s_pMDS(NULL), s_pMFSK_hold(NULL), s_pMFSK_pw(NULL)
{
	//mezonines.clear();
	CString Log("Носитель %s");
	Log.Format(m_Addr.c_str());
	prmdier(Log);

	int err = unmbase_init(ViRsrc(m_Addr.c_str()), 1, 1, &sess);

	if(err & 0x80000000)
		throw VISA_Err("модуль Носитель Мезонинов: инициализация завершилась с ошибкой", err);
}

MBaseModule::~MBaseModule()
{
	unmbase_m_close(sess);
	if (s_pMDS)
		delete s_pMDS;
	if (s_pMFSK_hold)
		delete s_pMFSK_hold;
	if (s_pMFSK_pw)
		delete s_pMFSK_pw;
}

void MBaseModule::HWAutoDetect()
{
	//for (int i = 1; i<= MAX_MEZZANINES; i++)
	//	InitModule(i);
};

bool MBaseModule::InitModule(int slot, DeviceRole role)
{
	ViInt16 model_type, present;
	unmbase_m_type_q (sess, slot, &present, &model_type);
	if (present)
	{
		switch (model_type)
		{
		case UNMDS32_MODEL_CODE:
			{
				if (role != roleMDS)
				{
					prmdier("Неверно задано расположение МДС32");
					return false;
				};
				s_pMDS = new MDSDev(m_Addr.c_str(), sess, slot);
				prmdier("МДС32 обнаружен");
				return true;
			}
		case UNMFSK24_MODEL_CODE:
			{
				switch(role)
				{
				case roleMFSK_hold:
					s_pMFSK_hold = new MFSKDev(m_Addr.c_str(), sess, slot);
					prmdier("МФСК24 hold обнаружен");
					break;
				case roleMFSK_pw:
					s_pMFSK_pw = new MFSKDev(m_Addr.c_str(), sess, slot);
					prmdier("МФСК24 pw обнаружен");
					break;
				default:
					prmdier("Неверно задано расположение МФСК");
					return false;
				};
				return true;
			}
		default:
			return false;
		}
		//CString log;
		//log.Format("Мезонин %i, модель %i", i, model_type);
		////mezonines[model_type&0x0FFF].push_back(i);
		//prmdier(log);
	}
	return false;
};

/////////////////////////////////// FOIModule

FOIModule::FOIModule(std::string addr) : m_Addr(addr)
{
	CString Log;
	Log.Format("ФОИ %s", addr.c_str());
	prmdier(Log);

	int err = unfoi_init(ViRsrc(addr.c_str()), 1, 1, &sess);
	if(err & 0x80000000)
		throw VISA_Err("модуль ФОИ: Ошибка инициализации", err);
};

FOIModule::~FOIModule()
{
	unfoi_close(sess);
};

/////////////////////////////////// MFSKDev

MFSKDev::MFSKDev(std::string addr, ViSession host, int slot) : MezzanineDev(addr, host, slot)
{
	host_handle = host;

	stat = unmfsk24_init(ViRsrc(addr.c_str()), 1/*производить идентификацию*/, 1/*сбрасывать настройки при инициализации*/, &handler);
	if(stat & 0x80000000)
		throw VISA_Err("Ошибка инициализации МФСК24", stat);

	stat = unmfsk24_connect(handler, host, slot, VI_TRUE, VI_TRUE);
	if(stat & 0x80000000)
		throw VISA_Err("Мезонин МФСК24: Ошибка соединения с носителем", stat);
}

MFSKDev::~MFSKDev()
{
	unmfsk24_close(handler);
}

// Замкнуть/разомкнуть указанный канал на время time ms
bool MFSKDev::PulseChannel(int channel, int time) //каналы нумеруются с 1
{
	SetChannel(channel);
	Sleep(time);
	UnsetChannel(channel);
	return true; //FIXME
}

bool MFSKDev::PulseChannels(int channelMask, int time)
{
	ViInt16 channelBuf[24];
	ZeroMemory(channelBuf, sizeof(channelBuf));
	// последний бит должен быть всегда 0, т.к. в битовой маске мы их храним в нумерации каналов, т.е.  начиная с 1.
	assert((channelMask & 1) == 0); 
	for (int i=1; i<=24; i++)
	{
		if (channelMask & (1<<i))
		{
			//CString t;
			//t.Format("Отметка канала %i для управления", i);
			//prmdier(t);
			channelBuf[i-1] = 1;
		}
	}
	
	stat = unmfsk24_manual_group_cmd (handler, 1, channelBuf);
	if(stat & 0x80000000)
		throw VISA_Err("Мезонин МФСК24: Ошибка замыкания группы каналов", stat);
	Sleep(time);
	stat = unmfsk24_manual_group_cmd (handler, 0, channelBuf);
	if(stat & 0x80000000)
		throw VISA_Err("Мезонин МФСК24: Ошибка размыкания группы каналов", stat);

	return true;
}

//bool MFSKDev::PulseChannels(int channels[], int time)
//{
//	CString tmp;
//	for (int channel=0; channel<LEN(channels); channel++)
//	{
//		tmp.Format("Chan #%i->%i", channel, channels[channel]);
//		prmdier(tmp);
//		stat = unmfsk24_manual_cmd (handler, channels[channel], 1);
//		if(stat)
//			throw VISA_Err("Мезонин МФСК24: Ошибка замыкания канала", stat);
//	}
//	Sleep(time);
//	for (int channel=0; channel<LEN(channels); channel++)
//	{
//		stat = unmfsk24_manual_cmd (handler, channels[channel], 0);
//		if(stat)
//			throw VISA_Err("Мезонин МФСК24: Ошибка размыкания канала", stat);
//	}
//	return true; //FIXME
//}

bool MFSKDev::PollChannel(int channel) //каналы нумеруются с 1
{
	ViBoolean states[CHANNELS];
	stat = unmfsk24_state(handler, states);
	if(stat)
		throw VISA_Err("Мезонин МФСК24: Ошибка опроса канала", stat);
	return (states[channel-1] == VI_ON); 
}

bool MFSKDev::SetChannel(int channel) //каналы нумеруются с 1
{
	stat = unmfsk24_manual_cmd (handler, channel, 1);
	if(stat)
		throw VISA_Err("Мезонин МФСК24: Ошибка замыкания канала", stat);
	return true;
}

bool MFSKDev::UnsetChannel(int channel) //каналы нумеруются с 1
{
	stat = unmfsk24_manual_cmd (handler, channel, 0);
	if(stat)
		throw VISA_Err("Мезонин МФСК24: Ошибка размыкания канала", stat);
	return true;
}

/////////////////////////////////// MDSDev

MDSDev::MDSDev(std::string addr, ViSession host, int slot) : MezzanineDev(addr, host, slot)
{
	host_handle = host;
	stat = unmds32_init(ViRsrc(addr.c_str()), 1/*производить идентификацию*/, 1/*сбрасывать настройки при инициализации*/, &handler);
	if(stat & 0x80000000)
		throw VISA_Err("Ошибка инициализации МДС32", stat);

	stat = unmds32_connect(handler, host, slot, VI_TRUE, VI_TRUE);
	if(stat & 0x80000000)
		throw VISA_Err("Мезонин МДС32: Ошибка соединения с носителем", stat);

	stat = unmds32_alloc(handler, 1); //объем в кадрах >=1
	if(stat & 0x80000000)
		throw VISA_Err("Мезонин МДС32: Ошибка выделения памяти ", stat);
}
MDSDev::~MDSDev()
{
	unmds32_close(handler);
}

ViUInt32 MDSDev::GetTelemetry()
{
	int err = unmds32_input_trigger(handler, true);
	if(err)
		throw VISA_Err("Ошибка переключения входных реле МДС32 ", err);

	ViUInt32 buff;
	ViUInt32 begin_time;
	ViUInt32 duration;
	err = unmds32_start(handler);
	if(err)
		throw VISA_Err("Ошибка чтения каналов МДС32 ", err);

	Sleep(200);

	err = unmds32_read_sample (handler, &buff, &begin_time, &duration);
	if(err)
		throw VISA_Err("Ошибка чтения кадра МДС32 ", err);

	Sleep(200);

	err = unmds32_stop(handler);
	if(err)
		throw VISA_Err("Ошибка чтения каналов МДС32 ", err);

	err = unmds32_input_trigger(handler, false);
	if(err)
		throw VISA_Err("Ошибка переключения входных реле МДС32 ", err);

	return buff;
}

// Enum functions
// Поиск всех девайсов на шине - возвращает список VXI-адресов
DevList EnumSlots()
{
	DevList devices;
	ViSession session;
	ViStatus stat;
	unsigned long dev_count;
	ViChar first_dev[50];
	ViFindList dev_list;

	stat = viOpenDefaultRM(&session);
	if(stat & 0x80000000)
		throw VISA_Err("Ошибка VISA: ошибка при установлении соединения с менеджером ресурсов", stat);

	try
	{

		//получение списка устройств
		stat = viFindRsrc(session, "?*VXI[0-9]*::*?*INSTR", &dev_list, &dev_count, first_dev);
		if(stat)
			throw VISA_Err("Ошибка VISA: ошибка при получении списка устройств", stat);

		for (unsigned long i=1;i<dev_count;i++)
		{
			ViChar dev_name[50];
			stat = viFindNext(dev_list, dev_name);
			if(stat)
				throw VISA_Err("Ошибка VISA: ошибка при поиске очередного устройства", stat);

			ViStatus stat;
			int device_slot;
			int device_model;
			ViSession dev_handler;
			stat = viOpen(session, dev_name, 0, 0, &dev_handler);
			if(stat)
				throw VISA_Err("Ошибка VISA: ошибка при установлении соединения с устройством", stat);

			stat = viGetAttribute(dev_handler, VI_ATTR_SLOT, &device_slot);//0x3FFF00E8
			if(stat)
				throw VISA_Err("Ошибка VISA: ошибка при получении номера слота", stat);

			stat = viGetAttribute(dev_handler, VI_ATTR_MODEL_CODE, &device_model); //0x3FFF00DF
			if(stat)
				throw VISA_Err("Ошибка VISA: ошибка при получении номера модели", stat);

			devices[std::string(dev_name)] = device_model & 0x0FFF;

			//if ((device_model&0x0FFF) == UNMBASE_MODEL_CODE)
			//{
			//	mezzanines.push_back(std::string(dev_name));
			//	//TODO: return
			//}
			//dev_map[device_model].push_back(std::make_pair(dev_name, (device_slot&0xFFFF)));
			viClose(dev_handler);
		}
		viClose(dev_list);
	}
	catch(VISA_Err e)
	{
		CString log;
		log.Format("Ошибка VISA %i: %s", e.code, e.what());
		//mezonines[model_type&0x0FFF].push_back(i);
		prmdier(log);
		viClose(session);
	}
	catch(...)
	{
		viClose(session);
	}
	viClose(session); // !!!
	return devices;
}

bool FOIModule::Interrupt(int chanNum, int lineMode, double u, double t)
	{
		int err = unfoi_off(sess);
		if(err)
			throw VISA_Err("Ошибка сброса состояния ФОИ 0x%X", err);
		
		err = unfoi_chan_setup(sess, chanNum, lineMode, u, t); //N канала, основа+резерв, V, dt
		if(err)
			throw VISA_Err("Ошибка формирования прерывания ФОИ 0x%X", err);

		err = unfoi_run(sess);
		if(err)
			throw VISA_Err("Ошибка выдачи прерывания ФОИ 0x%X", err);
		return true;
	}

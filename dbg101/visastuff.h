#pragma once

#include "stdafx.h"

#include <boost/noncopyable.hpp>
#include <boost/shared_ptr.hpp>

#include <exception>
#include <map>
#include <string>

#include <Visa.h>

#define FOI_CHANMODE_MAIN	 1
#define FOI_CHANMODE_RESERVE 2
#define FOI_CHANMODE_BOTH	 FOI_CHANMODE_MAIN|FOI_CHANMODE_RESERVE

enum DeviceRole
{
	roleMDS,
	roleMFSK_pw,
	roleMFSK_hold
};

extern void prmdier(CString str);

class VISA_Err : public std::exception
{
public:
	VISA_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

// Список адресов найденных модулей
typedef std::map<std::string, int> DevList;

// Родительский класс мезонина
class MezzanineDev
{
public:
	MezzanineDev(std::string addr, ViSession host, int slot) {};
protected:
	ViSession host_handle;
	ViStatus stat;
	ViSession handler;
};

// Мезонин МФСК
class MFSKDev : MezzanineDev
{
public:
	static const int CHANNELS = 24;
	MFSKDev(std::string addr, ViSession host, int slot);
	~MFSKDev();
	bool PulseChannel(int channel, int time=500);
	bool PollChannel(int channel);
	// маска машин в виде битов, соответствующих парам контактов - до 24
	bool PulseChannels(int channelMask, int time=500);		
	bool SetChannel(int channel);
	bool UnsetChannel(int channel);
};

// Мезонин МДС
class MDSDev : MezzanineDev
{
public:
	MDSDev(std::string addr, ViSession host, int slot);
	~MDSDev();
	ViUInt32 GetTelemetry();
};

template <class T>
class HModule
{
public:
	typedef boost::shared_ptr<T> OBJ_PTR;

	static OBJ_PTR& GetInstance(const std::string& addr)
	{
		if (storage.find(addr) == storage.end())
			storage[addr] = OBJ_PTR(new T(addr));
		return storage[addr];
	}
private:
	typedef std::map<std::string, OBJ_PTR > ModuleMap;
	static ModuleMap storage;
};
template <class T>
typename HModule<T>::ModuleMap HModule<T>::storage = HModule::ModuleMap();

class FOIModule 
{
	friend class HModule<FOIModule>;
	//friend class FOIFabric;
private:
	std::string m_Addr;
	ViSession sess;
	FOIModule(std::string addr);
public:
	~FOIModule();
	// линия (1..12), напряжение - (1-10)В, шаг 0.5, время - (1..10) мкс
	bool Interrupt(int n, int line, double u, double t);		
};

typedef HModule<FOIModule> FOIFabric;

//Энумератор носителя, хранит указатели на найденные в нём МДС и МФСК
class MBaseModule
{
	friend class HModule<MBaseModule>;
public:
	MDSDev* GetMDS()
	{
		return s_pMDS;
	}
	MFSKDev* GetMFSK_pw()
	{
		return s_pMFSK_pw;
	}
	MFSKDev* GetMFSK_hold()
	{
		return s_pMFSK_hold;
	}
	
	~MBaseModule();
	void HWAutoDetect();
	bool InitModule(int slot, DeviceRole role);
private:	
	std::string m_Addr;
	static const int MAX_MEZZANINES = 8;
	
	MBaseModule(std::string addr);

	ViSession sess;
	MDSDev* s_pMDS;
	MFSKDev* s_pMFSK_pw;
	MFSKDev* s_pMFSK_hold;
};

typedef HModule<MBaseModule> MBaseFabric;


// Поиск носителей мезонинов - возвращает список VXI-адресов
DevList EnumSlots();

// Выделение в списке носителей опорного 
// FIXME: сейчас требуется, чтобы МФСК и МДС находились на одном носителе!
MBaseModule* EnumDevs(DevList& devNames);


#pragma once

#include "stdafx.h"

#include "visastuff.h"
#include "assert.h"

#include "..\CBK\cbk_pkodll\Pko.h"  //FIXME

enum eTelemetryChan  // каналы МДС для снятия телеметрии
{
	teleAll = 1,
	teleVM0 = 2,
	teleVM1 = 3,
	teleVM2 = 4,
	teleVM3 = 5
};

enum eControlChan	// каналы МФСК для подачи управляющих воздействий на ЦБК
{
  controlOnCommon = 15,
	controlOnVM0 = 17,
	controlOnVM1 = 18,
	controlOnVM2 = 19,
	controlOnVM3 = 20,

  controlOffCommon = 16,
	controlOffVM0 = 21,
	controlOffVM1 = 22,
	controlOffVM2 = 23,
	controlOffVM3 = 24,

	controlHoldVM0 = 21,
	controlHoldVM1 = 22,
	controlHoldVM2 = 23,
	controlHoldVM3 = 24,
	
	// Старая версия
	//controlHoldVM0 = 1,
	//controlHoldVM1 = 2,
	//controlHoldVM2 = 3,
	//controlHoldVM3 = 4,
};

// Старая версия
//enum eInterruptChan // Каналы прерываний ЦБК -> каналы ФОИ
//{
//	cbkint0 = 0,
//	cbkint1 = 1,
//	cbkint2 = 0,
//	cbkint3 = 0,
//	cbkint4 = 0,
//	cbkint5 = 0,
//	cbkint6 = 0,
//	cbkint7 = 0,
//	cbkint8 = 5,
//	cbkint9 = 0,
//	cbkint10 = 0,
//	cbkint11 = 2,
//	cbkint12 = 3,
//	cbkint13 = 4,
//	cbkint14 = 0,
//	cbkint15 = 0,
//};

enum eInterruptChan 
{
	cbkint0 = 0,
	cbkint1 = 1,
	cbkint2 = 0,
	cbkint3 = 0,
	cbkint4 = 0,
	cbkint5 = 0,
	cbkint6 = 0,
	cbkint7 = 0,
	cbkint8 = 8,
	cbkint9 = 0,
	cbkint10 = 10,
	cbkint11 = 11,
	cbkint12 = 12,
	cbkint13 = 3,
	cbkint14 = 0,
	cbkint15 = 0,
};

static eTelemetryChan TelemetryChans[] = {teleVM0, teleVM1, teleVM2, teleVM3};
static eControlChan ControlOnChans[]   = {controlOnVM0, controlOnVM1, controlOnVM2, controlOnVM3};
static eControlChan ControlOffChans[]  = {controlOffVM0, controlOffVM1, controlOffVM2, controlOffVM3};
static eControlChan ControlHoldChans[] = {controlHoldVM0, controlHoldVM1, controlHoldVM2, controlHoldVM3};		// unused
static eInterruptChan InterruptChans[] = {cbkint0, cbkint1, cbkint2,  cbkint3,  cbkint4,  cbkint5,  cbkint6,  cbkint7,
										  cbkint8, cbkint9, cbkint10, cbkint11, cbkint12, cbkint13, cbkint14, cbkint15};

// класс-синглтон, предоставляющий высокоуровневый интерфейс к функциям крейта
class VisaWrapper
{
	// вспомогательный класс для определения номера канала для заданной операции и выбранной машины
	class ChannelResolver
	{
	public:
		static eTelemetryChan TelemetryChan(eCBK_VM vm)
		{
			return TelemetryChans[VmToArrayIdx(vm)];
		};
		static eControlChan ControlOnChan(eCBK_VM vm)
		{
			if (vm == VM_Fake)
				return controlOnCommon;
			return ControlOnChans[VmToArrayIdx(vm)];
		};
		static eControlChan ControlOffChan(eCBK_VM vm)
		{
			if (vm == VM_Fake)
				return controlOffCommon;
			return ControlOffChans[VmToArrayIdx(vm)];
		};
		static eControlChan ControlHoldChan(eCBK_VM vm)
		{
			return ControlHoldChans[VmToArrayIdx(vm)];
		};
		static eInterruptChan InterruptChan(int interrupt) // 0..15
		{
			return InterruptChans[interrupt];
		};
	};

private:
	VisaWrapper();
	bool InitFromConfig();
public:
	struct DeviceLocation
	{
		char m_sVXIAddr[255];
		char m_iSlot;
		DeviceLocation() : m_iSlot(0) 
		{
			sprintf(m_sVXIAddr, "\0");
		};
		DeviceLocation(const char* addr, int slot = 0)
		{
			Init(addr, slot);
		};
		void Init(const char* addr, int slot)
		{
			m_iSlot = slot;
			sprintf(m_sVXIAddr, "%s", addr);
		};
		void Init(int packedAddr)
		{
			int vxiMaster = packedAddr & 0xFF;
			int vxiId	  = (packedAddr & 0xFF00) >> 8;
			int slotId    = (packedAddr & 0xFF0000) >> 16;

			sprintf(m_sVXIAddr, "VXI%i::%i::INSTR\0", vxiMaster, vxiId);
			m_iSlot = slotId;

			CString otl;
			otl.Format("Parsed 0x%X -> %s, slot %d\n", packedAddr, m_sVXIAddr, m_iSlot);
			OutputDebugString(otl.GetString());
			//prmdier(otl);
		};
	};

	~VisaWrapper();
	static const int ControlDelay = 2000; // задержка в мс при замыкании управляющих цепей ЦБК

	static VisaWrapper& Instance()
	{
		static VisaWrapper inst;
		return inst;
	}

	bool IsValid();
	int Teledata();				 // Данные телеметрии.
	//bool ChannelState(int num);  // состояние пары МФСК - убрать?
	// Каналы в устройстве нумеруются с 1, но в массиве драйвер ожидает их с 0 элемента.
	// Поэтому в битовой маске мы их храним, нумеруюя с 1, а при отправке драйверу преобразуем.
	bool PulsePowerChannels(int chanMask, int time = 500);

	// Интерфейс высокого уровня.
	bool VMState(eCBK_VM vm);
	//bool VMOn(eCBK_VM vm);
	//bool VMOff(eCBK_VM vm);
	bool VMMaskSwitch(UINT mask, eControlChan (*func)(eCBK_VM));
	bool VMMaskOn(UINT mask);
	bool VMMaskOff(UINT mask);
	bool CBKOn();
	bool CBKOff();
	bool SetHold(UINT mask);
	bool HoldOn(eCBK_VM vm);
	bool HoldOff(eCBK_VM vm);
	// линия (1..12), напряжение - (1-10)В, шаг 0.5, время - (1..10) мкс
	bool FOIInterrupt(int chanNum, int lineMode=FOI_CHANMODE_BOTH, double u=default_voltage, double t=default_duration);
	// номер канала ЦБК - 0-31 (16 линий прер. * 2 канала (1 резерв)), напряжение - в мВ, время - в нс
	bool Interrupt(int chanNum, double u, double t);

	CPko* GetPko();

	static const int default_line = 3;
	static const int default_voltage = 4;
	static const float default_duration;

	// конфигурация - VXI-адреса устройств
	static DeviceLocation s_PkoDev, s_MezDev_MFSK_pw, s_MezDev_MFSK_hold, s_MezDev_MDS, s_FoiDev;
	//static char PkoDev[255], MezDev[255], FoiDev[255];
	static bool s_bUseAutodetect;

protected:
	bool				 m_bValid;
	FOIFabric::OBJ_PTR   m_FoiDev;
	MBaseFabric::OBJ_PTR m_MezDev_MDS;
	MBaseFabric::OBJ_PTR m_MezDev_MFSK;
	CPko*				 m_pPKO;
};

#define VISAWRAP VisaWrapper::Instance()

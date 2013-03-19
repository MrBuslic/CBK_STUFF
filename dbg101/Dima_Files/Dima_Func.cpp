
#include "StdAfx.h"

#include <math.h>
//#include "func_Adri.h"
//#include "func_MKP.h"
//#include "func_MKS.h"
//#include "func_MIS.h"
//#include "func_MVU.h"
//#include "func_MPI.h"
//#include "func_IPV.h"
//#include "Func_PCI_MKO_BASE.h"
//#include "Type_Stend.h"
//#include "Pisodio.h"
//#include "Dask.h"

#include "..\visawrap.h"
#include "..\sharedmem.h"
//#include "..\pipestuff.h"

//////////////////////
#define ADDR_MPI_TNA	0163400
#define ADDR_MKP		0163060
#define ADDR_MIS		0xFF40
#define ADDR_MKS_1		0xE080
#define ADDR_MKS_2		0xE100
#define ADDR_MKS_3		0xE180
#define ADDR_MKS_3_101	0xE200
#define ADDR_MKS_4		0162000
#define ADDR_IPV		0xe800
////////////////////// 4 PKO

#define RD	0
#define RA	1
#define RRate	2
#define REvnt	3
#define RReset	5
#define RBEV	7
#define RRec	0xF
#define RAcR	0X10
#define RAcW	0x11
#define RAcCh	0x1B
#define RTmrD	0xC
#define RRecD	0xD
#define RRec2	0xE
#define RAcR2	0x12
#define RAcW2	0x13
#define RAcRD	0X14
#define RAcWD	0x15
#define RAcTD	0x1A
///
#define	WREG	2	//	запись на регистр
#define	RREG	3	//	чтение с регистра
#define	RMEMF	7	//	чтение по физическому адресу
///////////////////////
extern CString a;
extern HANDLE hCom2;
extern UINT fpere(CString str);
extern void prmdi(CString a);
extern void prmdier(CString a);
extern void prsoob(CString str);
extern UINT PtoF(UINT adr);
extern int InitCom();
extern int ReadCom(int col,UCHAR* buf);
extern int WdatAdr(UINT adr, UINT dat);
extern int PreLoad();
double Get_Curr_Pit();
double Get_Curr_Pit_start();
//////////////////////
HANDLE hCom[4] = {NULL, NULL, NULL, NULL};
static BOOL fl_Init_ADRI_OK = FALSE;
static USHORT port0_PCI_MKO = 0;
///////////////////////
extern BOOL flag_Kreit;
extern BOOL flag_TNA_CBK;
extern BOOL flag_KIA_CBK;
void pw27(UINT MapSby);
///////////////////////
int Stend_Type = 0xFFFF;
//CString Path_4_TestPKO = "";
///////////////////////
//////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////
int WriteComS(int col,UCHAR* buf);
int ReadComS(int col,UCHAR* buf);

int InitComS();
void OnNastrS(void);
void OnTaS(void); 

void spko(UINT MapSby_rs);
int Put_spko(UINT MapSby, UINT kol, UCHAR* buf);
int Get_spko(UINT MapSby, UINT col, UCHAR* buf);

int Put_sken(UINT MapSby,UINT k01,UINT colbit,UCHAR* buf);
int Get_sken(UINT MapSby,UINT k01,UCHAR* buf);
int Clk_sken(UINT MapSby,UINT k01,UINT colbit);

int Test_sken(UINT MapSby,UINT k01,UINT colbit,UCHAR* bufo,UCHAR* bufi);//bufo данные на передачу, bufi данные на прием 
int Test_LA48(void);
int Tget_pko(UINT MapSby, UINT col, UCHAR* buf);
int Tput_pko(UINT MapSby, UINT col, UCHAR* buf);
///////////////////////////////////////////////////////////////////////
//I16 c7256_0=-1;

//DI_ReadPort(card,0,&input);
//DO_WritePort(card,0, output);


void Init_All()
{
	//pPKO = GetPkoInstance(MyLogProc, true);
	//VISAWRAP.test(); // init	
	//for (int i=1; i<=32; i++)
	//{
	//	chanstate = dev->GetMFSK()->PollChannel(i);
	//	temp.Format("Состояние пары %i: %i", i, int(chanstate));
	//	prmdier(temp);
	//}
	//	Get_Curr_Pit_start();
}
/////

void Exit_All()
{
	//MBaseModule::GetInstance(""); // очиска кэша
	MemDeInit();

}
/////
void scReset()
{
	//if(fl_Init_ADRI_OK) Reset();
	//Sleep(100);
}
/////
//static USHORT k_mode_mkp = _NORMAL_;
void pwU(UINT U) // режим питания - повышенное/пониженное напряжение
{
	//	if(Stend_Type==KIAV4U) return;
	////	if(Stend_Type==NOKV4U) return;
	//
	//	switch(U)
	//	{
	//	case 0: k_mode_mkp = _NORMAL_; break;
	//	case 1: k_mode_mkp = _HI_; break;
	//	case -1: k_mode_mkp = _LOW_; break;
	//	default: k_mode_mkp = _NORMAL_;
	//	};
}
//////
extern UCHAR	OU;
extern UINT baut;
extern void OnNastr();
static union 
{
	UCHAR buf[4];
	UINT  dat_reg;
}aau;
extern int Pko(UINT rez, UCHAR ou, UINT adr, int kol, UCHAR *buf);
////////////////////////////////
#define REvnt	3
#define RRec2	0xE
#define RAcR2	0x12
#define RAcW2	0x13
/////////////////////////////////
#define	RREG	3	//	чтение с регистра
#define	WREG	2	//	запись на регистр
#define RRate	2
#define	DIMA_PKO	0xFF //	
///////
USHORT pw27_on = 0;
USHORT pw27_tech_on = 0;
///////
int teleDump()
{
	int data = VisaWrapper::Instance().Teledata();
	CString dbg;
	//(xx...xx!!!!x)
	dbg.Format("TELE: Raw 0x%x, parsed 0x%x", data, (~data & 0x1E) >> 1); //~(char(data & 0x1E) >> 1) & 0xF
	prmdier(dbg);
	return data;
};

void pw27(UINT MapSby) // сброс по общему питанию ЦБК
{
	CString dbg;
	dbg.Format("+++++ pw27 %x", MapSby);
	prmdier(dbg);
	if(MapSby == -1) return;

	if (!VISAWRAP.IsValid())
	{
		prmdi("# Ошибка инициализации устройств VISA, выполнение невозможно");
		return;
	}

	if (MapSby)
	{
	//	do nothing - let pwCtr turn on the VMs
		VISAWRAP.CBKOff();
		Sleep(1000);
		VISAWRAP.CBKOn();
		//VISAWRAP.VMMaskOn(MapSby & 0xF);
	}
	else
		VISAWRAP.CBKOff();
	Sleep(1000);
	VISAWRAP.GetPko()->ClearBuffer();
	
	teleDump();
	//if(Stend_Type==KIAV4U) return;

	//if(MapSby == -1) return;
	//USHORT kod_mode = k_mode_mkp;
	//if(!MapSby) kod_mode = _OFF_KP_;
	//////////////////////////////////////////////////////////
	//switch(Stend_Type)
	//{
	//case KIA101:
	//case KIABVM:
	//case KIABCVMS:
	//case KIABCVMS01:
	//case KIACBKR:
	//	{
	//		if(!fl_Init_ADRI_OK) return;
	//		Set_Pit_MKP(_p27V_, _OFF_KP_, _OFF_KP_);
	//	////	Sleep(3000);
	//			Sleep(2000);// Tmp 08/02/07
	//		if(MapSby == 0) return;
	//		Set_Pit_MKP(_p27V_, (USHORT)(MapSby & 7), kod_mode);
	//		break;
	//	
	//	}
	////////
	//case KIABVMm:
	//	{
	//		if(!fl_Init_ADRI_OK) return;
	//		Set_Pit_MKP(_p27V_, 0x7, kod_mode);
	//				Sleep(2000);// Tmp 08/02/07
	//	
	//		pw27_on = MapSby;
	//		Mkc(ADDR_MKS_4, _R2_, _B_MKS_, 0); 

	//		if(MapSby == 0)
	//		{
	//			Mkc(ADDR_MKS_4, _R1_, _B_MKS_, 0); 
	//			return;
	//		}
	//		//-----------
	//		USHORT d_rel = (0xC0 | (3*(MapSby&1)<<0) | (3*((MapSby>>1)&1)<<2) | (3*((MapSby>>2)&1)<<4));
	//		Mkc(ADDR_MKS_4, _R1_, _B_MKS_, d_rel); 
	//		//-----------
	//		break;
	//	
	//	}
	////////
	//case KIACBK:
	//	{
	//		if(!fl_Init_ADRI_OK) return;
	//		Set_Pit_MKP(_p27V_, _OFF_KP_, _OFF_KP_);
	//		Sleep(3000);
	//		if(MapSby == 0) return;
	//		//Set_Pit_MKP(_p27V_, 0x7, kod_mode); 070828
	//		Set_Pit_MKP(_p27V_, 0x1, kod_mode,1);
	//		break;
	//	
	//	}
	//////////
	//case TNACBK:
	//	{
	//		if(!fl_Init_ADRI_OK) return;
	//		Set_Pit_MKP(_p5V_, _OFF_KP_, _OFF_KP_);
	//		Set_Pit_MKP(_p12V_, _OFF_KP_, _OFF_KP_);
	//		Sleep(3000);
	//		if(MapSby == 0) return;
	//		//Set_Pit_MKP(_p5V_, (USHORT)(MapSby & 7), kod_mode);
	//		//Set_Pit_MKP(_p12V_, (USHORT)(MapSby & 7), kod_mode);
	//		Set_Pit_MKP(_p5V_, 0x7, kod_mode);
	//		Set_Pit_MKP(_p12V_, 0x7, kod_mode);
	//		break;
	//	
	//	}
	//////////
	//case TNAR3K:
	//	{
	//		if(!fl_Init_ADRI_OK) return;
	//		Set_Pit_MKP(_p5V_, _OFF_KP_, _OFF_KP_);
	//		Sleep(100);
	//		if(MapSby == 0) return;
	//		Set_Pit_MKP(_p5V_, 0x7, kod_mode);
	//		break;
	//	}
	////////////
	//default: return;
	//};
	//Sleep(300);
	//////////////////////////////////////////////////////////
}
/////

void pw27_Tech(UINT MapSby) // не исп.
{
	//if(Stend_Type==KIAV4U) return;

	//if(MapSby == -1) return;
	//USHORT kod_mode = k_mode_mkp;
	//if(!MapSby) kod_mode = _OFF_KP_;
	//////////////////////////////////////////////////////////
	//switch(Stend_Type)
	//{
	//
	////////
	//case KIABVMm:
	//	{
	//		if(!fl_Init_ADRI_OK) return;
	//		Set_Pit_MKP(_p27V_, 0x7, kod_mode);
	//				Sleep(2000);// Tmp 08/02/07
	//	
	//		pw27_tech_on = MapSby;
	//		Mkc(ADDR_MKS_4, _R1_, _B_MKS_, 0); 
	//		
	//		if(MapSby == 0)
	//		{
	//			Mkc(ADDR_MKS_4, _R2_, _B_MKS_, 0); 
	//			return;
	//		}
	//		//-----------
	//		USHORT d_rel = (0xC0 | (3*(MapSby&1)<<0) | (3*((MapSby>>1)&1)<<2) | (3*((MapSby>>2)&1)<<4))<<8;
	//		Mkc(ADDR_MKS_4, _R2_, _B_MKS_, d_rel); 
	//		//-----------
	//		break;
	//	
	//	}
	////////
	//
	//default: return;
	//};
	//Sleep(300);
	//////////////////////////////////////////////////////////
	prmdier(">>>>> pw27_Tech");
}
/////
static USHORT St_Reg_MKS1[3][3];
static USHORT St_Reg_MKS2[3][3];
static USHORT St_Reg_MKS3[3][3];
//////
void pwCtr(UINT MapSby)
{
	CString dbg;
	dbg.Format("+++++ pwCtr %x", MapSby);
	prmdier(dbg);
	if(MapSby == -1)
		return;
	if (!VISAWRAP.IsValid())
	{
		prmdi("# Ошибка инициализации устройств VISA, выполнение невозможно");
		return;
	}

	VISAWRAP.CBKOff(); // mask?
	if(!MapSby)
		return;
	VISAWRAP.VMMaskOn(MapSby & 0xF);
	Sleep(1000);
	VISAWRAP.GetPko()->ClearBuffer();

	teleDump();
	//////
	//	if((Stend_Type!=KIAV4U)&&(Stend_Type!=NOK1VM))
	//	{
	//		if(!fl_Init_ADRI_OK) return;
	//	}
	//
	//	if(MapSby == -1) return;
	//
	/////////////////////////////////////////
	//	switch(Stend_Type)
	//	{
	//	case KIACBK:
	//		{
	//			Mkc(ADDR_MKS_2, _R2_, _B_MKS_, (USHORT)(0x1F<<8)); // off
	//			Sleep(350);
	//			Mkc(ADDR_MKS_2, _R2_, _B_MKS_, 0); 
	//			if(!MapSby) return;
	//			Sleep(100);
	//			USHORT t_r = (USHORT)(((MapSby & 0xF)<<1)|1);
	//			Mkc(ADDR_MKS_2, _R1_, _B_MKS_, t_r); // on
	//			Sleep(350);
	//			Mkc(ADDR_MKS_2, _R1_, _B_MKS_, 0); 
	//			break;
	//		}
	//	////////////////////////
	//		case NOK1VM:
	//			{
	//				PISODIO_OutputByte(wPISO+0xc0,(((~MapSby)&0xf)<<4)); // выключение невыбранных каналов
	//				Sleep(300);
	//				PISODIO_OutputByte(wPISO+0xc0,0);
	//
	//				PISODIO_OutputByte(wPISO+0xc0,(((MapSby)&0xf)));     // включение  выбранных каналов
	//				Sleep(300);
	//				PISODIO_OutputByte(wPISO+0xc0,0);
	//				break;
	//			}
	//	////////////////////////
	//		case KIA101:
	//		case KIABVM:
	//			{
	//				USHORT r1 = 0, r2 = 0;
	//				////
	//				Mis_Ru(0);
	//				Mis_Ru(0x400);
	//				Mis_Ru(0x1401);
	//				////
	//				for(int nr = 0; nr<3; nr++)
	//				r1 = (USHORT)(r1 | (((MapSby>>nr)&1)*3)<<(2*nr)) ;
	//				
	//				r2 = (USHORT)(~r1 & 0x3F);
	//		
	//				////
	//				Mkc(ADDR_MKS_3_101, _R3_, _C_MKS_, 0x44);
	//				////
	//				Mkc(ADDR_MKS_3_101, _R2_, _C_MKS_, (USHORT)(r2<<8));
	//				if(r2) Sleep(200);
	//				Mkc(ADDR_MKS_3_101, _R2_, _C_MKS_, 0);
	//				////
	//				Mkc(ADDR_MKS_3_101, _R3_, _C_MKS_, 0);
	//				////////////////////////////////
	//				
	//				Mkc(ADDR_MKS_3_101, _R3_, _C_MKS_, 0x11);
	//				////
	//				Mkc(ADDR_MKS_3_101, _R1_, _C_MKS_, r1);
	//				if(r1) Sleep(200);
	//				Mkc(ADDR_MKS_3_101, _R1_, _C_MKS_, 0);
	//				////
	//				Mkc(ADDR_MKS_3_101, _R3_, _C_MKS_, 0);
	//				////
	//				Mis_Ru(0);
	//				////
	//
	//				break;
	//			}
	//	////////////////////////
	//			case KIABCVMS:
	//			case KIABCVMS01:
	//			case KIACBKR:
	//			{
	//				USHORT r1 = 0, r2 = 0;
	//				////
	//				Mis_Ru(0);
	//				Mis_Ru(0x400);
	//				Mis_Ru(0x1401);
	//				////
	//				r1 = (((MapSby>>0)&1)<<0) | (((MapSby>>1)&1)<<2) | (((MapSby>>2)&1)<<4);
	//
	//				r2 = (((((~MapSby)>>0)&1)<<0) | ((((~MapSby)>>1)&1)<<2) | ((((~MapSby)>>2)&1)<<4))<<8;
	//				
	//				////
	//				DO_WritePort(c7256_0,0, r2);
	//				if(r2) Sleep(200);
	//				DO_WritePort(c7256_0,0, 0);
	//				////////////////////////////////
	//				DO_WritePort(c7256_0,0, r1);
	//				if(r1) Sleep(200);
	//				DO_WritePort(c7256_0,0, 0);
	//				////////////////////////////////
	//				Mis_Ru(0);
	//				////
	//
	//				break;
	//			}
	//	////////////////////////
	//		case KIABVMm:
	//		{
	//			if(!fl_Init_ADRI_OK) return;
	//					
	//			if(MapSby == 0)
	//			{
	//				Mkc(ADDR_MKS_3_101, _R1_, _C_MKS_, 0); 
	//				return;
	//			}
	//			//-----------
	//			USHORT r12 = 0;
	//
	//			
	//			r12 = (0x4*((~MapSby)&1)) | (0x100*(((~MapSby)>>1)&1)) | (0x1000*(((~MapSby)>>2)&1)) \
	//				| (0x40*(pw27_on&1))  | (0x4080*((pw27_on>>1)&1))  | (0x8000*((pw27_on>>2)&1));
	//
	//			Mkc(ADDR_MKS_3_101, _R12_, _C_MKS_, r12); 
	//			Sleep(200);
	//			Mkc(ADDR_MKS_3_101, _R12_, _C_MKS_, 0); 
	//
	//
	//			
	//			/*
	//			r12 = (0x1*(MapSby&1))   \
	//				| (0x40*(pw27_on&1));
	//
	//			Mkc_no_Sleep(ADDR_MKS_3_101, _R12_, _C_MKS_, r12); 
	//			for(int cyc=0; cyc<250000; cyc++) cyc = cyc;
	//
	//			
	//		
	//			r12 = (0x1*(MapSby&1))  | (0x10*((MapSby>>1)&1))    \
	//				| (0x40*(pw27_on&1))| (0x4080*((pw27_on>>1)&1));
	//
	//			Mkc_no_Sleep(ADDR_MKS_3_101, _R12_, _C_MKS_, r12); 
	//			for(cyc=0; cyc<250000; cyc++) cyc = cyc;
	//			*/
	//
	//			r12 = (0x1*(MapSby&1))  | (0x10*((MapSby>>1)&1))   | (0x400*((MapSby>>2)&1)) \
	//				| (0x40*(pw27_on&1))| (0x4080*((pw27_on>>1)&1))| (0x8000*((pw27_on>>2)&1));
	//
	//			
	//
	//			Mkc(ADDR_MKS_3_101, _R12_, _C_MKS_, r12); 
	//			Sleep(200);
	//			Mkc(ADDR_MKS_3_101, _R12_, _C_MKS_, 0); 
	//			//-----------
	//			break;
	//		
	//		}
	//	/////////////////////////
	//	case KIAV4U:
	////	case NOKV4U:
	//			{
	//				USHORT ra=0,rb=0;
	//				MapSby=MapSby&0x7;
	//
	//				for(int i=0;i<3;i++)
	//				{
	//					if(MapSby&(1<<i))
	//					{
	//						ra=ra|(0x3<<(i*2));//вкл
	//					}
	//					else
	//					{
	//						rb=rb|(0x3<<(i*2));//выкл
	//					}
	//				}
	//				
	////				rb=0x3;
	//				//отключения невыбранных для включения
	//				WritePP_PP(1,1,PORT_B,0x0);//
	//				WritePP_PP(1,1,PORT_B,rb);// отключение
	//				Sleep(100);//10
	//				WritePP_PP(1,1,PORT_B,0x0);//
	//				
	//				//включение выбранных для включения
	//				WritePP_PP(1,1,PORT_A,0x0);//
	//				WritePP_PP(1,1,PORT_A,ra);// включение
	//				Sleep(100);//10
	//				WritePP_PP(1,1,PORT_A,0x0);//
	//
	//				USHORT tm;//телеметрия
	//				tm=ReadPP_PP(1,2,PORT_A);
	//
	//				break;
	//			}
	//
	//	////////
	//	case TNAR3K:
	//		{
	//			if(!fl_Init_ADRI_OK) return;
	//
	//			Set_Pit_MPI(ADDR_MPI_TNA, 0);
	//			Sleep(3000);
	//			if(MapSby == 0) return;
	//			Set_Pit_MPI(ADDR_MPI_TNA, MapSby);
	//			break;
	//		}
	//	
	//	////////////////////////
	//	default: return;
	//	};
	///////////////////////////////////////
}
////////////////////////////
void pwCtr_Tech(UINT MapSby) { 	prmdier(">>>>> pwCtr_Tech"); }  // unused
//{
//
//		//////
//	if((Stend_Type!=KIAV4U)&&(Stend_Type!=NOK1VM))
//	{
//		if(!fl_Init_ADRI_OK) return;
//	}
//
//	if(MapSby == -1) return;
//
/////////////////////////////////////////
//	switch(Stend_Type)
//	{
//	
//	////////////////////////
//		case KIABVMm:
//		{
//			if(!fl_Init_ADRI_OK) return;
//					
//			if(MapSby == 0)
//			{
//				Mkc(ADDR_MKS_3_101, _R1_, _C_MKS_, 0); 
//				return;
//			}
//			//-----------
//			USHORT r1 = 0, r2 = 0;
//
//			r2 = (((((((~MapSby)>>0)&1)*1)<<0) | (((((~MapSby)>>1)&1)*1)<<1) | (((((~MapSby)>>2)&1)*1)<<2)) | 0xE0) <<8;
//			Mkc(ADDR_MKS_4, _R2_, _A_MKS_, r2); 
//			Sleep(200);
//			Mkc(ADDR_MKS_4, _R2_, _A_MKS_, 0); 
//
//
//
//			USHORT d_rel = (0xE0 | (1*(MapSby&1)<<0) | (1*((MapSby>>1)&1)<<1) | (1*((MapSby>>2)&1)<<2));
//			Mkc(ADDR_MKS_4, _R1_, _A_MKS_, d_rel); 
//			Sleep(200);
//			Mkc(ADDR_MKS_4, _R1_, _A_MKS_, 0); 
//			//-----------
//			break;
//		
//		}
//	////////////////////////
//	default: return;
//	};
/////////////////////////////////////////
//}
////////////////////////////
static float volt_MIS = 0;
void ptPut_U(float U)		// unused
{
	//if(U > 1.6) return;
	//volt_MIS = U;
	prmdier(">>>>> ptPut_U");
}
///////////////////////////
void ptPut_on(UINT MapSby, UINT Lin) {	prmdier(">>>>> ptPut_on");
}
//{
//	if(Lin == -1) return;
//	if(!fl_Init_ADRI_OK) return;
//
//	switch(Stend_Type)
//	{
//	case KIA101:
//	case KIABVM:
//	case KIABVMm:
//		{
//			Stop_Int_MVU(); // откл МВУ
//			WriteRegMVU(_RKS_MVU_, 0);	
//			Mkc_Null(ADDR_MKS_1);
//			Mkc_Null(ADDR_MKS_2);
//			if(!MapSby) return;
//			////
//			Mkc(ADDR_MKS_2,  _R3_, (USHORT)MapSby, 0x11);
//			Mkc(ADDR_MKS_2,  _R1_, (USHORT)MapSby, (USHORT)(1<<Lin));
//			Mis_Upor(volt_MIS, 0);
//			break;
//		}
//	///////////////
//	case KIABCVMS:
//		{
//			Mis_Ru(0);
//			Mkc_Null(ADDR_MKS_1);
//			Mkc_Null(ADDR_MKS_2);
//			if(!MapSby) return;
//			USHORT rg12 = (USHORT)((1<<Lin) | (1<<(Lin+8)));
//			////
//			switch(MapSby)
//			{
//			case 1:
//				{	
//					Mkc(ADDR_MKS_2,  _R3_, _A_MKS_, 0x11);
//					Mkc(ADDR_MKS_2,  _R1_, _A_MKS_, rg12);
//					break;
//				}
//			case 2:
//				{	
//					Mkc(ADDR_MKS_2,  _R3_, _A_MKS_, 0x44);
//					Mkc(ADDR_MKS_2,  _R2_, _A_MKS_, rg12);
//					break;
//				}
//			case 3:
//				{	
//					Mkc(ADDR_MKS_2,  _R3_, _A_MKS_, 0x55);
//					Mkc(ADDR_MKS_2,  _R12_, _A_MKS_, rg12);
//					break;
//				}
//			case 4:
//				{	
//					Mkc(ADDR_MKS_2,  _R3_, _B_MKS_, 0x11);
//					Mkc(ADDR_MKS_2,  _R1_, _B_MKS_, rg12);
//					break;
//				}
//			case 5:
//				{	
//					Mkc(ADDR_MKS_2,  _R3_, _AB_MKS_, 0x11);
//					Mkc(ADDR_MKS_2,  _R1_, _AB_MKS_, rg12);
//					break;
//				}
//			case 6:
//				{	
//					Mkc(ADDR_MKS_2,  _R3_, _A_MKS_,  0x44);
//					Mkc(ADDR_MKS_2,  _R3_, _B_MKS_,  0x11);
//					Mkc(ADDR_MKS_2,  _R12_, _AB_MKS_,rg12);
//					break;
//				}
//			case 7:
//				{	
//					Mkc(ADDR_MKS_2,  _R3_, _A_MKS_,  0x55);
//					Mkc(ADDR_MKS_2,  _R3_, _B_MKS_,  0x11);
//					Mkc(ADDR_MKS_2,  _R12_, _AB_MKS_,rg12);
//					break;
//				}
//			
//			};
//
//
//			Mis_Upor(volt_MIS, 0);
//			break;
//		}
//	///////////////
//	case KIABCVMS01:
//		{
//			Mis_Ru(0);
//			Mkc_Null(ADDR_MKS_1);
//			Mkc_Null(ADDR_MKS_2);
//			if(!MapSby) return;
//			if(Lin>3) return;
//			
//			USHORT rg12 = (USHORT)((((MapSby>>0)&1)<<Lin)||(((MapSby>>1)&1)<<(Lin+4))||(((MapSby>>2)&1)<<(Lin+8)));
//			
//			////
//			Mkc(ADDR_MKS_2,  _R3_, _A_MKS_, 0x55);
//			Mkc(ADDR_MKS_2,  _R12_, _A_MKS_, rg12);
//
//
//			Mis_Upor(volt_MIS, 0);
//			break;
//		}
//	default: return;
//	};
//
//}
/////////////////////////
void ptPut_off(UINT MapSby, UINT Lin) {	prmdier(">>>>> ptPut_off");
}
//{
//	if(Lin == -1) return;
//	if(!fl_Init_ADRI_OK) return;
//	///////////////////////////
//	switch(Stend_Type)
//	{
//	case KIA101:
//	case KIABVM:
//	case KIABVMm:
//		{
//			Lin = 0;
//			Mkc(ADDR_MKS_2,  _R1_, (USHORT)MapSby, 0);
//			Mis_Ru(0);
//			break;
//		}
//	case KIABCVMS:
//	case KIABCVMS01:
//		{
//			Lin = 0;
//			Mkc_Null(ADDR_MKS_2);
//			Mis_Ru(0);
//			break;
//		
//		}
//	default: return;
//	};
//	///////////////////////////
//}
///////////////////////
UINT ptGet_i0(UINT MapSby, UINT Lin) { 	prmdier(">>>>> ptGet_i0");
return 0; }
//{
//
//	double Iut = 0;//Get_Param(_IutP_, 1);
//	if(Lin == -1) return 0;
//	if(!fl_Init_ADRI_OK) return 0;
//	///////////////////////////////////
//	switch(Stend_Type)
//	{
//	case KIACBK:
//		{
//			Stop_Int_MVU(); // откл МВУ
//			WriteRegMVU(_RKS_MVU_, 0);	
//			Mkc_Null(ADDR_MKS_1); 
//			Mkc_Null(ADDR_MKS_2);
//
//			if(Lin>8) return 0;
//			if(Lin>4) Lin = Lin+3;
//
//			Mkc(ADDR_MKS_2,  _R3_, _A_MKS_, 5);
//			Mkc(ADDR_MKS_2,  _R12_, _A_MKS_, (USHORT)(1<<Lin));
//			Iut = Get_Param(_Iut10_, 1);
//
//			Mkc_Null(ADDR_MKS_2);
//			return (UINT)(Iut*1000000);
//
//		}
//	/////////////
//	case KIA101:
//	case KIABVM:
//	case KIABVMm:
//		{
//			Stop_Int_MVU(); // откл МВУ
//			WriteRegMVU(_RKS_MVU_, 0);	
//			Mkc_Null(ADDR_MKS_1); 
//			Mkc_Null(ADDR_MKS_2);
//			Mkc(ADDR_MKS_3_101,  _R123_, _B_MKS_, 0);
//			if((!MapSby) || (Lin > 23)) return 0;
//	
//			if(Lin <= 7)
//			{
//				Mkc(ADDR_MKS_1,  _R3_, (USHORT)MapSby, 1);
//				Mkc(ADDR_MKS_1,  _R1_, (USHORT)MapSby, (USHORT)(1<<Lin));
//				Iut = Get_Param(_IutP_, 1);
//			}
//			///
//			if((Lin > 7)&&(Lin < 16)) 
//			{
//				Mkc(ADDR_MKS_1,  _R3_, (USHORT)MapSby, 0x10);
//				Lin = Lin - 8;
//				Mkc(ADDR_MKS_1,  _R1_, (USHORT)MapSby, (USHORT)(1<<Lin));
//				Iut = Get_Param(_IutP_, 1);
//			}
//			////
//			if(Lin >= 16)
//			{
//				Lin = Lin - 16;
//				Mkc(ADDR_MKS_3_101,  _R3_, _B_MKS_, 4);
//				Mkc(ADDR_MKS_3_101,  _R2_, _B_MKS_, (USHORT)(1<<(Lin+8)));
//				Iut = Get_Param(_Iut10_, 1);
//			
//			}
//			return (UINT)(Iut*1000000);
//		}
//
//	/////////////
//		case KIABCVMS:
//		{
//			Mkc_Null(ADDR_MKS_1); 
//			Mkc_Null(ADDR_MKS_2);
////			Mkc(ADDR_MKS_3,  _R123_, _B_MKS_, 0);
//			if((!MapSby) || (Lin > 24)) return 0;
//	
//			if(Lin <= 7)
//			{
//				
//				if(MapSby==1)
//				{
//					Mkc(ADDR_MKS_1,  _R3_, _B_MKS_, 0x1);
//					Mkc(ADDR_MKS_1,  _R1_, _B_MKS_, (USHORT)(1<<Lin));
//					Iut = Get_Param(_IutP_, 1);
//				}
//				if(MapSby==2)
//				{
//					Mkc(ADDR_MKS_1,  _R3_, _B_MKS_, 0x4);
//					Mkc(ADDR_MKS_1,  _R2_, _B_MKS_, (USHORT)(1<<(Lin+8)));
//					Iut = Get_Param(_IutP_, 1);
//				}
//				if(MapSby==4)
//				{
//					Mkc(ADDR_MKS_1,  _R3_, _C_MKS_, 1);
//					Mkc(ADDR_MKS_1,  _R1_, _C_MKS_, (USHORT)(1<<Lin));
//					Iut = Get_Param(_IutP_, 1);
//				}
//				
//			}
//			///
//			if((Lin > 7)&&(Lin < 16)) 
//			{
//				
//			}
//			////
//			if(Lin >= 16)
//			{
//				Lin = Lin - 16;
//				Mkc(ADDR_MKS_1,  _R3_, _A_MKS_, 0x5);
//				Mkc(ADDR_MKS_1,  _R12_, _A_MKS_, (USHORT)(1<<Lin));
//				Iut = Get_Param(_Iut10_, 1);
//			
//			}
//			return (UINT)(Iut*1000000);
//		}
//	/////////////
//		case KIABCVMS01:
//		{
//			Mkc_Null(ADDR_MKS_1); 
//			Mkc_Null(ADDR_MKS_2);
////			Mkc(ADDR_MKS_3,  _R123_, _B_MKS_, 0);
//			if((!MapSby) || (Lin > 24)) return 0;
//	
//			if(Lin <= 7)
//			{
//				
//				Mkc(ADDR_MKS_1,  _R3_, _B_MKS_, 0x1);
//				Mkc(ADDR_MKS_1,  _R1_, _B_MKS_, (USHORT)(1<<Lin));
//				Iut = Get_Param(_Iut10_, 1);
//			}
//			///
//			if((Lin > 7)&&(Lin < 16)) 
//			{
//				Mkc(ADDR_MKS_1,  _R3_, _C_MKS_, 1);
//				Mkc(ADDR_MKS_1,  _R1_, _C_MKS_, (USHORT)(1<<Lin));
//				Iut = Get_Param(_Iut10_, 1);
//			}
//			////
//			if(Lin >= 16)
//			{
//				Lin = Lin - 16;
//				Mkc(ADDR_MKS_1,  _R3_, _A_MKS_, 0x5);
//				Mkc(ADDR_MKS_1,  _R12_, _A_MKS_, (USHORT)(1<<Lin));
//				Iut = Get_Param(_Iut10_, 1);
//			
//			}
//			return (UINT)(Iut*1000000);
//		}
//	/////////////
//		case KIACBKR:
//		{
//			Mkc(ADDR_MKS_1,  _R123_, _A_MKS_, 0);
//			
//			if((!MapSby) || (Lin > 24)) return 0;
//	
//			if(Lin <= 7)
//			{
//						
//			}
//			///
//			if((Lin > 7)&&(Lin < 16)) 
//			{
//				
//			}
//			////
//			if(Lin >= 16)
//			{
//				Lin = Lin - 16;
//				Mkc(ADDR_MKS_1,  _R3_, _A_MKS_, 0x5);
//				Mkc(ADDR_MKS_1,  _R12_, _A_MKS_, (USHORT)(1<<Lin));
//				Iut = Get_Param(_Iut10_, 1);
//			
//			}
//			return (UINT)(Iut*1000000);
//		}
//	/////////////
//	default: return 0;
//	};
//	///////////////////////////////////
//
//}
////////////////////////

UINT ptGet_u1(UINT MapSby, UINT Lin) { 	prmdier(">>>>> ptGet_u1");
return 0;  }
//{	
//	if(!fl_Init_ADRI_OK) return 0;
//	//if(flag_TNA_CBK)return 0;
//	if(Lin == -1) return 0;
//	////
//	double Uost = 0;
//
//	/////////////////////////////
//	switch(Stend_Type)
//	{
//	case KIACBK:
//		{
//			Stop_Int_MVU(); // откл МВУ
//			WriteRegMVU(_RKS_MVU_, 0);	
//			Mkc_Null(ADDR_MKS_1); 
//			Mkc_Null(ADDR_MKS_2);
//
//			if(Lin>8) return 0;
//			if(Lin>4) Lin = Lin+3;
//
//			Mkc(ADDR_MKS_2,  _R3_, _A_MKS_, 5);
//			Mkc(ADDR_MKS_2,  _R12_, _A_MKS_, (USHORT)(1<<Lin));
//			
//			Uost = Get_Param(_Uost10_, 1);
//			Mkc_Null(ADDR_MKS_2);
//
//			return (UINT)(Uost*1000);
//
//		}
//	/////////////
//	case KIA101:
//	case KIABVM:
//	case KIABVMm:
//		{
//			Stop_Int_MVU(); // откл МВУ
//			WriteRegMVU(_RKS_MVU_, 0);	
//			Mkc_Null(ADDR_MKS_1); 
//			Mkc_Null(ADDR_MKS_2);
//			Mkc(ADDR_MKS_3_101,  _R123_, _B_MKS_, 0);
//			if((!MapSby) || (Lin > 23)) return 0;
//			/////
//			/////////////////////
//			if(Lin <= 7)
//			{
//				Mkc(ADDR_MKS_1,  _R3_, (USHORT)MapSby, 1);
//				Mkc(ADDR_MKS_1,  _R1_, (USHORT)MapSby, (USHORT)(1<<Lin));
//				Uost = Get_Param(_Uost10_, 1);
//			}
//			///
//			if((Lin > 7)&&(Lin < 16)) 
//			{
//				Mkc(ADDR_MKS_1,  _R3_, (USHORT)MapSby, 0x10);
//				Lin = Lin - 8;
//				Mkc(ADDR_MKS_1,  _R1_, (USHORT)MapSby, (USHORT)(1<<Lin));
//				Uost = Get_Param(_Uost10_, 1);
//			}
//			////
//			if(Lin >= 16)
//			{
//				Lin = Lin - 16;
//				Mkc(ADDR_MKS_3_101,  _R3_, _B_MKS_, 4);
//				Mkc(ADDR_MKS_3_101,  _R2_, _B_MKS_, (USHORT)(1<<(Lin+8)));
//				Uost = Get_Param(_Uost10_, 1);
//			
//			}
//			
//				
//				//Mkc(ADDR_MKS_1,  _R3_, (USHORT)MapSby, 021);
//				
//				
//				Mkc_Null(ADDR_MKS_1);
//				Mkc(ADDR_MKS_3_101,  _R123_, _B_MKS_, 0);
//
//		return (UINT)(Uost*1000);
//		}
//
//		/////////////
//		case KIABCVMS:
//		{
//			Mkc_Null(ADDR_MKS_1); 
//			Mkc_Null(ADDR_MKS_2);
//	//		Mkc(ADDR_MKS_3,  _R123_, _B_MKS_, 0);
//			if((!MapSby) || (Lin > 24)) return 0;
//	
//			if(Lin <= 7)
//			{
//				
//				if(MapSby==1)
//				{
//					Mkc(ADDR_MKS_1,  _R3_, _B_MKS_, 0x1);
//					Mkc(ADDR_MKS_1,  _R1_, _B_MKS_, (USHORT)(1<<Lin));
//					Uost = Get_Param(_UostP_, 1);
//				}
//				if(MapSby==2)
//				{
//					Mkc(ADDR_MKS_1,  _R3_, _B_MKS_, 0x4);
//					Mkc(ADDR_MKS_1,  _R2_, _B_MKS_, (USHORT)(1<<(Lin+8)));
//					Uost = Get_Param(_UostP_, 1);
//				}
//				if(MapSby==4)
//				{
//					Mkc(ADDR_MKS_1,  _R3_, _C_MKS_, 1);
//					Mkc(ADDR_MKS_1,  _R1_, _C_MKS_, (USHORT)(1<<Lin));
//					Uost = Get_Param(_UostP_, 1);
//				}
//				
//			}
//			///
//			if((Lin > 7)&&(Lin < 16)) 
//			{
//				
//			}
//			////
//			if(Lin >= 16)
//			{
//				Lin = Lin - 16;
//				Mkc(ADDR_MKS_1,  _R3_, _A_MKS_, 0x5);
//				Mkc(ADDR_MKS_1,  _R12_, _A_MKS_, (USHORT)(1<<Lin));
//				Uost = Get_Param(_Uost10_, 1);
//			
//			}
//			return (UINT)(Uost*1000);
//		}
//	/////////////
//		case KIABCVMS01:
//		{
//			Mkc_Null(ADDR_MKS_1); 
//			Mkc_Null(ADDR_MKS_2);
//	//		Mkc(ADDR_MKS_3,  _R123_, _B_MKS_, 0);
//			if((!MapSby) || (Lin > 24)) return 0;
//	
//			if(Lin <= 7)
//			{
//				
//					Mkc(ADDR_MKS_1,  _R3_, _B_MKS_, 0x1);
//					Mkc(ADDR_MKS_1,  _R1_, _B_MKS_, (USHORT)(1<<Lin));
//					Uost = Get_Param(_Uost10_, 1);
//			}
//			///
//			if((Lin > 7)&&(Lin < 16)) 
//			{
//					Mkc(ADDR_MKS_1,  _R3_, _C_MKS_, 1);
//					Mkc(ADDR_MKS_1,  _R1_, _C_MKS_, (USHORT)(1<<Lin));
//					Uost = Get_Param(_Uost10_, 1);				
//			}
//			////
//			if(Lin >= 16)
//			{
//				Lin = Lin - 16;
//				Mkc(ADDR_MKS_1,  _R3_, _A_MKS_, 0x5);
//				Mkc(ADDR_MKS_1,  _R12_, _A_MKS_, (USHORT)(1<<Lin));
//				Uost = Get_Param(_Uost10_, 1);
//			
//			}
//			return (UINT)(Uost*1000);
//		}
//	/////////////
//		case KIACBKR:
//		{
//			Mkc(ADDR_MKS_1,  _R123_, _A_MKS_, 0);
//	
//			if((!MapSby) || (Lin > 24)) return 0;
//	
//			if(Lin <= 7)
//			{
//								
//			}
//			///
//			if((Lin > 7)&&(Lin < 16)) 
//			{
//				
//			}
//			////
//			if(Lin >= 16)
//			{
//				Lin = Lin - 16;
//				Mkc(ADDR_MKS_1,  _R3_, _A_MKS_, 0x5);
//				Mkc(ADDR_MKS_1,  _R12_, _A_MKS_, (USHORT)(1<<Lin));
//				Uost = Get_Param(_Uost10_, 1);
//			
//			}
//			return (UINT)(Uost*1000);
//		}
//	/////////////
//	default: return 0;
//	};
//	/////////////////////////////
//}
///////////////////

UINT ptGet_flg()
{
	//if(!fl_Init_ADRI_OK) return (UINT)-1;
	//return Mis_Rez(2);
	prmdier(">>>>> ptGet_flg");
	return 0; 
}
///////////////////
static BOOL fl_Rn = FALSE;
void Set_Rn()
{	
	prmdier(">>>>> ptGet_u1");
	//switch(Stend_Type)
	//{
	//case TNACBK:{fl_Rn = TRUE; break;}
	//default: return;
	//};
	///*
	//if(!flag_TNA_CBK) return;
	//fl_Rn = TRUE;
	//*/
}
///////////////////
static void Send_Int_MVU(UINT len_ns, UINT per_sig, UINT amp, USHORT kol);

void imPut_on(UINT MapSby, UINT Lin, UINT L,UINT k,UINT U, UINT Cnt)
{
	//prmdier(">>>>> imPut_on");
	if(Lin == -1) return ;
	if(!MapSby) return;
	CString tmp;
	tmp.Format("Lin=%i, L=%i,  k=%i,  u=%i, Cnt=%i,  MapSby=%i", Lin, L, k, U, Cnt, MapSby);
	prmdier(tmp);
	if (!VISAWRAP.IsValid())
	{
		prmdi("# Ошибка инициализации устройств VISA, выполнение невозможно");
		return;
	}
	VISAWRAP.Interrupt(Lin, U, L);
	//
	//	if(!fl_Init_ADRI_OK) return;
	//	if(Lin == -1) return ;
	//	Mis_Ru(0);
	//	/////////////////////////////////////
	//	switch(Stend_Type)
	//	{
	//	case TNACBK:
	//	case KIACBK:
	//		{
	//			Mkc_Null(ADDR_MKS_1);
	//			////
	//			if(fl_Rn)
	//			{
	//				Mkc(ADDR_MKS_1,  _R1_,  _C_MKS_, 0x2);
	//				Mkc(ADDR_MKS_1,  _R3_,  _C_MKS_, 0x11);
	//			}
	//			////
	//			
	//			/////////////
	//			//if(!MapSby) return;
	//			USHORT curr_ch = _A_MKS_;
	//			USHORT dat_R12 = 0;
	//			if((Lin >= 0)&&(Lin <= 7))   { curr_ch = _A_MKS_; dat_R12 = (USHORT)(1<<(2*Lin));}
	//			if((Lin >= 8)&&(Lin <= 15))  { curr_ch = _B_MKS_; dat_R12 = (USHORT)(1<<(2*(Lin - 8)));}
	//			if((Lin >= 16)&&(Lin <= 23)) { curr_ch = _A_MKS_; dat_R12 = (USHORT)(1<<(2*(Lin-16)+1));}
	//			 { curr_ch = _B_MKS_; dat_R12 = (USHORT)(1<<(2*(Lin-24)+1));}
	//			/////////////
	//			Mkc(ADDR_MKS_1,  _R3_,  curr_ch, 0x55);
	//			Mkc(ADDR_MKS_1,  _R12_, curr_ch, dat_R12);
	//			
	//			break;
	//		}
	//	////////////
	//	case KIA101:
	//	case KIABVM:
	//	case KIABVMm:
	//		{
	//			Mkc_Null(ADDR_MKS_1);
	//			Mkc_Null(ADDR_MKS_2);
	//			if(!MapSby) return;//||((Lin > 7)&&((Lin==70)||(Lin==71))))  return;
	//			if((Lin > 7)&&(Lin!= 70)&&(Lin !=71)) return;
	//
	//			////
	//			UINT adr_curr_MKS = ADDR_MKS_2;
	//			if((Lin > 3)&&(Lin < 7)) {adr_curr_MKS = ADDR_MKS_1; Lin = Lin - 2;}
	//			if((Lin == 7) || (Lin == 70)) Lin = 4;
	//			if(Lin == 71) Lin = 5;
	//
	//			Mkc((USHORT)adr_curr_MKS,  _R3_, (USHORT)MapSby, 0x44);
	//			Mkc((USHORT)adr_curr_MKS,  _R2_, (USHORT)MapSby, (USHORT)(1<<(Lin+8)));
	//			break;
	//		}
	//	////////////
	//	case KIAV4U:
	////	case NOKV4U:
	//		{
	//			//останов всего
	//			A1_WriteDword (hIRQ, 2, RU,0x00000000);
	//
	//			A1_WriteDword (hIRQ, 2, 0x60,0xFFC0002D);//MET9
	//			A1_WriteDword (hIRQ, 2, 0x64,0xFFC0002D);//MET10
	//			A1_WriteDword (hIRQ, 2, 0x68,0xFFC0002D);//MET11
	//			A1_WriteDword (hIRQ, 2, 0x6C,0xFFC0002D);//MET12
	//
	//			A1_WriteDword (hIRQ, 2, 0x10,0xFFFFF0FF);//ВЫХОДНЫЕ МАСКИ, ОТКРЫЛИ  9 10 11 12(прерывания)
	//
	//			USHORT vekt=MapSby;
	//			A1_WriteDword (hIRQ, 2, 0x0,(vekt&0xF)<<24);//выдача прерываний (МЕТ 9,10,11,12) длительность - 5мкс
	//			break;
	//		}
	//	////////////
	//	case KIABCVMS:
	//		{
	//			Mkc_Null(ADDR_MKS_1);
	//			Mkc_Null(ADDR_MKS_2);
	//			if(!MapSby) return;
	//			if(Lin > 3) return;
	//			
	//			IPV_Set_Module_Adr(ADDR_IPV);
	//			IPV_Start_Stop(0);
	//			//UINT  num_IS = ((1<<Lin)&((MapSby>>0)&1)) | ((1<<(Lin+4))&((MapSby>>1)&1)) | ((1<<(Lin+8))&((MapSby>>2)&1));
	//			UINT  num_IS = ( (((MapSby>>0)&1)<<Lin) | (((MapSby>>1)&1)<<(Lin+4)) | (((MapSby>>2)&1)<<(Lin+8)) );
	//			IPV_Set_Amp ((((float)U)/1000)+1);
	//			IPV_Send_Imp_Vect_ns (num_IS, L, L, Cnt);
	//		return;
	//		}
	//	////////////
	//	case KIABCVMS01:
	//		{
	//			Mkc_Null(ADDR_MKS_1);
	//			Mkc_Null(ADDR_MKS_2);
	//			if(!MapSby) return;
	//			if(Lin > 4) return;
	//			
	//			IPV_Set_Module_Adr(ADDR_IPV);
	//			IPV_Start_Stop(0);
	//
	//			UINT  num_IS = ( (((MapSby>>0)&1)<<Lin) | (((((MapSby>>1)&1)<<Lin)&0x1E)<<5) | (((MapSby>>2)&1)<<(Lin+10)) );
	//			
	//			IPV_Set_Amp ((((float)U)/1000)+1);
	//			IPV_Send_Imp_Vect_ns (num_IS, L, L, Cnt);
	//		return;
	//		}
	//	////////////
	//	case KIACBKR: 
	//		{
	//			
	//			if(Lin > 3) return;
	//			
	//			UINT  num_IS = 0;
	//
	//			if(Lin < 2) num_IS  = (((MapSby>>0)&1)<<(Lin+0)) | (((MapSby>>1)&1)<<(Lin+2)) | (((MapSby>>2)&1)<<(Lin+4)) ;
	//			else num_IS =  (((MapSby>>0)&1)<<(Lin*3+0)) | (((MapSby>>1)&1)<<(Lin*3+1)) | (((MapSby>>2)&1)<<(Lin*3+2));
	//
	//			IPV_Set_Module_Adr(ADDR_IPV);
	//			IPV_Start_Stop(0);
	//
	//			IPV_Set_Amp ((((float)U)/1000)+1);
	//			IPV_Send_Imp_Vect_ns (num_IS, L, L, Cnt);
	//		return;
	//		}
	//	////////////
	//	default: return;
	//	};
	//	/////////////////////////////////////
	//	Sleep(100);
	//	Send_Int_MVU(L, k, U, (USHORT)Cnt);
}

//////////////////////
static void Send_Int_MVU(UINT len_ns, UINT per_sig, UINT amp, USHORT kol)
{
	prmdier(">>>>> Send_Int_MVU");
	////////
	//if(!fl_Init_ADRI_OK) return;
	////////
	//if(amp > 8500) return;
	//
	//if((per_sig < 2)||( per_sig > 16)) return;
	//else per_sig = per_sig - 2;
	//////////////

	//USHORT kod_rfp = 0;
	//USHORT disk = 0;
	//USHORT kol_d = 0;
	/////// Формирование кода РФП
	//	if(len_ns <= 3750)
	//	{
	//		disk = 3; // 250ns
	//		//kol_d = (USHORT)(div(len_ns, 250).quot);
	//		kol_d = (USHORT)(len_ns/250);
	//	}
	//	else
	//	{
	//		disk = 2; // 500ns
	//		//kol_d = (USHORT)(div(len_ns, 500).quot);
	//		kol_d = (USHORT)(len_ns/500);
	//	}
	//	kod_rfp = (USHORT)((kol<<12)|(per_sig << 8)|(kol_d<<4)|(disk<<1));
	///////
	//USHORT kod_rcap = (USHORT)(((USHORT)(floor((float)amp/58.5))) << 8);
	//WriteRegMVU(_RFP_MVU_, 0);//Останов бесконечной последовательности
	///////////////
	//WriteRegMVU(_RCAP_MVU_, kod_rcap);
	//WriteRegMVU(_RKS_MVU_, 037400);	
	//WriteRegMVU(_RFP_MVU_, kod_rfp);	
	//Sleep(100);
	//kod_rfp = (USHORT)(kod_rfp | 1);   // Запуск последовательности
	//WriteRegMVU(_RFP_MVU_, kod_rfp);	 //
	//////////////

}
////////
void imPut_off() 
{
	//if(!fl_Init_ADRI_OK) return;

	//switch(Stend_Type)
	//{
	//case KIABCVMS: return;
	//case KIABCVMS01: return;
	//case KIACBKR: return;
	//default: break;
	//};
	//////
	//WriteRegMVU(_RFP_MVU_, 0);	
	//WriteRegMVU(_RKS_MVU_, 0);	
	//Mkc_Null(ADDR_MKS_1);
	//////
	////if(!flag_TNA_CBK) Mkc_Null(ADDR_MKS_2);
	//switch(Stend_Type)
	//{
	//case TNACBK: return;
	//default: Mkc_Null(ADDR_MKS_2);
	//};
	prmdier(">>>>> imPut_off");


}
///////////////
///////////////
void imGet_on(UINT MapSby, UINT Lin) {	prmdier(">>>>> imGet_on");
}
//{	
//	if(Lin == -1) return ;
//	if(!fl_Init_ADRI_OK) return;
//
//	//if((flag_TNA_CBK)||(flag_KIA_CBK)) return;
//	/////////////
//	switch(Stend_Type)
//	{
//	case TNACBK:
//	case KIACBK:
//		/////////////////
//	case KIACBKR:{
//		
//			IPV_Start_Stop(0);
//			IPV_Set_Module_Adr(ADDR_IPV);
//			IPV_Set_Amp (5.0);        // ????????? ??????? 5 ?????
//			IPV_Set_Comp ((float)2.4, (float)-12.8);
//			IPV_Set_Pause1 (40);
//
//			IPV_Set_Mode (32, 100, FALSE, FALSE);
//
//			/////////////////////
//			UINT mas[100];	
//			memset(mas, 0, sizeof(UINT)*100);
//
//			
//			IPV_Write_OZU(0, 0, 100, (UINT*)mas);
//			IPV_Write_OZU(1, 0, 100, (UINT*)mas);
//			
//			IPV_Set_Adr (0, 100);
//			/////////////////////
//			IPV_Start_Stop(1);
//				
//			return;
//				 }
//		/////////////////
//	case KIABCVMS:{return;}
//	case KIABCVMS01:{return;}
//	};
//	/////////////
//	Stop_Int_MVU(); // ioee IAO
//	WriteRegMVU(_RKS_MVU_, 0);	
//	Mkc_Null(ADDR_MKS_1); 
//	Mkc_Null(ADDR_MKS_2);
//	Mis_Ru(0);
//	if(Lin > 3) return;
//	if(!MapSby) return;
//	if((MapSby!=1)&&(MapSby!=2)&&(MapSby!=4)) return;
//	USHORT dat_RG2 = 0;
//	USHORT dat_RG3 = 0x44;
//	//////////
//	USHORT curr_MKS = ADDR_MKS_2;
//	if(Lin <= 1)
//	{
//		dat_RG2 = (USHORT)(1<<(Lin+14));
//	}
//	/////
//	if(Lin > 1)
//	{
//		curr_MKS = ADDR_MKS_1;
//		dat_RG2 = (USHORT)(1<<(Lin+6));
//	}
//	
//	Mkc(curr_MKS,  _R3_, (USHORT)MapSby, dat_RG3);
//	Mkc(curr_MKS,  _R2_, (USHORT)MapSby, dat_RG2);
//	//////////
//	USHORT dat_RKS = 0;
//	switch(MapSby)
//	{
//	case 1:{dat_RKS = 0xD;break;}
//	case 2:{dat_RKS = 0x32;break;}
//	case 4:{dat_RKS = 0xC3;break;}
//	};
//	WriteRegMVU(_RKS_MVU_, dat_RKS);	
//	ReadRegMVU(_RVS_MVU_);	
//
//}
//////////
UINT imGet_off() 
{ 	
	prmdier(">>>>> imGet_off");
	return 0; 
}

void pko(UINT MapSby_tr, UINT MapSby_rs, BOOL Reset_Reg_PKO) 
{	
	prmdier(">>>>> Переключение канала ПКО");
	if (!MapSby_rs)
		return; // игнорируем 0 команду - отсутствие переключения канала
	VISAWRAP.GetPko()->SwitchVM((eCBK_VM)MapSby_rs);
}

///////////////////////
void Catch_Set(BOOL p, BOOL t, BOOL w, BOOL r, UINT adr)
{
	//prmdier("+++++ Catch_Set");
	////////////////
	aau.dat_reg = 0;
	CHECK_PKO(Pko(WREG,
		OU,	//	номер ОУ
		RRec2,	//	либо номер регистра,либо адрес в ЗУ,скорость
		4,	//	кол-во информационных байт, либо команда
		aau.buf	//	указатель на буфер обмена
		), 4);
	////////////////
	aau.dat_reg = 0xFFFFFFF3;
	/////////
	CHECK_PKO(Pko(WREG,
		OU,	//	номер ОУ
		REvnt,	//	либо номер регистра,либо адрес в ЗУ,скорость
		4,	//	кол-во информационных байт, либо команда
		aau.buf	//	указатель на буфер обмена
		), 4);
	//////////
	UINT data = 0x88;
	aau.dat_reg = data;
	//////////////////
	CHECK_PKO(Pko(WREG,
		OU,	//	номер ОУ
		RAcW2,	//	либо номер регистра,либо адрес в ЗУ,скорость
		4,	//	кол-во информационных байт, либо команда
		aau.buf	//	указатель на буфер обмена
		), 4);
	/////
	CHECK_PKO(Pko(WREG,
		OU,	//	номер ОУ
		RAcR2,	//	либо номер регистра,либо адрес в ЗУ,скорость
		4,	//	кол-во информационных байт, либо команда
		aau.buf	//	указатель на буфер обмена
		), 4);
	//////////////////

	if(t){ data = data & 0xFFFFFFF7; data = data | 0x4;}
	if(p){ data = data & 0xFFFFFF7F; data = data | 0x40;}
	/////
	aau.dat_reg = data;
	if(w)
	{
		w=1;
		CHECK_PKO(Pko(WREG,
			OU,	//	номер ОУ
			RAcW2,	//	либо номер регистра,либо адрес в ЗУ,скорость
			4,	//	кол-во информационных байт, либо команда
			aau.buf	//	указатель на буфер обмена
			), 4);
	}
	////
	if(r)
	{
		r=1;
		CHECK_PKO(Pko(WREG,
			OU,	//	номер ОУ
			RAcR2,	//	либо номер регистра,либо адрес в ЗУ,скорость
			4,	//	кол-во информационных байт, либо команда
			aau.buf	//	указатель на буфер обмена
			), 4);
	}
	/////
	adr = adr & 0xFFFFFFFC;
	aau.dat_reg = (adr | (w<<1) | r);
	CHECK_PKO(Pko(WREG,
		OU,	//	номер ОУ
		RRec2,	//	либо номер регистра,либо адрес в ЗУ,скорость
		4,	//	кол-во информационных байт, либо команда
		aau.buf	//	указатель на буфер обмена
		), 4);


}
///////////////////////
int Catch_Get()
{
	//prmdier("+++++ Catch_Get");
	aau.dat_reg = 0;
	/////////
	CHECK_PKO(Pko(RREG,
		OU,	//	номер ОУ
		REvnt,	//	либо номер регистра,либо адрес в ЗУ,скорость
		4,	//	кол-во информационных байт, либо команда
		aau.buf	//	указатель на буфер обмена
		), 4);
	aau.dat_reg = (aau.dat_reg>>2) & 0x3;
	switch(aau.dat_reg)
	{
	case 0: return 0;
	case 1: return 2;
	case 2: return 1;
	case 3: return 3;
	};
	return 0;
}
///////////////////////
void Catch_off()
{
	//prmdier("+++++ Catch_off");
	aau.dat_reg = 0;
	CHECK_PKO(Pko(WREG,
		OU,	//	номер ОУ
		RRec2,	//	либо номер регистра,либо адрес в ЗУ,скорость
		4,	//	кол-во информационных байт, либо команда
		aau.buf	//	указатель на буфер обмена
		), 4);
	///////////////////////
	aau.dat_reg = 0x88;
	//////////////////
	CHECK_PKO(Pko(WREG,
		OU,	//	номер ОУ
		RAcW2,	//	либо номер регистра,либо адрес в ЗУ,скорость
		4,	//	кол-во информационных байт, либо команда
		aau.buf	//	указатель на буфер обмена
		), 4);
	/////
	CHECK_PKO(Pko(WREG,
		OU,	//	номер ОУ
		RAcR2,	//	либо номер регистра,либо адрес в ЗУ,скорость
		4,	//	кол-во информационных байт, либо команда
		aau.buf	//	указатель на буфер обмена
		), 4);
	///////////////////////
	aau.dat_reg = 0xFFFFFFF3;
	/////////
	CHECK_PKO(Pko(WREG,
		OU,	//	номер ОУ
		REvnt,	//	либо номер регистра,либо адрес в ЗУ,скорость
		4,	//	кол-во информационных байт, либо команда
		aau.buf	//	указатель на буфер обмена
		), 4);
	//////////
}
///////////////////////

double Get_Curr_Pit_start()
{
	//	if(!fl_Init_ADRI_OK) return 0;
	//
	//	if(Stend_Type == TNACBK) return 0;
	//	/////
	//	double aa[5];
	//	double tm_a = -7;
	//	int max_ind = 0;
	//	////
	//	Measur_MKP(_p27V_, _U_);
	////	Sleep(200);
	////	Get_Param(_Umkc_,  0);
	//	Sleep(150);
	//	/*
	//	double volt = Get_Param(_Umkc_,  0);
	//	volt = volt*8;
	//	*/
	//	for(int kk = 0; kk < 5; kk++)
	//	{
	//		aa[kk] = Get_Param(_Umkc_,  0);
	//		Sleep(100);
	//	}
	//	//////
	//	/*
	//	for(int jj = 0; jj < 5; jj++)
	//	{
	//		for(int yy = 0; yy < 5-jj; yy++)
	//		{
	//			if(aa[yy] > tm_a) 
	//			{
	//				tm_a = aa[yy];
	//				max_ind = yy;
	//			}
	//		}
	//		aa[max_ind] = aa[4-jj];
	//		aa[4-jj] = tm_a;
	//		tm_a = -7;
	//		
	//	}
	//
	//	*/
	//	//////////////////
	//	
	//	int mx_ind = 0, min_ind = 0;
	//	double m_v = -7;
	//	int yy;
	//	for(yy = 0; yy<5; yy++)
	//	{
	//		if(aa[yy] > m_v) {m_v = aa[yy]; mx_ind = yy;}
	//	}
	//
	//	
	//	m_v = 7;
	//	for(yy = 0; yy<5; yy++)
	//	{
	//		if(yy == mx_ind) continue;
	//		if(aa[yy] < m_v) {m_v = aa[yy]; min_ind = yy;}
	//	}
	//
	//	aa[mx_ind] = 0;
	//	aa[min_ind] = 0;
	//
	//	//////////////////
	//	
	//
	//	double volt = (aa[0] + aa[1] + aa[2] + aa[3] + aa[4])*8/3;
	//	///double volt = (aa[0] + aa[1] + aa[2] + aa[3] + aa[4])*8/5;
	//	//////
	//	//if(volt > 15) Set_f27v_MKP(TRUE);
	//	//if(volt > 19) Set_f27v_MKP(TRUE);
	//	if(volt > 15)
	//	{
	//		if(aa[1] > (aa[3] + 0.007))Set_f27v_MKP(FALSE);
	//		//if((aa[mx_ind] > (aa[min_ind] + 0.007))&&(mx_ind<min_ind))Set_f27v_MKP(FALSE);
	//		else Set_f27v_MKP(TRUE);
	//	}
	//	else Set_f27v_MKP(FALSE);
	//	
	//	//////
	//	Mis_Ru(0);
	//	Measur_MKP(_p27V_, _OFF_MES_);
	//return volt;
	prmdier(">>>>> Get_Curr_Pit_start");
	return 0; 
}
///////////////////////
double Get_Curr_Pit_old()
{
	//	if(!fl_Init_ADRI_OK) return 0;
	//
	//	if(Stend_Type == TNACBK) return 0;
	//	/////
	//	double aa[5];
	//	double tm_a = -7;
	//	int max_ind = 0;
	//	////
	//	Measur_MKP(_p27V_, _U_);
	////	Sleep(200);
	////	Get_Param(_Umkc_,  0);
	//	Sleep(150);
	//	/*
	//	double volt = Get_Param(_Umkc_,  0);
	//	volt = volt*8;
	//	*/
	//	for(int kk = 0; kk < 5; kk++)
	//	{
	//		aa[kk] = Get_Param(_Umkc_,  0);
	//	//	Sleep(10);
	//	}
	//	//////
	//	
	//	for(int jj = 0; jj < 5; jj++)
	//	{
	//		for(int yy = 0; yy < 5-jj; yy++)
	//		{
	//			if(aa[yy] > tm_a) 
	//			{
	//				tm_a = aa[yy];
	//				max_ind = yy;
	//			}
	//		}
	//		aa[max_ind] = aa[4-jj];
	//		aa[4-jj] = tm_a;
	//		tm_a = -7;
	//		
	//	}
	//
	//	
	//	//////////////////
	//	/*
	//	int mx_ind = 0, min_ind = 0;
	//	double m_v = -7;
	//	for(int yy = 0; yy<5; yy++)
	//	{
	//		if(aa[yy] > m_v) {m_v = aa[yy]; mx_ind = yy;}
	//	}
	//
	//	
	//	m_v = 7;
	//	for(yy = 0; yy<5; yy++)
	//	{
	//		if(yy == mx_ind) continue;
	//		if(aa[yy] < m_v) {m_v = aa[yy]; min_ind = yy;}
	//	}
	//
	//	aa[mx_ind] = 0;
	//	aa[min_ind] = 0;
	//	//////////////////
	//	*/
	//
	//	//double volt = (aa[0] + aa[1] + aa[2] + aa[3] + aa[4])*8/3;
	//	double volt = (aa[1] + aa[2] + aa[3])*8/3;
	//	/*
	//	//////
	//	//if(volt > 15) Set_f27v_MKP(TRUE);
	//	//if(volt > 19) Set_f27v_MKP(TRUE);
	//	if(volt > 15)
	//	{
	//		if(aa[1] > (aa[3] + 0.007))Set_f27v_MKP(FALSE);
	//		else Set_f27v_MKP(TRUE);
	//	}
	//	else Set_f27v_MKP(FALSE);
	//	*/
	//	//////
	//	Mis_Ru(0);
	//	Measur_MKP(_p27V_, _OFF_MES_);
	//return volt;
	prmdier(">>>>> Get_Curr_Pit_old");
	return 0; 
}
///////////////////////
double Get_Curr_Pit()
{
	//	if(!fl_Init_ADRI_OK) return 0;
	//
	//	if(Stend_Type == TNACBK) return 0;
	//	/////
	//	double aa = 0;
	//	////
	//	Measur_MKP(_p27V_, _U_);
	//	Sleep(150);
	//
	//	aa = Get_Param(_Umkc_,  0);
	//	
	//	double volt = aa*8;
	//	
	//	//////
	//	Mis_Ru(0);
	//	Measur_MKP(_p27V_, _OFF_MES_);
	//return volt;
	prmdier(">>>>> Get_Curr_Pit");
	return 0; 
}

///////////////////////
double Get_Curr_I_old()
{
	//	/////
	//	if(!fl_Init_ADRI_OK) return 0;
	//	/////
	//	if(Stend_Type == TNACBK) return 0;
	//	////
	//	double aa[5];
	//	double tm_a = -7;
	//	int max_ind = 0;
	//	Measur_MKP(_p27V_, _I_);
	//	Sleep(150);
	//
	//	for(int kk = 0; kk < 5; kk++)
	//			aa[kk] = Get_Param(_Umkc_,  0);
	//	//////
	//	for(int jj = 0; jj < 5; jj++)
	//	{
	//		for(int yy = 0; yy < 5-jj; yy++)
	//		{
	//			if(aa[yy] > tm_a) 
	//			{
	//				tm_a = aa[yy];
	//				max_ind = yy;
	//			}
	//		}
	//		aa[max_ind] = aa[4-jj];
	//		aa[4-jj] = tm_a;
	//		tm_a = -7;
	//		
	//	}
	//	//////
	//	Mis_Ru(0);
	//	Measur_MKP(_p27V_, _OFF_MES_);
	//return (aa[1] + aa[2] + aa[3])/3;
	prmdier(">>>>> Get_Curr_I_old");
	return 0; 
}


////////////////////////
double Get_Curr_I()
{
	//	/////
	//	if(!fl_Init_ADRI_OK) return 0;
	//	/////
	//	if(Stend_Type == TNACBK) return 0;
	//	////
	//	double aa = 0;
	//	Measur_MKP(_p27V_, _I_);
	//	Sleep(150);
	//
	//	aa = Get_Param(_Umkc_,  0);
	//	//////
	//	Mis_Ru(0);
	//	Measur_MKP(_p27V_, _OFF_MES_);
	//return aa;
	prmdier(">>>>> Get_Curr_I");
	return 0; 
}


////////////////////////
///////////////////////
double Get_Curr_Pit_5_old()
{
	//	if(!fl_Init_ADRI_OK) return 0;
	//
	//	//if(Stend_Type == TNACBK) return 0;
	//	/////
	//	double aa[5];
	//	double tm_a = -7;
	//	int max_ind = 0;
	//	////
	//	Measur_MKP(_p5V_, _U_);
	//	Sleep(150);
	//
	//	for(int kk = 0; kk < 5; kk++)
	//	{
	//		aa[kk] = Get_Param(_Umkc_,  0);
	//	}
	//	//////
	//	
	//	for(int jj = 0; jj < 5; jj++)
	//	{
	//		for(int yy = 0; yy < 5-jj; yy++)
	//		{
	//			if(aa[yy] > tm_a) 
	//			{
	//				tm_a = aa[yy];
	//				max_ind = yy;
	//			}
	//		}
	//		aa[max_ind] = aa[4-jj];
	//		aa[4-jj] = tm_a;
	//		tm_a = -7;
	//		
	//	}
	//
	//	
	//	//////////////////
	//	double volt = (aa[1] + aa[2] + aa[3])*8/3;
	//	//////
	//	Mis_Ru(0);
	//	Measur_MKP(_p5V_, _OFF_MES_);
	//return volt;
	prmdier(">>>>> Get_Curr_Pit_5_old");
	return 0; 
}

///////////////////////
double Get_Curr_I_5_old()
{
	//	/////
	//	if(!fl_Init_ADRI_OK) return 0;
	//	/////
	//	//if(Stend_Type == TNACBK) return 0;
	//	////
	//	double aa[5];
	//	double tm_a = -7;
	//	int max_ind = 0;
	//	Measur_MKP(_p5V_, _I_);
	//	Sleep(150);
	//
	//	for(int kk = 0; kk < 5; kk++)
	//			aa[kk] = Get_Param(_Umkc_,  0);
	//	//////
	//	for(int jj = 0; jj < 5; jj++)
	//	{
	//		for(int yy = 0; yy < 5-jj; yy++)
	//		{
	//			if(aa[yy] > tm_a) 
	//			{
	//				tm_a = aa[yy];
	//				max_ind = yy;
	//			}
	//		}
	//		aa[max_ind] = aa[4-jj];
	//		aa[4-jj] = tm_a;
	//		tm_a = -7;
	//		
	//	}
	//	//////
	//	Mis_Ru(0);
	//	Measur_MKP(_p5V_, _OFF_MES_);
	//return (aa[1] + aa[2] + aa[3])/3;
	prmdier(">>>>> Get_Curr_I_5_old");
	return 0; 
}


////////////////////////
///////////////////////
double Get_Curr_Pit_12_old()
{
	//	if(!fl_Init_ADRI_OK) return 0;
	//
	//	//if(Stend_Type == TNACBK) return 0;
	//	/////
	//	double aa[5];
	//	double tm_a = -7;
	//	int max_ind = 0;
	//	////
	//	Measur_MKP(_p12V_, _U_);
	//	Sleep(150);
	//
	//	for(int kk = 0; kk < 5; kk++)
	//	{
	//		aa[kk] = Get_Param(_Umkc_,  0);
	//	}
	//	//////
	//	
	//	for(int jj = 0; jj < 5; jj++)
	//	{
	//		for(int yy = 0; yy < 5-jj; yy++)
	//		{
	//			if(aa[yy] > tm_a) 
	//			{
	//				tm_a = aa[yy];
	//				max_ind = yy;
	//			}
	//		}
	//		aa[max_ind] = aa[4-jj];
	//		aa[4-jj] = tm_a;
	//		tm_a = -7;
	//		
	//	}
	//
	//	
	//	//////////////////
	//	double volt = (aa[1] + aa[2] + aa[3])*8/3;
	//	//////
	//	Mis_Ru(0);
	//	Measur_MKP(_p12V_, _OFF_MES_);
	//return volt;
	prmdier(">>>>> Get_Curr_Pit_12_old");
	return 0; 
}

///////////////////////
double Get_Curr_I_12_old()
{
	//	/////
	//	if(!fl_Init_ADRI_OK) return 0;
	//	/////
	//	//if(Stend_Type == TNACBK) return 0;
	//	////
	//	double aa[5];
	//	double tm_a = -7;
	//	int max_ind = 0;
	//	Measur_MKP(_p12V_, _I_);
	//	Sleep(150);
	//
	//	for(int kk = 0; kk < 5; kk++)
	//			aa[kk] = Get_Param(_Umkc_,  0);
	//	//////
	//	for(int jj = 0; jj < 5; jj++)
	//	{
	//		for(int yy = 0; yy < 5-jj; yy++)
	//		{
	//			if(aa[yy] > tm_a) 
	//			{
	//				tm_a = aa[yy];
	//				max_ind = yy;
	//			}
	//		}
	//		aa[max_ind] = aa[4-jj];
	//		aa[4-jj] = tm_a;
	//		tm_a = -7;
	//		
	//	}
	//	//////
	//	Mis_Ru(0);
	//	Measur_MKP(_p12V_, _OFF_MES_);
	//return (aa[1] + aa[2] + aa[3])/(3*2);
	prmdier(">>>>> Get_Curr_I_12_old");
	return 0; 
}
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
double Get_Curr_Pit_5()
{
	//	if(!fl_Init_ADRI_OK) return 0;
	//
	//	/////
	//	double aa = 0;
	//	////
	//	Measur_MKP(_p5V_, _U_);
	//	Sleep(150);
	//
	//	aa = Get_Param(_Umkc_,  0);
	//	//////
	//	double volt = aa*8;
	//	//////
	//	Mis_Ru(0);
	//	Measur_MKP(_p5V_, _OFF_MES_);
	//return volt;
	prmdier(">>>>> Get_Curr_Pit_5");
	return 0; 
}

///////////////////////
double Get_Curr_I_5()
{
	//	/////
	//	if(!fl_Init_ADRI_OK) return 0;
	//	/////
	//	double aa = 0;
	//	/////
	//	Measur_MKP(_p5V_, _I_);
	//	Sleep(150);
	//
	//	aa = Get_Param(_Umkc_,  0);
	//	//////
	//	Mis_Ru(0);
	//	Measur_MKP(_p5V_, _OFF_MES_);
	//return aa;
	prmdier(">>>>> Get_Curr_I_5");
	return 0; 
}


////////////////////////
///////////////////////
double Get_Curr_Pit_12()
{
	//	if(!fl_Init_ADRI_OK) return 0;
	//
	//	double aa = 0;
	//	////
	//	Measur_MKP(_p12V_, _U_);
	//	Sleep(150);
	//
	//	aa = Get_Param(_Umkc_,  0);
	//	//////////////////
	//	double volt = aa*8;
	//	//////////////////
	//	Mis_Ru(0);
	//	Measur_MKP(_p12V_, _OFF_MES_);
	//return volt;
	prmdier(">>>>> Get_Curr_Pit_12");
	return 0; 
}

///////////////////////
double Get_Curr_I_12()
{
	//	/////
	//	if(!fl_Init_ADRI_OK) return 0;
	//	/////
	//	double aa = 0;
	//	Measur_MKP(_p12V_, _I_);
	//	Sleep(150);
	//	//////
	//	aa = Get_Param(_Umkc_,  0);
	//	//////
	//	Mis_Ru(0);
	//	Measur_MKP(_p12V_, _OFF_MES_);
	//return aa/2;
	prmdier(">>>>> Get_Curr_I_12");
	return 0; 
}

///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////

////////////////////////
double Get_Curr_P()
{
	//double aa = 0;
	//double vv = 0;
	//switch(Stend_Type)
	//{
	//case KIA101:
	//case KIABVM:
	//case KIABVMm:
	////case KIABCVMS:
	//	{
	//		aa = Get_Curr_I();
	//		vv = Get_Curr_Pit();
	//		//return aa*vv;
	//		//return ((vv - aa*0.1)*aa - 0.9);	//09.10.2007
	//		return (((vv - aa*0.1)*aa - 0.9)*0.98);
	//	}
	//case KIACBK:
	//	{
	//		aa = Get_Curr_I();
	//		vv = Get_Curr_Pit();
	//		//return aa*vv; //070828
	//		return ((vv - aa*0.3)*aa - 0.3);			
	//	} 
	//case TNACBK:
	//	{
	//		aa = Get_Curr_I_5();
	//		vv = Get_Curr_Pit_5();
	//		double pow = aa*vv;
	//		aa = Get_Curr_I_12();
	//		vv = Get_Curr_Pit_12();
	//		pow = pow + aa*vv;
	//		return pow;
	//	}
	//	
	//	case KIABCVMS:
	//	case KIABCVMS01:
	//	case KIACBKR:
	//	{
	//		aa = Get_Curr_I();
	//		vv = Get_Curr_Pit();
	//		return aa*vv;
	//	}
	////////
	//default: return 0;
	//};
	//
	prmdier(">>>>> Get_Curr_P");
	return 0; 

}
///////////////////////
void hold(UINT MapSby)
{
	CString dbg;
	dbg.Format("+++++ hold %x", MapSby);
	prmdier(dbg);

	if (!VISAWRAP.IsValid())
	{
		prmdi("# Ошибка инициализации устройств VISA, выполнение невозможно");
		return;
	}
	VISAWRAP.SetHold(MapSby);
	//	if(!flag_Kreit) return;

	//switch(Stend_Type)
	//{
	//case KIA101:
	//case KIABVM:
	//case KIABVMm:
	//case KIACBK:
	//case TNACBK:
	//case KIABCVMS:
	//case KIABCVMS01:
	//case KIACBKR:
	//	{
	//		port0_PCI_MKO = (USHORT)((port0_PCI_MKO & 0xFFF0) | (MapSby & 0xF));
	//		Out_Pin(0, 0, port0_PCI_MKO);
	//		break;
	//	} 
	////////
	//case KIAV4U:
	//	{
	//		A1_WriteDword (hIRQ, 2, RU,0x00004000);//выбрана выдача сигналов из регистра РПП

	//		A1_WriteDword (hIRQ, 2, RVihM,0xFFF8FFFF);//ВЫХОДНЫЕ МАСКИ, ОТКРЫЛИ  1 2 3 (оптроны)

	//		UINT dan=A1_ReadDword (hIRQ, 2, RPP);
	//		
	//		A1_WriteDword (hIRQ, 2, RPP,((((~MapSby)&0x7)<<16)|(dan&0xFFF8FFFF)));//выдача и снятия сигнала Z по канально(1 2 3)
	//		break;
	//	}
	//default: return;
	//};
	///*
	//if((flag_TNA_CBK)||(flag_KIA_CBK)) return;

	//port0_PCI_MKO = (USHORT)((port0_PCI_MKO & 0xFFF0) | (MapSby & 0xF));
	//Out_Pin(0, port0_PCI_MKO);
	//*/
}
/////
void Mjr_ON()
{
	prmdier(">>>>> Mjr_ON");

	//	if(!flag_Kreit) return;

	//switch(Stend_Type)
	//{
	//case KIA101:
	//case KIABVM:
	//case KIABVMm:
	//case KIACBK:
	//case KIABCVMS:
	//case KIABCVMS01:
	//case KIACBKR:
	//	{
	//		port0_PCI_MKO = (USHORT)(port0_PCI_MKO & 0xFF0F);
	//		Out_Pin(0, 0, port0_PCI_MKO);
	//		break;
	//	} 
	////////
	//default: return;
	//}
	///*
	//if((flag_TNA_CBK)||(flag_KIA_CBK)) return;
	////////
	//port0_PCI_MKO = (USHORT)(port0_PCI_MKO & 0xFF0F);
	//Out_Pin(0, port0_PCI_MKO);
	//*/
}
/////
void Mjr_OFF()
{
	//if(!flag_Kreit) return;
	//switch(Stend_Type)
	//{
	//case KIA101:
	//case KIABVM:
	//case KIABVMm:
	//case KIACBK:
	//case KIABCVMS:
	//case KIABCVMS01:
	//case KIACBKR:
	//	{
	//		port0_PCI_MKO = (USHORT)(port0_PCI_MKO | 0xF0);
	//		Out_Pin(0, 0, port0_PCI_MKO);
	//		break;
	//	} 
	////////
	//default: return;
	//}

	/*
	if((flag_TNA_CBK)||(flag_KIA_CBK)) return;
	///////
	port0_PCI_MKO = (USHORT)(port0_PCI_MKO | 0xF0);
	Out_Pin(0, port0_PCI_MKO);
	*/
	prmdier(">>>>> Mjr_OFF");

}
///////////////////////
void pkoGet(int n_reg, UINT* data)
{
	aau.dat_reg = 0;
	BOOL fl_All = FALSE;
	///
	if(n_reg == -1)
	{	
		n_reg = RD;
		fl_All = TRUE;
	}
	///

	switch(n_reg)
	{
	case RD:    {CHECK_PKO(Pko(RREG, OU, RD,     4, aau.buf), 4); data[RD]     = aau.dat_reg; if(!fl_All) break;}
	case RA:    {CHECK_PKO(Pko(RREG, OU, RA,     4, aau.buf), 4); data[RA]     = aau.dat_reg; if(!fl_All) break;}
	case RRate: {CHECK_PKO(Pko(RREG, OU, RRate,  4, aau.buf), 4); data[RRate]  = aau.dat_reg; if(!fl_All) break;}
	case REvnt: {CHECK_PKO(Pko(RREG, OU, REvnt,  4, aau.buf), 4); data[REvnt]  = aau.dat_reg; if(!fl_All) break;}
	case RReset:{CHECK_PKO(Pko(RREG, OU, RReset, 4, aau.buf), 4); data[RReset] = aau.dat_reg; if(!fl_All) break;}
	case RBEV:  {CHECK_PKO(Pko(RREG, OU, RBEV,   4, aau.buf), 4); data[RReset] = aau.dat_reg; if(!fl_All) break;}
	case RRec:  {CHECK_PKO(Pko(RREG, OU, RRec,   4, aau.buf), 4); data[RRec]   = aau.dat_reg; if(!fl_All) break;}
	case RAcR:  {CHECK_PKO(Pko(RREG, OU, RAcR,   4, aau.buf), 4); data[RAcR]   = aau.dat_reg; if(!fl_All) break;}
	case RAcW:  {CHECK_PKO(Pko(RREG, OU, RAcW,   4, aau.buf), 4); data[RAcW]   = aau.dat_reg; if(!fl_All) break;}
	case RAcCh: {CHECK_PKO(Pko(RREG, OU, RAcCh,  4, aau.buf), 4); data[RAcCh]  = aau.dat_reg; if(!fl_All) break;}
	case RTmrD: {CHECK_PKO(Pko(RREG, OU, RTmrD,  4, aau.buf), 4); data[RTmrD]  = aau.dat_reg; if(!fl_All) break;}
	case RRecD: {CHECK_PKO(Pko(RREG, OU, RRecD,  4, aau.buf), 4); data[RRecD]  = aau.dat_reg; if(!fl_All) break;}
	case RRec2: {CHECK_PKO(Pko(RREG, OU, RRec2,  4, aau.buf), 4); data[RRec2]  = aau.dat_reg; if(!fl_All) break;}
	case RAcR2: {CHECK_PKO(Pko(RREG, OU, RAcR2,  4, aau.buf), 4); data[RAcR2]  = aau.dat_reg; if(!fl_All) break;}
	case RAcW2: {CHECK_PKO(Pko(RREG, OU, RAcW2,  4, aau.buf), 4); data[RAcW2]  = aau.dat_reg; if(!fl_All) break;}
	case RAcRD: {CHECK_PKO(Pko(RREG, OU, RAcRD,  4, aau.buf), 4); data[RAcRD]  = aau.dat_reg; if(!fl_All) break;}
	case RAcWD: {CHECK_PKO(Pko(RREG, OU, RAcWD,  4, aau.buf), 4); data[RAcWD]  = aau.dat_reg; if(!fl_All) break;}
	case RAcTD: {CHECK_PKO(Pko(RREG, OU, RAcTD,  4, aau.buf), 4); data[RAcTD]  = aau.dat_reg; if(!fl_All) break;}
	};
	if(!fl_All)	data[0] = aau.dat_reg;
}
///////////////////////
void pkoPut(int n_reg, UINT data)
{
	aau.dat_reg = data;
	/*
	BOOL fl_All = FALSE;
	///
	if(n_reg == -1)
	{	
	n_reg = RD;
	fl_All = TRUE;
	}
	*/
	///

	switch(n_reg)
	{
	case RD:    {Pko(WREG, OU, RD,     4, aau.buf); /* if(!fl_All)*/ break;}
	case RA:    {Pko(WREG, OU, RA,     4, aau.buf); /* if(!fl_All)*/ break;}
	case RRate: {Pko(WREG, OU, RRate,  4, aau.buf); /* if(!fl_All)*/ break;}
	case REvnt: {Pko(WREG, OU, REvnt,  4, aau.buf); /* if(!fl_All)*/ break;}
	case RReset:{Pko(WREG, OU, RReset, 4, aau.buf); /* if(!fl_All)*/ break;}
	case RBEV:  {Pko(WREG, OU, RBEV,   4, aau.buf); /* if(!fl_All)*/ break;}
	case RRec:  {Pko(WREG, OU, RRec,   4, aau.buf); /* if(!fl_All)*/ break;}
	case RAcR:  {Pko(WREG, OU, RAcR,   4, aau.buf); /* if(!fl_All)*/ break;}
	case RAcW:  {Pko(WREG, OU, RAcW,   4, aau.buf); /* if(!fl_All)*/ break;}
	case RAcCh: {Pko(WREG, OU, RAcCh,  4, aau.buf); /* if(!fl_All)*/ break;}
	case RTmrD: {Pko(WREG, OU, RTmrD,  4, aau.buf); /* if(!fl_All)*/ break;}
	case RRecD: {Pko(WREG, OU, RRecD,  4, aau.buf); /* if(!fl_All)*/ break;}
	case RRec2: {Pko(WREG, OU, RRec2,  4, aau.buf); /* if(!fl_All)*/ break;}
	case RAcR2: {Pko(WREG, OU, RAcR2,  4, aau.buf); /* if(!fl_All)*/ break;}
	case RAcW2: {Pko(WREG, OU, RAcW2,  4, aau.buf); /* if(!fl_All)*/ break;}
	case RAcRD: {Pko(WREG, OU, RAcRD,  4, aau.buf); /* if(!fl_All)*/ break;}
	case RAcWD: {Pko(WREG, OU, RAcWD,  4, aau.buf); /* if(!fl_All)*/ break;}
	case RAcTD: {Pko(WREG, OU, RAcTD,  4, aau.buf); /* if(!fl_All)*/ break;}
	};

}
///////////////////////
void Print_4_PKO(CString sss)
{
	sss = "# " + sss;
	prmdi(sss);
}
///////////////////////
void myBeep(UINT Err)
{
	/*if(Err)
	{
	Beep(200,300);
	}
	else 
	{
	Beep(3000,200); 
	Sleep(10);
	Beep(2000,200);
	Sleep(18);
	Beep(3000,200);
	}*/
}
///////////////////////
void tPrint(CString sss)
{
	CString work_st = sss, num_st = "";
	//work_st.MakeLower();
	work_st.Replace("pct", "");
	work_st.Replace("PCT", "");
	/////
	CTime	 t=CTime::GetCurrentTime();

	num_st.Format("%02d",t.GetDay());
	work_st.Replace("dd", num_st);

	num_st.Format("%02d",t.GetMonth());
	work_st.Replace("mm", num_st);

	num_st.Format("%04d", t.GetYear());
	work_st.Replace("yyyy", num_st);

	num_st.Format("%02d", t.GetHour());
	work_st.Replace("hh", num_st);

	num_st.Format("%02d", t.GetMinute());
	work_st.Replace("mn", num_st);

	num_st.Format("%02d", t.GetSecond());
	work_st.Replace("ss", num_st);
	/////
	//prmdi(work_st);
	prsoob(work_st);
}
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////
static const unsigned crc_table[256] = {
	0x00000000L, 0x77073096L, 0xee0e612cL, 0x990951baL, 0x076dc419L,
	0x706af48fL, 0xe963a535L, 0x9e6495a3L, 0x0edb8832L, 0x79dcb8a4L,
	0xe0d5e91eL, 0x97d2d988L, 0x09b64c2bL, 0x7eb17cbdL, 0xe7b82d07L,
	0x90bf1d91L, 0x1db71064L, 0x6ab020f2L, 0xf3b97148L, 0x84be41deL,
	0x1adad47dL, 0x6ddde4ebL, 0xf4d4b551L, 0x83d385c7L, 0x136c9856L,
	0x646ba8c0L, 0xfd62f97aL, 0x8a65c9ecL, 0x14015c4fL, 0x63066cd9L,
	0xfa0f3d63L, 0x8d080df5L, 0x3b6e20c8L, 0x4c69105eL, 0xd56041e4L,
	0xa2677172L, 0x3c03e4d1L, 0x4b04d447L, 0xd20d85fdL, 0xa50ab56bL,
	0x35b5a8faL, 0x42b2986cL, 0xdbbbc9d6L, 0xacbcf940L, 0x32d86ce3L,
	0x45df5c75L, 0xdcd60dcfL, 0xabd13d59L, 0x26d930acL, 0x51de003aL,
	0xc8d75180L, 0xbfd06116L, 0x21b4f4b5L, 0x56b3c423L, 0xcfba9599L,
	0xb8bda50fL, 0x2802b89eL, 0x5f058808L, 0xc60cd9b2L, 0xb10be924L,
	0x2f6f7c87L, 0x58684c11L, 0xc1611dabL, 0xb6662d3dL, 0x76dc4190L,
	0x01db7106L, 0x98d220bcL, 0xefd5102aL, 0x71b18589L, 0x06b6b51fL,
	0x9fbfe4a5L, 0xe8b8d433L, 0x7807c9a2L, 0x0f00f934L, 0x9609a88eL,
	0xe10e9818L, 0x7f6a0dbbL, 0x086d3d2dL, 0x91646c97L, 0xe6635c01L,
	0x6b6b51f4L, 0x1c6c6162L, 0x856530d8L, 0xf262004eL, 0x6c0695edL,
	0x1b01a57bL, 0x8208f4c1L, 0xf50fc457L, 0x65b0d9c6L, 0x12b7e950L,
	0x8bbeb8eaL, 0xfcb9887cL, 0x62dd1ddfL, 0x15da2d49L, 0x8cd37cf3L,
	0xfbd44c65L, 0x4db26158L, 0x3ab551ceL, 0xa3bc0074L, 0xd4bb30e2L,
	0x4adfa541L, 0x3dd895d7L, 0xa4d1c46dL, 0xd3d6f4fbL, 0x4369e96aL,
	0x346ed9fcL, 0xad678846L, 0xda60b8d0L, 0x44042d73L, 0x33031de5L,
	0xaa0a4c5fL, 0xdd0d7cc9L, 0x5005713cL, 0x270241aaL, 0xbe0b1010L,
	0xc90c2086L, 0x5768b525L, 0x206f85b3L, 0xb966d409L, 0xce61e49fL,
	0x5edef90eL, 0x29d9c998L, 0xb0d09822L, 0xc7d7a8b4L, 0x59b33d17L,
	0x2eb40d81L, 0xb7bd5c3bL, 0xc0ba6cadL, 0xedb88320L, 0x9abfb3b6L,
	0x03b6e20cL, 0x74b1d29aL, 0xead54739L, 0x9dd277afL, 0x04db2615L,
	0x73dc1683L, 0xe3630b12L, 0x94643b84L, 0x0d6d6a3eL, 0x7a6a5aa8L,
	0xe40ecf0bL, 0x9309ff9dL, 0x0a00ae27L, 0x7d079eb1L, 0xf00f9344L,
	0x8708a3d2L, 0x1e01f268L, 0x6906c2feL, 0xf762575dL, 0x806567cbL,
	0x196c3671L, 0x6e6b06e7L, 0xfed41b76L, 0x89d32be0L, 0x10da7a5aL,
	0x67dd4accL, 0xf9b9df6fL, 0x8ebeeff9L, 0x17b7be43L, 0x60b08ed5L,
	0xd6d6a3e8L, 0xa1d1937eL, 0x38d8c2c4L, 0x4fdff252L, 0xd1bb67f1L,
	0xa6bc5767L, 0x3fb506ddL, 0x48b2364bL, 0xd80d2bdaL, 0xaf0a1b4cL,
	0x36034af6L, 0x41047a60L, 0xdf60efc3L, 0xa867df55L, 0x316e8eefL,
	0x4669be79L, 0xcb61b38cL, 0xbc66831aL, 0x256fd2a0L, 0x5268e236L,
	0xcc0c7795L, 0xbb0b4703L, 0x220216b9L, 0x5505262fL, 0xc5ba3bbeL,
	0xb2bd0b28L, 0x2bb45a92L, 0x5cb36a04L, 0xc2d7ffa7L, 0xb5d0cf31L,
	0x2cd99e8bL, 0x5bdeae1dL, 0x9b64c2b0L, 0xec63f226L, 0x756aa39cL,
	0x026d930aL, 0x9c0906a9L, 0xeb0e363fL, 0x72076785L, 0x05005713L,
	0x95bf4a82L, 0xe2b87a14L, 0x7bb12baeL, 0x0cb61b38L, 0x92d28e9bL,
	0xe5d5be0dL, 0x7cdcefb7L, 0x0bdbdf21L, 0x86d3d2d4L, 0xf1d4e242L,
	0x68ddb3f8L, 0x1fda836eL, 0x81be16cdL, 0xf6b9265bL, 0x6fb077e1L,
	0x18b74777L, 0x88085ae6L, 0xff0f6a70L, 0x66063bcaL, 0x11010b5cL,
	0x8f659effL, 0xf862ae69L, 0x616bffd3L, 0x166ccf45L, 0xa00ae278L,
	0xd70dd2eeL, 0x4e048354L, 0x3903b3c2L, 0xa7672661L, 0xd06016f7L,
	0x4969474dL, 0x3e6e77dbL, 0xaed16a4aL, 0xd9d65adcL, 0x40df0b66L,
	0x37d83bf0L, 0xa9bcae53L, 0xdebb9ec5L, 0x47b2cf7fL, 0x30b5ffe9L,
	0xbdbdf21cL, 0xcabac28aL, 0x53b39330L, 0x24b4a3a6L, 0xbad03605L,
	0xcdd70693L, 0x54de5729L, 0x23d967bfL, 0xb3667a2eL, 0xc4614ab8L,
	0x5d681b02L, 0x2a6f2b94L, 0xb40bbe37L, 0xc30c8ea1L, 0x5a05df1bL,
	0x2d02ef8dL
};

#define _CRC_	crc = table[(crc^data) & 0xff] ^ (crc >> 8);

#define _CRC1_	\
	data=*(char *)buf;  \
	_CRC_       \
	buf+=1;

#define _CRC4_	                 \
	data=*(unsigned *)buf; _CRC_  \
	data>>=8;              _CRC_  \
	data>>=8;              _CRC_  \
	data>>=8;              _CRC_  \
	buf+=4;                       \

/*@
подсчёт контрольной суммы массива
Примечание. Спецификация алгоритма:
Name  : "CRC 32"   (имя алгоритма)
Width : 32         (ширина полинома в битах)
Poly  : 0x04C11DB7 (полином; обращённый полином = 0xEDB88320)
Init  : 0xFFFFFFFF (исходное содержимое регистра)
RefIn : True       (байт обрабатывается начиная с правого бита)
RefOut: True       (регистр обращается перед передачей на стадию XorOut)
XorOut: FFFFFFFF   (значение, комбинируемое с конечным содержимым регистра)
Check : 0xCBF43926 (контрольная сумма для строки "123456789")
*/

//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
unsigned _csumLong (unsigned *  start, /* адрес начала массива */
					const unsigned *  end,   /* адрес конца  массива */
					unsigned    sum    /* исходная контрольная сумма */
					)
{
	unsigned sum1,sum2,word,cary1,cary2;

	while(start<end) 
	{
		sum   = (sum<<1) | ((sum>>31)&1);           /* 1) */
		word = *start;
		sum1  = sum+word;                           /* 2) */
		cary1 = (unsigned)(sum1<sum ? 1 : 0);
		sum2  = sum1+cary1;                         /* 3) */
		cary2 = (unsigned)(sum2<sum1 ? 1 : 0);
		sum   = sum2+cary2;                         /* 4) */
		start++;
	}

	return sum;
}

//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
unsigned _crc32(
				unsigned crc,      /*исходное значение контрольной суммы*/
				const char * buf,  /*адрес массива*/
				unsigned size      /*размер массива в байтах*/
				)
{

	unsigned data;
	const unsigned * table = &crc_table[0];

	if(buf == 0) return 0;

	crc = crc ^ 0xffffffff;  /*Init*/

	while(size>0) 
	{ /*выравниваем указатель на границу слова*/
		if( (((int)buf)&3) == 0 ) break;
		_CRC1_;
		size -= 1;
	}/*здесь buf кратен 4*/

	while(size >= 8) 
	{ /*по 2 слова за цикл*/
		_CRC4_;
		_CRC4_;
		size -= 8;
	}/*здесь size=0...7 и buf кратен 4*/

	while(size>0)
	{  /*хвост по байтам*/
		_CRC1_;
		size -= 1;
	}

	return crc ^ 0xffffffff; /*XorOut*/
}
///////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
int CSum_OPO(UINT adrs, UINT adre, UINT* sum, UINT start_sum, UINT crc32)
{
	PVOID buf;
	CString out1;

	if(adre==adrs) return (1);//вырожденая область для подсчета контрольной суммы
	if(adre<adrs) return(2);//некорректные адреса

	buf = VirtualAlloc( NULL,		                // region to reserve or commit
		adre-adrs,          // size of region
		MEM_COMMIT|MEM_RESERVE,  // type of allocation
		PAGE_READWRITE );        // type of access protection

	//////////////
	union {
		UINT w;
		UCHAR c[4];
	}am[1025];

	adrs=adrs&0xFFFFFFFC;
	adre=adre&0xFFFFFFFC;
	DWORD len=adre-adrs;
	UINT kol,adrf,i = 0;
	UINT adr = adrs;
	//////////////
	for (;len>0;)
	{
		if(len>1024)
		{
			kol=1024; len=len-1024;
		}
		else
		{
			kol=len; len=0;
		}

		adrf=PtoF(adrs);
		i = Pko(RMEMF,
			OU,
			adrf,
			kol,
			&am[0].c[0]	
		);
		if(i)
		{
			prmdier("#Ошибка обмена при DUMP");
			return 1;
		}
		/////
		memcpy((PUINT*)((PUCHAR)buf+(adrs - adr)), &am[0].w, kol);
		/////
		adrs=adrs+kol;
	}

	//подсчет суммы
	if(crc32)
	{
		*sum=_crc32(start_sum, (char *)buf, adre-adr);	
	}
	else
	{
		*sum=_csumLong((UINT *)buf,(UINT *)((char *)buf+(adre-adr)), start_sum);
	}

	VirtualFree( buf,adre-adr, MEM_DECOMMIT ); 
	VirtualFree( buf, 0, MEM_RELEASE);
	return 0;
}



////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////
//запись части ОЗУ целевой машины  в бинарный файл, s3-файл, s2-параметры:
// \<adr1>,<adr2> adr1,adr2- шестнадцатеричный,
// 
int CheckSum(UINT adr,UINT adr2)
{
	CString out1 = "";
	DWORD len=0;
	UINT kol,adrf;
	CString str1,otl;
	int in,i;
	union {
		UINT w;
		UCHAR c[4];
	}am[1025];



	adr=adr&0xFFFFFFFC;adr2=adr2&0xFFFFFFFC;
	if(adr2<adr) return 1;
	len=adr2-adr;


	for (;len>0;)
	{
		if(len>1024)
		{
			kol=1024; len=len-1024;
		}
		else
		{
			kol=len; len=0;
		}

		adrf=PtoF(adr);
		i = Pko(RMEMF,
			OU,
			adrf,
			kol,
			&am[0].c[0]	
		);
		if(i)
		{
			prmdier("#Ошибка обмена при DUMP");
			return 1;
		}
		////////////// Подсчет КС
		//////////////
		//file.Write(&am[0].c[0],kol);
		adr=adr+kol;
	}



	return 0;//OK
}
/////////////////////////////////////////////////////////////////
///////////////////////
//class MksLin
//{
//public:
//	UINT type;
//	UINT ch_A;
//	UINT ch_B;
//	UINT ch_C;
//	UINT ch_D;
//	UINT ch_A1;
//	UINT ch_B1;
//	UINT ch_C1;
//	UINT ch_D1;
//	//////////
//	MksLin()
//	{
//		type = 0xFFFFFFFF;
//		ch_A = 0xFFFFFFFF;
//		ch_B = 0xFFFFFFFF; 
//		ch_C = 0xFFFFFFFF;
//		ch_D = 0xFFFFFFFF;
//		ch_A1 = 0xFFFFFFFF;
//		ch_B1 = 0xFFFFFFFF;
//		ch_C1 = 0xFFFFFFFF;
//		ch_D1 = 0xFFFFFFFF;
//	}
//
//};
//static MksLin Mass_Lin_Mks[256];
void mkslinInit(UINT n_sig, UINT tip_sig, UINT n_lin_A, UINT n_lin_B, UINT n_lin_C, UINT n_lin_D,
				UINT n_lin_A1 = 0xFFFFFFFF , UINT n_lin_B1 = 0xFFFFFFFF, UINT n_lin_C1 = 0xFFFFFFFF, UINT n_lin_D1 = 0xFFFFFFFF) {} ;
//
//void mkslinInit(UINT n_sig, UINT tip_sig, UINT n_lin_A, UINT n_lin_B, UINT n_lin_C, UINT n_lin_D,
//									  UINT n_lin_A1 , UINT n_lin_B1, UINT n_lin_C1, UINT n_lin_D1)
//{
//
//	//////////////////////
//	Mass_Lin_Mks[n_sig].type = tip_sig;
//	Mass_Lin_Mks[n_sig].ch_A = n_lin_A;
//	Mass_Lin_Mks[n_sig].ch_B = n_lin_B;
//	Mass_Lin_Mks[n_sig].ch_C = n_lin_C;
//	Mass_Lin_Mks[n_sig].ch_D = n_lin_D;
//	Mass_Lin_Mks[n_sig].ch_A1 = n_lin_A1;
//	Mass_Lin_Mks[n_sig].ch_B1 = n_lin_B1;
//	Mass_Lin_Mks[n_sig].ch_C1 = n_lin_C1;
//	Mass_Lin_Mks[n_sig].ch_D1 = n_lin_D1;
//	////////////////////
//	
//}
///////////////////////////////////////////

/////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
int OpenPP_PP(void)
{
	///////////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////////
	//	if(Stend_Type==KIAV4U)
	//	{
	//		UINT cards=0;
	//		cards = A1_CountCards (0x10B5, 0x9050);
	//	
	//		if((cards!=0)&&(hPP==NULL))
	//		{
	//			for(int nom=0;nom<cards;nom++)
	//			{
	//				if(!A1_Open(&(hPP),0x10B5,0x9050,nom)) continue;
	//				if(A1_ReadPCIReg(hPP, 0x2C)==0x0001DDD1) break;//SSID SVID
	//				A1_Close(hPP);
	//				hPP=NULL;
	//			}
	//
	//			if(hPP==NULL)
	//			{
	//				AfxMessageBox("Плата ЛА-48 не найдена",
	//					MB_OK|MB_ICONSTOP);
	//				return 0;
	//			}
	//		}
	//		else
	//		{
	//			AfxMessageBox("Плата ЛА-48 не найдена",
	//				MB_OK|MB_ICONSTOP);
	//			return 0;
	//		}
	//
	//		return 1;
	//	}
	//	
	///////////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////////
	//    //Загружаем драйвер устройства (LA48DPCI)
	//    PCIFactory = (IFactory*)PCIClient.LoadRegistered(CompanyNameEASYDRV,
	//                                                    ProductNameEASYDRV_PORT,
	//                                                    VersionNameEASYDRV,
	//                                                    _T("LA48DPCI"));
	//    if(PCIFactory == 0)//Если устройство не загрузилось
	//    {
	////		prmdi("Can not load LA48DPCI");
	//		::MessageBox(NULL,"Can not load LA48DPCI(ЛА-48)","ОШИБКА",
	//	                 MB_OK|MB_ICONERROR);
	//
	//        return 0;
	//    }
	//
	//    //Создаем интерфейс для работы с драйвером
	//    m_pPCI = (IEasyDriver*)PCIFactory->Create(_T("IEasyDriver"), 0);
	//
	//   if(m_pPCI == 0)//Если интерфейс не создался
	//   {
	////		PCIClient.Free(); 
	////		prmdi("Can not create IEasyDriver 1");
	//		::MessageBox(NULL,"Can not create IEasyDriver (ЛА-48)","ОШИБКА",
	//	                 MB_OK|MB_ICONERROR);
	//
	//       return 0;
	//   }
	//
	//    //Создание структур для передачи параметров в драйвер
	//    pAdrEDS = new(EasyDeviceSetup);//Применяется для настройки (Setup) устройства
	//    pAdrPIO = new(PortIO);         //Применяется для ввода/вывода 
	//
	//    if(!pAdrEDS || !pAdrPIO)//Если структуры не создались
	//    {
	////		prmdi("Not enough memory for working!!!");
	//		::MessageBox(NULL,"Not enough memory for working!!!(ЛА-48)","ОШИБКА",
	//	                 MB_OK|MB_ICONERROR);
	//
	//        if(pAdrEDS)
	//		{ 
	//			delete pAdrEDS;
	//			pAdrEDS=NULL;
	//		}
	//
	//        if(pAdrPIO)
	//		{
	//			delete pAdrPIO;
	//			pAdrPIO=NULL;
	//		}
	//
	//        return 0;
	//    }
	//   
	//
	//    //Setup для платы LA48DPCI 
	//    pAdrEDS->m_szDeviceName  = "LA48DPCI";//Setup for "LA48DPCI"
	//    pAdrEDS->m_nDeviceNumber = 1;         //Инициализируется конкретная плата, заданная //m_nDeviceNumber
	//    if(m_pPCI->IO(pAdrEDS) != 1) //Если setup не прошел
	//    {
	////        PCIClient.Free();
	////		prmdi("Can not setup LA48DPCI 1");
	//		::MessageBox(NULL,"Can not setup LA48DPCI(ЛА-48) ","ОШИБКА",
	//	                 MB_OK|MB_ICONERROR);
	//
	//        if(pAdrEDS)
	//		{ 
	//			delete pAdrEDS;
	//			pAdrEDS=NULL;
	//		}
	//
	//        if(pAdrPIO)
	//		{
	//			delete pAdrPIO;
	//			pAdrPIO=NULL;
	//		}
	//
	//        return 0;
	//    }
	//
	prmdier(">>>>> OpenPP_PP");

	return 1;
}

//////////////////////////////////
int ClosePP_PP(void)
{

	//if(Stend_Type==KIAV4U)
	//{
	//	A1_Close(hPP);
	//	return 1;
	//}


	//   if(m_pPCI)	 m_pPCI->Release();

	//PCIClient.Free(); 

	//   if(pAdrEDS)	delete pAdrEDS;
	//if(pAdrPIO) delete pAdrPIO;
	prmdier(">>>>> ClosePP_PP");

	return 1;

}

//////////////////////////////////
void WritePP_PP(USHORT nom,USHORT kanal,USHORT port,USHORT dan)
{					//nom  - номер устройства ПП(1,2) 
	//kanal- номер канала в устройстве(1,2) 
	//port - номер порта
	//				
	//		   канал 1 
	//                 A-0 B-1 C-2 D-3
	//		   канал 2 
	//                 A-4 B-5 C-6 D-7
	//
	//dan  - данные
	//
	//
	///////////////////////////////////////////////////////////////////
	//	if((Stend_Type==KIAV4U)&&(hPP!=NULL)&&(nom==1))
	//	{
	//
	//		if(kanal==1) A1_WriteByte (hPP, 2, port, dan);//BAR2
	//		if(kanal==2) A1_WriteByte (hPP, 4, port, dan);//BAR4
	//
	//		return;
	//	}
	///////////////////////////////////////////////////////////////////
	//
	//	USHORT nomreg;
	//	nomreg=((kanal-1)*4)+port;
	//
	//	if(pAdrPIO==NULL) return;
	//
	//	if(nom==1)
	//	{
	//		pAdrPIO->m_wIOOperation = KIOP_OP_OUT;//Вывод данных в порта 
	//		pAdrPIO->m_uValue = dan;   
	//		pAdrPIO->m_uPort  = nomreg;              
	//		m_pPCI->IO(pAdrPIO);
	//
	//		return;
	//	}
	prmdier(">>>>> WritePP_PP");

}

////////////////////////////////
USHORT ReadPP_PP(USHORT nom,USHORT kanal,USHORT port)
{					//nom  - номер устройства ПП(1,2) 
	//kanal- номер канала в устройстве(1,2) 
	//port - номер порта
	//				
	//		   канал 1 
	//                 A-0 B-1 C-2 D-3
	//		   канал 2 
	//                 A-4 B-5 C-6 D-7
	//
	//	USHORT dan;					
	//	USHORT nomreg;
	//
	///////////////////////////////////////////////////////////////////
	//	if((Stend_Type==KIAV4U)&&(hPP!=NULL)&&(nom==1))
	//	{
	//		if(kanal==1) dan=A1_ReadByte (hPP, 2, port);//BAR2
	//		if(kanal==2) dan=A1_ReadByte (hPP, 4, port);//BAR4
	//
	//		return dan;
	//	}
	///////////////////////////////////////////////////////////////////
	//
	//	nomreg=((kanal-1)*4)+port;
	//
	//	if(pAdrPIO==NULL) return 0xFFFF;
	//
	//	if(nom==1)
	//	{
	//        pAdrPIO->m_wIOOperation = KIOP_OP_IN;//Ввод данных из порта 
	//        pAdrPIO->m_uPort  = nomreg;  
	//        m_pPCI->IO(pAdrPIO);
	//        dan = pAdrPIO->m_uValue;               //Данные полученны можно их использовать
	//		return dan;
	//	}
	prmdier(">>>>> ReadPP_PP");

	return 0xFFFF;
}


//////////////////////////////////////////////////////////////////////
int ReadComS(int col,UCHAR* buf)
{
	//const char* lpm;
	//LPVOID lp;
	//DWORD kol=0;
	//BOOL fSuccess;

	//fSuccess=ReadFile(hComS, buf, col, &kol, NULL);
	//if(!fSuccess)
	//{
	//	FormatMessage(
	//	FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
	//	NULL,
	//	GetLastError(),
	//	MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
	//	(LPTSTR)&lp, 0, NULL);
	//	lpm=(const char*)lp;
	//	::MessageBox(NULL, lpm,"Чтение" , 
	//		MB_OK|MB_ICONINFORMATION);
	//	LocalFree(lp);
	//	return(-1);
	//}
	//return((int)kol);
	prmdier(">>>>> ReadComS");
	return 0; 
}

//////////////////////////////////////////////////////////
int WriteComS(int col,UCHAR* buf)
{
	//const char* lpm;
	//LPVOID lp;
	//BOOL fSuccess;
	//DWORD kol=0;

	//fSuccess=WriteFile(hComS, buf, col, &kol, NULL);
	//if(!fSuccess)
	//{
	//	FormatMessage(
	//	FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
	//	NULL,
	//	GetLastError(),
	//	MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
	//	(LPTSTR)&lp, 0, NULL);
	//	lpm=(const char*)lp;
	//	::MessageBox(NULL, lpm,"Запись" , 
	//		MB_OK|MB_ICONINFORMATION);
	//	LocalFree(lp);
	//	return(-1);
	//}
	//return((int)kol);
	prmdier(">>>>> WriteComS");
	return 0; 
}

/////////////////////////////////////////////////////////////////////////
int InitComS()
{
	//CString hh;
	//const char* lpm;
	//LPVOID lp;

	//if(hComS==NULL)
	//{
	//	hComS=CreateFile(a, GENERIC_READ|GENERIC_WRITE, 0,
	//		NULL, OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL , NULL);

	//	if (hComS==INVALID_HANDLE_VALUE)
	//	{
	//		FormatMessage(
	//		FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
	//		NULL,
	//		GetLastError(),
	//		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
	//		(LPTSTR)&lp, 0, NULL);
	//		lpm=(const char*)lp;
	//		::MessageBox(NULL, lpm,NULL , 
	//			MB_OK|MB_ICONINFORMATION);
	//		LocalFree(lp);
	//		hComS=NULL;
	//		return(1);
	//	}

	//	OnNastrS();
	//	OnTaS();
	//}
	prmdier(">>>>> InitComS");
	return(0);
}
////////////////////////////////////////////////////////////////////////
void OnNastrS(void) 
{
	prmdier(">>>>> OnNastrS");
	//const char* lpm;
	//LPVOID lp;
	//BOOL fSuccess;
	//DCB dcb;

	//fSuccess=GetCommState(hComS,&dcb);
	//if(!fSuccess)
	//{
	//	FormatMessage(
	//	FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
	//	NULL,
	//	GetLastError(),
	//	MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
	//	(LPTSTR)&lp, 0, NULL);
	//	lpm=(const char*)lp;
	//	::MessageBox(NULL, lpm,"Настройка RS(Get...)" , 
	//		MB_OK|MB_ICONINFORMATION);
	//	LocalFree(lp);
	//}

	//dcb.BaudRate=CBR_57600;
	//	dcb.ByteSize=8;
	//dcb.Parity=NOPARITY;	//ODDPARITY
	//dcb.StopBits=ONESTOPBIT;
	//dcb.fBinary=1;
	//dcb.fDtrControl=DTR_CONTROL_DISABLE;
	//dcb.fRtsControl=RTS_CONTROL_DISABLE;

	//fSuccess=SetCommState(hComS,&dcb);
	//if(!fSuccess)
	//{
	//	FormatMessage(
	//	FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
	//	NULL,
	//	GetLastError(),
	//	MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
	//	(LPTSTR)&lp, 0, NULL);
	//	lpm=(const char*)lp;
	//	::MessageBox(NULL, lpm,"Настройка RS(Set...)" , 
	//		MB_OK|MB_ICONINFORMATION);
	//	LocalFree(lp);
	//}
}

///////////////////////////////////////////
void OnTaS(void) 
{
	prmdier(">>>>> OnTaS");
	//const char* lpm;
	//LPVOID lp;
	//BOOL fSuccess;
	//COMMTIMEOUTS tout;

	//fSuccess=GetCommTimeouts(hComS,&tout);
	//if(!fSuccess)
	//{
	//	FormatMessage(
	//	FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
	//	NULL,
	//	GetLastError(),
	//	MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
	//	(LPTSTR)&lp, 0, NULL);
	//	lpm=(const char*)lp;
	//	::MessageBox(NULL, lpm,"Настройка (Get...)" , 
	//		MB_OK|MB_ICONINFORMATION);
	//	LocalFree(lp); 
	//	return;
	//}
	//
	//tout.ReadIntervalTimeout=10;
	//tout.ReadTotalTimeoutMultiplier=10;
	//tout.ReadTotalTimeoutConstant=50;
	//tout.WriteTotalTimeoutMultiplier=0;
	//tout.WriteTotalTimeoutConstant=0;
	//fSuccess=SetCommTimeouts(hComS,&tout);
	//
	//if(!fSuccess)
	//{
	//	FormatMessage(
	//	FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
	//	NULL,
	//	GetLastError(),
	//	MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
	//	(LPTSTR)&lp, 0, NULL);
	//	lpm=(const char*)lp;
	//	::MessageBox(NULL, lpm,"Настройка (Set...)" , 
	//	MB_OK|MB_ICONINFORMATION);
	//	LocalFree(lp);
	//	return;
	//}
}

///////////////////////////////////////////////
////////////////////////////////
UINT TM_Get()
{
	//	UINT dan;
	//	switch(Stend_Type)
	//	{
	//		case KIAV4U:
	//		{
	//			dan=0x7&ReadPP_PP(1,2,PORT_A);
	//			break;
	//		}
	//	}
	//
	//return (dan);
	prmdier(">>>>> TM_Get");
	return 0; 
}

////////////////////////////////
void spko(UINT MapSby_rs)
{
	//	if((MapSby_rs != 1)&&(MapSby_rs != 2)&&(MapSby_rs != 4)&&(MapSby_rs != 8)) return;	
	//
	//	switch(Stend_Type)
	//	{
	//		case KIAV4U:
	////		case NOKV4U:
	//		{
	//			if(MapSby_rs==8) return;
	//			
	//			switch(MapSby_rs)
	//			{
	//				case 1:{hComS = hComSm[0]; break;}
	//				case 2:{hComS = hComSm[1]; break;}
	//				case 4:{hComS = hComSm[2]; break;}
	//			};
	//
	////			OnNastrS();
	//			int j=0;
	//			UCHAR bufper[300];
	//			for(int i=0; i<1000; i++)
	//			{
	//				j=ReadComS(200,&bufper[0]);
	//				if(j==0) break;
	//			} 
	//
	//			break;
	//		}
	//	};
	prmdier(">>>>> spko");

}

///////////////////////////////////////
int Put_spko(UINT MapSby, UINT col, UCHAR* buf)// возвращает (-1) если обмен не прошел
{
	//	int kol=0;
	//
	//	if((MapSby != 1)&&(MapSby != 2)&&(MapSby != 4)&&(MapSby != 8)) return(0);	
	//
	//	switch(Stend_Type)
	//	{
	//		case KIAV4U:
	////		case NOKV4U:
	//		{
	//			if(MapSby==8) return(0);
	//			
	//			switch(MapSby)
	//			{
	//				case 1:{hComS = hComSm[0]; break;}
	//				case 2:{hComS = hComSm[1]; break;}
	//				case 4:{hComS = hComSm[2]; break;}
	//			};
	//
	//			kol=WriteComS(col,buf);
	//			break;
	//		}
	//	}
	//
	//return (kol);
	prmdier(">>>>> Put_spko");
	return 0; 
}

/////////////////////////////////////// 
int Get_spko(UINT MapSby, UINT col, UCHAR* buf)// возвращает (-1) если обмен не прошел
{
	//	int kol=0;
	//
	//	if((MapSby != 1)&&(MapSby != 2)&&(MapSby != 4)&&(MapSby != 8)) return(0);	
	//
	//	switch(Stend_Type)
	//	{
	//		case KIAV4U:
	////		case NOKV4U:
	//		{
	//			if(MapSby==8) return(0);
	//			
	//			switch(MapSby)
	//			{
	//				case 1:{hComS = hComSm[0]; break;}
	//				case 2:{hComS = hComSm[1]; break;}
	//				case 4:{hComS = hComSm[2]; break;}
	//			};
	//
	//			for(int i=0;i*4<(col+5);i++)//занулени массива gruppa[] с запасом (+1 UINT)
	//			{
	//				((PUINT)buf)[i]=0x0;
	//			}
	//
	//			kol=ReadComS(col,buf);
	//			break;
	//		}
	//	}
	//
	//return (kol);
	prmdier(">>>>> Get_spko");
	return 0; 
}

///////////////////////////////////////////
int Put_sken(UINT MapSby,UINT k01,UINT colbit,UCHAR* buf)
{
	//	int kol=0;
	//
	////	if((MapSby != 1)&&(MapSby != 2)&&(MapSby != 4)&&(MapSby != 8)) return(0);	
	//
	//	switch(Stend_Type)
	//	{
	//		case KIAV4U:
	////		case NOKV4U:
	//		{
	//			if(MapSby&8) return(0);
	//
	//			if(k01==0)
	//			{
	//				Sken0.Reset(colbit);
	//
	//				if(MapSby&0x1) Sken0.AddDATA(1,0,colbit,(PVOID)buf);
	//				if(MapSby&0x2) Sken0.AddDATA(2,0,colbit,(PVOID)buf);
	//				if(MapSby&0x4) Sken0.AddDATA(3,0,colbit,(PVOID)buf);
	//
	//				Sken0.DoIt();
	//			}
	//
	//			if(k01==1)
	//			{
	//				Sken1.Reset(colbit);
	//
	//				if(MapSby&0x1) Sken1.AddDATA(1,0,colbit,(PVOID)buf);
	//				if(MapSby&0x2) Sken1.AddDATA(2,0,colbit,(PVOID)buf);
	//				if(MapSby&0x4) Sken1.AddDATA(3,0,colbit,(PVOID)buf);
	//
	//				Sken1.DoIt();
	//			}
	//			
	//			break;
	//		}
	//	}
	//
	//return colbit;
	prmdier(">>>>> Put_sken");
	return 0; 
}

///////////////////////////////////////////
int Get_sken(UINT MapSby,UINT k01,UCHAR* buf)
{
	//	int kol=0;
	//	
	//	if((MapSby != 1)&&(MapSby != 2)&&(MapSby != 4)&&(MapSby != 8)) return(-1);	
	//	switch(Stend_Type)
	//	{
	//		case KIAV4U:
	////		case NOKV4U:
	//		{
	//			if(MapSby==8) return(0);
	//
	//			if(k01==0)
	//			{
	//				if(MapSby==1) kol=Sken0.Take((PVOID)buf,1);
	//				if(MapSby==2) kol=Sken0.Take((PVOID)buf,2);
	//				if(MapSby==4) kol=Sken0.Take((PVOID)buf,3);
	//			}
	//
	//			if(k01==1)
	//			{
	//				if(MapSby==1) kol=Sken1.Take((PVOID)buf,1);
	//				if(MapSby==2) kol=Sken1.Take((PVOID)buf,2);
	//				if(MapSby==4) kol=Sken1.Take((PVOID)buf,3);
	//			}
	//
	//			break;
	//		}
	//	}
	//
	//return kol;
	prmdier(">>>>> Get_sken");
	return 0; 
}

///////////////////////////////////////////
int Clk_sken(UINT MapSby,UINT k01,UINT colbit)
{
	//	int kol=0;
	//	
	////	if((MapSby != 1)&&(MapSby != 2)&&(MapSby != 4)&&(MapSby != 8)) return(-1);	
	//	switch(Stend_Type)
	//	{
	//		case KIAV4U:
	////		case NOKV4U:
	//		{
	//			if(MapSby&8) return(0);
	//
	//			if(k01==0)
	//			{
	//				Sken0.Reset(colbit);
	//
	//				if(MapSby&1) Sken0.AddTI(1,colbit);
	//				if(MapSby&2) Sken0.AddTI(2,colbit);
	//				if(MapSby&4) Sken0.AddTI(3,colbit);
	//
	//				Sken0.DoIt();
	//			}
	//
	//			if(k01==1)
	//			{
	//				Sken1.Reset(colbit);
	//				
	//				if(MapSby&1) Sken1.AddTI(1,colbit);
	//				if(MapSby&2) Sken1.AddTI(2,colbit);
	//				if(MapSby&4) Sken1.AddTI(3,colbit);
	//
	//				Sken1.DoIt();
	//			}
	//		}
	//
	//	}
	//
	//return kol;
	prmdier(">>>>> Clk_sken");
	return 0; 
}

///////////////////////////////////////////
int Test_sken(UINT MapSby,UINT k01,UINT colbit,UCHAR* bufo,UCHAR* bufi)//bufo данные на передачу, bufi данные на прием 
{																	// производится передача самому себе,при замкнутом пермычкой кабеле
	//
	//	int kol;
	//	
	//	switch(Stend_Type)
	//	{
	//		case KIAV4U:
	////		case NOKV4U:
	//		{
	//			if(MapSby&8) return(0);
	//
	//			if(k01==0)
	//			{
	//				Sken0.Reset(colbit);
	//
	//				if(MapSby==1) Sken0.AddDATA(1,0,colbit,(PVOID)bufo);
	//				if(MapSby==1) Sken0.AddTI(1,colbit);
	//
	//				if(MapSby==2) Sken0.AddDATA(2,0,colbit,(PVOID)bufo);
	//				if(MapSby==2) Sken0.AddTI(2,colbit);
	//
	//				if(MapSby==4) Sken0.AddDATA(3,0,colbit,(PVOID)bufo);
	//				if(MapSby==4) Sken0.AddTI(3,colbit);
	//
	//				Sken0.DoIt();
	//
	//				if(MapSby==1) kol=Sken0.Take((PVOID)bufi,1);
	//				if(MapSby==2) kol=Sken0.Take((PVOID)bufi,2);
	//				if(MapSby==4) kol=Sken0.Take((PVOID)bufi,3);
	//
	//			}
	//
	//			if(k01==1)
	//			{
	//				Sken1.Reset(colbit);
	//
	//				if(MapSby==1) Sken1.AddDATA(1,0,colbit,(PVOID)bufo);
	//				if(MapSby==1) Sken1.AddTI(1,colbit);
	//
	//				if(MapSby==2) Sken1.AddDATA(2,0,colbit,(PVOID)bufo);
	//				if(MapSby==2) Sken1.AddTI(2,colbit);
	//
	//				if(MapSby==4) Sken1.AddDATA(3,0,colbit,(PVOID)bufo);
	//				if(MapSby==4) Sken1.AddTI(3,colbit);
	//
	//				Sken1.DoIt();
	//
	//				if(MapSby==1) kol=Sken1.Take((PVOID)bufi,1);
	//				if(MapSby==2) kol=Sken1.Take((PVOID)bufi,2);
	//				if(MapSby==4) kol=Sken1.Take((PVOID)bufi,3);
	//
	//			}
	//			
	//			break;
	//		}
	//		
	//	}
	//
	//return kol;
	prmdier(">>>>> Test_sken");
	return 0; 
}

////////////////////////////////////////////////
//тпо ла-48, проверка выдачи сигналов вкл и выкл
int Test_LA48(void)
{
	//
	//	switch(Stend_Type)
	//	{
	//		case KIAV4U:
	////		case NOKV4U:
	//		{
	//	
	//			USHORT d;
	//			WritePP_PP(1,1,PORT_A,0x3F);
	//			d=ReadPP_PP(1,2,PORT_A);
	//			if((d&0x3F)!=0x3F)
	//			{
	//				prmdi("#ОШИБКА, при проверки платы ЛА-48, сигналы вкл1.1-вкл3.2");
	//				return 1;
	//			}
	//
	//			WritePP_PP(1,1,PORT_A,0x2A);
	//			d=ReadPP_PP(1,2,PORT_A);
	//			if((d&0x3F)!=0x2A)
	//			{
	//				prmdi("#ОШИБКА, при проверки платы ЛА-48, сигналы вкл1.1-вкл3.2");
	//				return 1;
	//			}
	//
	//			WritePP_PP(1,1,PORT_A,0x15);
	//			d=ReadPP_PP(1,2,PORT_A);
	//			if((d&0x3F)!=0x15)
	//			{
	//				prmdi("#ОШИБКА, при проверки платы ЛА-48, сигналы вкл1.1-вкл3.2");
	//				return 1;
	//			}
	//
	//
	//			WritePP_PP(1,1,PORT_B,0x3F);
	//			d=ReadPP_PP(1,2,PORT_B);
	//			if((d&0x3F)!=0x3F)
	//			{
	//				prmdi("#ОШИБКА, при проверки платы ЛА-48, сигналы выкл1.1-выкл3.2");
	//				return 1;
	//			}
	//
	//			WritePP_PP(1,1,PORT_B,0x2A);
	//			d=ReadPP_PP(1,2,PORT_B);
	//			if((d&0x3F)!=0x2A)
	//			{
	//				prmdi("#ОШИБКА, при проверки платы ЛА-48, сигналы выкл1.1-выкл3.2");
	//				return 1;
	//			}
	//
	//			WritePP_PP(1,1,PORT_B,0x15);
	//			d=ReadPP_PP(1,2,PORT_B);
	//			if((d&0x3F)!=0x15)
	//			{
	//				prmdi("#ОШИБКА, при проверки платы ЛА-48, сигналы выкл1.1-выкл3.2");
	//				return 1;
	//			}
	//
	//			prmdi("#При проверки сигналов вкл1.1-вкл3.2,выкл1.1-выкл3.2(ЛА-48) ошибок не обнаружено");
	//			return 0;
	//		}
	//
	//
	//	}
	prmdier(">>>>> Test_LA48");
	return 0; 
}

////////////////////////////////////////////////
//тпо проверка интрументального канала
/////////////////////////////////////// 
int Tget_pko(UINT MapSby, UINT col, UCHAR* buf)// возвращает (-1) если обмен не прошел
{
	//	int kol=0;
	//
	//	if((MapSby != 1)&&(MapSby != 2)&&(MapSby != 4)&&(MapSby != 8)) return(0);	
	//
	//	switch(Stend_Type)
	//	{
	//		case KIAV4U:
	////		case NOKV4U:
	//		{
	//			if(MapSby==8) return(0);
	//			
	//			switch(MapSby)
	//			{
	//				case 1:{hComS = hCom[0]; break;}
	//				case 2:{hComS = hCom[1]; break;}
	//				case 4:{hComS = hCom[2]; break;}
	//			};
	//
	//			for(int i=0;i*4<(col+5);i++)//занулени массива gruppa[] с запасом (+1 UINT)
	//			{
	//				((PUINT)buf)[i]=0x0;
	//			}
	//
	//			kol=ReadComS(col,buf);
	//			break;
	//		}
	//	}
	//
	//return (kol);
	prmdier(">>>>> Tget_pko");
	return 0; 
}

///////////////////////////////////////
int Tput_pko(UINT MapSby, UINT col, UCHAR* buf)// возвращает (-1) если обмен не прошел
{
	//	int kol=0;
	//
	//	if((MapSby != 1)&&(MapSby != 2)&&(MapSby != 4)&&(MapSby != 8)) return(0);	
	//
	//	switch(Stend_Type)
	//	{
	//		case KIAV4U:
	////		case NOKV4U:
	//		{
	//			if(MapSby==8) return(0);
	//			
	//			switch(MapSby)
	//			{
	//				case 1:{hComS = hCom[0]; break;}
	//				case 2:{hComS = hCom[1]; break;}
	//				case 4:{hComS = hCom[2]; break;}
	//			};
	//
	//			kol=WriteComS(col,buf);
	//			break;
	//		}
	//	}
	//
	//return (kol);
	prmdier(">>>>> Tput_pko");
	return 0; 
}

////////////////////////////////////////////////
//тпо PCI-IRQ проверка выдачи ТИ, выдачи прерываний
/////////////////////////////////////// 




////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////
//-------------------- TMP 16.06.08 ------------------------
void t_pw27(UINT MapSby)
{
	//	if(Stend_Type==KIAV4U) return;
	////	if(Stend_Type==NOKV4U) return;
	//	
	//	if(!fl_Init_ADRI_OK) return;
	//	if(MapSby == -1) return;
	//	if(!MapSby)
	//	{
	//		Set_Pit_MKP(_p27V_, _OFF_KP_, _OFF_KP_);
	//	}
	//	
	//	/*
	//	
	//	*/
	//	USHORT kod_RK2 = (USHORT)((MapSby&0x7)<<12);
	//
	//	Writemem((USHORT)(ADDR_MKP|2), kod_RK2);
	//	
	//	Sleep(300);
	prmdier(">>>>> t_pw27");

}
//----------------------------------------------------------
void mcSwitch(UINT vectmc0, UINT vectmc1)
{
	prmdier(">>>>> mcSwitch");
	//if((vectmc0 > 0xFF)||(vectmc1 > 0xFF)) return;	

	//USHORT vect =  ((vectmc0<<1) | ((vectmc0>>7)&1)) | (((vectmc1<<1) | ((vectmc1>>7)&1))<<8); 
	//////////////////////////////////////
	//switch(Stend_Type)
	//{
	//
	//	case KIABVM:
	//	case KIABVMm:
	//	{
	//		if(!fl_Init_ADRI_OK) return;
	//					
	//		Mkc(ADDR_MKS_4,  _R12_, _C_MKS_, vect);
	//		Sleep(70);
	//	break;
	//	}
	//default: return; ///!!!!!!!!!!!!!!!!!!!!!!!!!!
	//};
}
//----------------------------------------------------------
//KK_Mess MKO_Msg; 
//CEvent ev_PCI_MKO;
void mcbcMsg(UINT mc, UINT cw, UINT* data_in, UINT* data_out)
{
	prmdier(">>>>> mcbcMsg");
	////////////////////////////////////
	//switch(Stend_Type)
	//{
	//
	//	case KIABVM:
	//	case KIABVMm:
	//	case KIABCVMS:
	//	case KIABCVMS01:
	//	{
	//	
	//	UINT curr_n_card = 0;
	//	UINT curr_n_tmk = ((mc>>4)&1);
	//	
	//	Set_KK(curr_n_card , curr_n_tmk, &ev_PCI_MKO);

	//	MKO_Msg.n_bus=(mc&1);
	//	MKO_Msg.adr_ou=(USHORT)(cw>>11);
	//	MKO_Msg.sub_adr=(USHORT)((cw>>5)&0x1F);
	//	MKO_Msg.kol_word = (USHORT)(cw&0x1F);
	//		
	//		if((MKO_Msg.sub_adr == 0)||(MKO_Msg.sub_adr == 31))
	//		{  
	//		
	//			if(cw & 0x400)
	//			{
	//				if(cw & 0x10) MKO_Msg.kod_mess = CTRL_C_AD;
	//				else MKO_Msg.kod_mess = CTRL_C_A;
	//			}
	//			else
	//			{
	//				if(cw & 0x10)
	//				{
	//					MKO_Msg.kod_mess = CTRL_CD_A;
	//					MKO_Msg.Inp_Data[0] = data_in[0];
	//				}
	//				else MKO_Msg.kod_mess = CTRL_C_A;
	//			}
	//	
	//		} 
	//		else 
	//		{  
	//			if(MKO_Msg.kol_word == 0) MKO_Msg.kol_word = 32;
	//			
	//				if(!(cw & 0x400)) 
	//			{
	//				MKO_Msg.kod_mess = DATA_BC_RT;
	//				for(int yy = 0; yy<32; yy++)	MKO_Msg.Inp_Data[yy] = data_in[yy];
	//			}
	//			
	//			else
	//			{  
	//				MKO_Msg.kod_mess = DATA_RT_BC;
	//			} 
	//		} 
	//
	//	MKO_Msg.err = 0;

	//	int yy;
	//	for(yy = 0; yy<32; yy++)
	//		MKO_Msg.Out_Data[yy] = 0;

	//	
	//	CreateMess_KK(curr_n_card, curr_n_tmk, &MKO_Msg, 1, 0, 1);
	//	Start_KK(curr_n_card, curr_n_tmk);
	//	Sleep(30);
	//	//--------------------------
	//	data_out[0] = MKO_Msg.err;
	//	data_out[1] = MKO_Msg.os[0];

	//	for(yy = 0; yy<32; yy++) data_out[yy+2] = MKO_Msg.Out_Data[yy];


	//	break;
	//	}
	//default: return; ///!!!!!!!!!!!!!!!!!!!!!!!!!!
	//};
}


///////////////////////////////////////////////////////////////////////
//static OU_Mem	MKO_OU_mem;	
static USHORT OU_PA = 0;
static USHORT OU_DIR = 0;

void mcrtMsg_Put(UINT mc, UINT sw, UINT* data_in)
{
	prmdier(">>>>> mcrtMsg_Put");
	//////////////////////////////////////
	//switch(Stend_Type)
	//{
	//
	//	case KIABVM:
	//	case KIABVMm:
	//	case KIABCVMS:
	//	case KIABCVMS01:
	//	{
	//	
	//	UINT curr_n_card = 0;
	//	UINT curr_n_tmk = ((mc>>4)&1);
	//	USHORT AOU = (USHORT)(sw>>11);
	//	USHORT PA = ((mc>>21)&0x1F);

	//	for(int yy = 0; yy <  32; yy++)	MKO_OU_mem.Send_Data[PA].Data[yy] = data_in[yy];
	//	
	//	Set_OU(curr_n_card , curr_n_tmk, &MKO_OU_mem, &ev_PCI_MKO, &OU_PA, &OU_DIR);
	//	Set_AOU(curr_n_card , curr_n_tmk, AOU, 0);
	//	Send_Mess(curr_n_card , curr_n_tmk, PA);
	//	Set_OS_BIT(curr_n_card , curr_n_tmk, (USHORT)(sw&0x1FF));
	//	}
	//};
}
///////////////////////////////////////////////////////////////////////
void mcrtMsg_Get(UINT mc, UINT rt, UINT sa, UINT* data_out)
{
	prmdier(">>>>> mcrtMsg_Get");
	/*switch(Stend_Type)
	{

	case KIABVM:
	case KIABVMm:
	case KIABCVMS:
	case KIABCVMS01:
	{

	UINT curr_n_card = 0;
	UINT curr_n_tmk = ((mc>>4)&1);

	Get_Mess(curr_n_card , curr_n_tmk, sa);

	data_out[0] = MKO_OU_mem.Get_Data[sa].err;
	data_out[1] = MKO_OU_mem.Get_Data[sa].KS;
	for(int yy = 0; yy <  32; yy++)	data_out[yy+2] = MKO_OU_mem.Get_Data[sa].Data[yy];
	}
	};*/
}

/////////////////////////////////////////////////////////////////////////

/*
////////////////////////////////////////////////////
if(my_s[0].CompareNoCase("MKO_MSG_Set") == 0)
{
if(my_s[1].IsEmpty() || my_s[2].IsEmpty() || my_s[3].IsEmpty() || my_s[4].IsEmpty() || (fpere(my_s[1])>1)) {prmdier(Errs); continue;}

switch(Stend_Type)
{
case NOKCBK:
{
prmdi(direct);
USHORT out_buf[40];
for(int yy = 0; yy<35, !my_s[yy].IsEmpty(); yy++)
out_buf[yy] = (USHORT)fpere(my_s[yy+4]);

////
Buf_To_MKO(fpere(my_s[1]), fpere(my_s[2]), fpere(my_s[3]), out_buf[0], (out_buf+1), yy);
////
break;
}
}

continue;
}
////////////////////////////////////////////////////
if(my_s[0].CompareNoCase("MKO_MSG_Get") == 0)
{
if(my_s[1].IsEmpty() || my_s[2].IsEmpty() || my_s[3].IsEmpty() || !my_s[4].IsEmpty() || (fpere(my_s[1])>1)) {prmdier(Errs); continue;}

switch(Stend_Type)
{
case NOKCBK:
{
prmdi(direct);
USHORT in_buf[40];
USHORT KS = 0;
MKO_To_Buf(fpere(my_s[1]), fpere(my_s[2]), fpere(my_s[3]), in_buf, &KS);

//gruppa[0] = MKO_Inf[0][Cur_Adr[0]][Cur_p_Adr[0]].Ks;
gruppa[0] = KS;
gruppa1[0] = gruppa[0];
gruppa2[0] = gruppa[0];
gruppa3[0] = gruppa[0];
gruppa4[0] = gruppa[0];

for(int yy = 0; yy<32; yy++)
{
//gruppa[yy+1] = MKO_Inf[0][Cur_Adr[0]][Cur_p_Adr[0]].Inf[yy];
gruppa[yy+1] = in_buf[yy];
gruppa1[yy+1] = gruppa[yy+1];
gruppa2[yy+1] = gruppa[yy+1];
gruppa3[yy+1] = gruppa[yy+1];
gruppa4[yy+1] = gruppa[yy+1];
}
/*
MKO_Inf[0][Cur_Adr[0]][Cur_p_Adr[0]].fl_new = FALSE;
if((Cur_p_Adr[0] == 0) || (Cur_p_Adr[0] == 31))
{
MKO_Inf[0][Cur_Adr[0]][0].fl_new = FALSE;
MKO_Inf[0][Cur_Adr[0]][1].fl_new = FALSE;
}
*/
/*					break;
}
}

continue;
}

*/

void pwCtr_rez_BVM(UINT MapSby)
{
	prmdier(">>>>> pwCtr_rez_BVM");

	//		//////
	//	if((Stend_Type!=KIAV4U)&&(Stend_Type!=NOK1VM))
	//	{
	//		if(!fl_Init_ADRI_OK) return;
	//	}
	//
	//	if(MapSby == -1) return;
	//
	/////////////////////////////////////////
	//	switch(Stend_Type)
	//	{
	//	case KIACBK:{break;	}
	//	////////////////////////
	//	case NOK1VM:{break;	}
	//	////////////////////////
	//	case KIABVM:
	//			{
	//				USHORT r1 = 0, r2 = 0;
	//				////
	//				Mis_Ru(0);
	//				Mis_Ru(0x400);
	//				Mis_Ru(0x1401);
	//				////
	//				for(int nr = 0; nr<3; nr++)
	//				r1 = (USHORT)(r1 | (((MapSby>>nr)&1)*3)<<(2*nr)) ;
	//				
	//				r2 = (USHORT)(~r1 & 0x3F);
	//		
	//				////
	//				Mkc(ADDR_MKS_4, _R3_, _A_MKS_, 0x44);
	//				////
	//				Mkc(ADDR_MKS_4, _R2_, _A_MKS_, (USHORT)(r2<<8));
	//				if(r2) Sleep(200);
	//				Mkc(ADDR_MKS_4, _R2_, _A_MKS_, 0);
	//				////
	//				Mkc(ADDR_MKS_4, _R3_, _A_MKS_, 0);
	//				////////////////////////////////
	//				
	//				Mkc(ADDR_MKS_4, _R3_, _A_MKS_, 0x11);
	//				////
	//				Mkc(ADDR_MKS_4, _R1_, _A_MKS_, r1);
	//				if(r1) Sleep(200);
	//				Mkc(ADDR_MKS_4, _R1_, _A_MKS_, 0);
	//				////
	//				Mkc(ADDR_MKS_4, _R3_, _A_MKS_, 0);
	//				////
	//				Mis_Ru(0);
	//				////
	//
	//				break;
	//			}
	//	////////////////////////
	//		case KIABVMm:
	//		{
	//			if(!fl_Init_ADRI_OK) return;
	//					
	//			if(MapSby == 0)
	//			{
	//				Mkc(ADDR_MKS_3_101, _R1_, _C_MKS_, 0); 
	//				return;
	//			}
	//			//-----------
	//			USHORT r12 = 0;
	//
	//			
	//			r12 = (0x8*((~MapSby)&1)) | (0x200*(((~MapSby)>>1)&1)) | (0x2000*(((~MapSby)>>2)&1)) \
	//				| (0x40*(pw27_on&1))  | (0x4080*((pw27_on>>1)&1))  | (0x8000*((pw27_on>>2)&1));
	//
	//			Mkc(ADDR_MKS_3_101, _R12_, _C_MKS_, r12); 
	//			Sleep(200);
	//			Mkc(ADDR_MKS_3_101, _R12_, _C_MKS_, 0); 
	//
	//
	//			r12 = (0x2*(MapSby&1))  | (0x20*((MapSby>>1)&1))   | (0x800*((MapSby>>2)&1)) \
	//				| (0x40*(pw27_on&1))| (0x4080*((pw27_on>>1)&1))| (0x8000*((pw27_on>>2)&1));
	//
	//			Mkc(ADDR_MKS_3_101, _R12_, _C_MKS_, r12); 
	//			Sleep(200);
	//			Mkc(ADDR_MKS_3_101, _R12_, _C_MKS_, 0); 
	//			//-----------
	//			break;
	//		
	//		}
	//	////////////////////////
	//	 		case KIABCVMS:
	//			case KIABCVMS01:
	//			{
	//				USHORT r1 = 0, r2 = 0;
	//				////
	//				Mis_Ru(0);
	//				Mis_Ru(0x400);
	//				Mis_Ru(0x1401);
	//				////
	//				r1 = (((MapSby>>0)&1)<<1) | (((MapSby>>1)&1)<<3) | (((MapSby>>2)&1)<<5);
	//
	//				r2 = (((((~MapSby)>>0)&1)<<1) | ((((~MapSby)>>1)&1)<<3) | ((((~MapSby)>>2)&1)<<5))<<8;
	//				
	//				////
	//				DO_WritePort(c7256_0,0, r2);
	//				if(r2) Sleep(200);
	//				DO_WritePort(c7256_0,0, 0);
	//				////////////////////////////////
	//				DO_WritePort(c7256_0,0, r1);
	//				if(r1) Sleep(200);
	//				DO_WritePort(c7256_0,0, 0);
	//				////////////////////////////////
	//				Mis_Ru(0);
	//				////
	//
	//				break;
	//			}
	//	////////////////////////
	//	case KIAV4U:{break;	}
	//
	//	////////////////////////
	//	default: return;
	//	};
	///////////////////////////////////////
}

//----------------------------------------
void MV_Enable(int on_off)
{
	prmdier(">>>>> MV_Enable");
	//switch(Stend_Type)
	//{
	//	case KIACBKR:
	//	{
	//		IPV_Set_Module_Adr(ADDR_IPV);
	//		IPV_Start_Stop(0); 

	//		if(!on_off){return;}
	//		if(on_off>2){return;}

	//		IPV_Set_Amp (6.0);        // Амплитуда сигнала 5 вольт
	//		IPV_Set_Comp (2.0, (float)-12.8);
	//		IPV_Set_Pause1 (4940);
	//		
	//		IPV_Set_Mode (-1, 0, FALSE, TRUE);
	//		/////////////////////
	//		UINT mas[1000];	
	//		memset(mas, 0, sizeof(UINT)*1000);

	//		for(int yy = 0; yy < 201; yy++)
	//		{
	//			IPV_Write_OZU(0, yy*1000, 1000, (UINT*)mas);
	//			IPV_Write_OZU(1, yy*1000, 1000, (UINT*)mas);
	//		}

	//		/////////////////////////////////
	//			mas[0] = (0x15<<(on_off-1));
	//			mas[1] = 0;
	//			mas[2] = 0;
	//			mas[3] = 0;
	//			mas[4] = 0;

	//		IPV_Write_OZU(0, 0, 1000, mas);
	//		/////////////////////////////////
	//		IPV_Set_Adr(0, 200000);
	//		
	//		IPV_Start_Stop(1);	
	//		
	//		break;	
	//	}
	//////////////////////////
	//	default: return;
	//};
}
//----------------------------------------
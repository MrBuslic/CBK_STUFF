#include "stdafx.h"
#include "afxmt.h"

#include "visawrap.h"

#define	COM	1		//	команда
#define	WREG	2	//	запись на регистр
#define	RREG	3	//	чтение с регистра
#define	WMEMP	4	//	запись по программному адресу
#define	RMEMP	5	//	чтение по программному адресу
#define	WMEMF	6	//	запись по физическому адресу
#define	WMEMF26	26	//	запись по физическому адресу
#define	RMEMF	7	//	чтение по физическому адресу
#define	RESPKO	8	//	сброс ПКО
#define	WMEMPS	9	//	запись слова по программному адресу
					//	без инвалидизации
#define	RESET	10	//	
#define	INTER	11	//
#define	WMEMPSET	12	//	запись по программному адрес SET
#define	DIMA_PKO	0xFF //	
#define	RMEMFAST	17	//	блочное чтение по физическому адресу


CCriticalSection forpro;
UCHAR pkobuf[1000];
UCHAR Sum(UCHAR *p,int kol);
int in_char(UCHAR *p);
int Pko(UINT rez,
		UCHAR ou,	//	номер ОУ
		UINT adr,	//	либо номер регистра,либо адрес в ЗУ
		int kol,	//	кол-во информационных байт, либо команда
		UCHAR *buf	//	указатель на буфер обмена
		);
extern void prmdi(CString);
extern void prmdier(CString str);
extern UINT PtoF(UINT adr);
extern UINT adr_cause;
extern UCHAR	OU;


////////////////////////////////////////////////////////////
int Pko(UINT rez,
		UCHAR ou,	//	номер ОУ
		UINT adr,	//	либо номер регистра,либо адрес в ЗУ,скорость
		int kol,	//	кол-во информационных байт, либо команда
		UCHAR *buf	//	указатель на буфер обмена
		)
{
	forpro.Lock();
	int otv=1;
	switch(rez)
	{
	case WREG:
		{
			otv=VisaWrapper::Instance().GetPko()->PkoWr(adr,kol,buf);break;
		}
	case RREG:
		{
			otv=VisaWrapper::Instance().GetPko()->PkoRr(adr,kol,buf);break;
		}
	case WMEMP:
		{
			otv=VisaWrapper::Instance().GetPko()->PkoWmp(adr,kol,buf);break;
		}
	case WMEMPS:
		{
			otv=VisaWrapper::Instance().GetPko()->PkoWmpS(adr,kol,buf);break;
		}
	case RMEMP:
		{
			otv=VisaWrapper::Instance().GetPko()->PkoRmp(adr,kol,buf);break;
		}
	case WMEMPSET:
		{
			otv=VisaWrapper::Instance().GetPko()->PkoWmpSet(adr,kol,buf);break;
		}
	case WMEMF:
		{
			otv=VisaWrapper::Instance().GetPko()->PkoWmf(adr,kol,buf);break;
		}
	case WMEMF26:
		{
			otv=VisaWrapper::Instance().GetPko()->PkoWmf26(adr,kol,buf);break;
		}
	case RMEMF:
		{
			otv=VisaWrapper::Instance().GetPko()->PkoRmf(adr,kol,buf);break;
		}
	case RMEMFAST:
		{
			otv=VisaWrapper::Instance().GetPko()->PkoRmfast(adr,kol,buf);break;
		}
	case RESET:
		{
			otv=VisaWrapper::Instance().GetPko()->PkoReset();break;
		}
	case INTER:
		{
			otv=VisaWrapper::Instance().GetPko()->PkoInter();break;
		}
	case DIMA_PKO:
		{
			otv=VisaWrapper::Instance().GetPko()->PkoWr1(adr,kol,buf);break;
		}
	}
	forpro.Unlock();
	return(otv);
}
//////////////////////////////////////////////
/////////////////////////////////////////////////////
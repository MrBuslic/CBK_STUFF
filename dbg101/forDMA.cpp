#include "stdafx.h"
#include "Ldbg.h"


#define RD	0
#define RA	1
#define RRate	2
#define REvnt	3
#define RReset	5
#define RRec	0xF
#define RAcR	0X10
#define RAcW	0x11
#define RAcCh	0x1B
#define	COM	1		//	команда
#define	WREG	2	//	запись на регистр
#define	RREG	3	//	чтение с регистра
#define	WMEMP	4	//	запись по программному адресу
#define	RMEMP	5	//	чтение по программному адресу
#define	WMEMF	6	//	запись по физическому адресу
#define	RMEMF	7	//	чтение по физическому адресу
#define	RESPKO	8	//	сброс ПКО
#define	WMEMPS	9	//	запись слова по программному адресу
					//	без инвалидизации
#define	RESET	10	//	
#define	INTER	11	//	

UINT AdrForLov=0x0800000C;
HANDLE  hComDMA=NULL;
extern int on_byte;
extern int NewRegs(void);
extern UINT paus;
extern DWORD dwErr, dwMask, kol;
extern int Pko(UINT rez,
		UCHAR ou,	//	номер ОУ
		UINT adr,	//	либо номер регистра,либо адрес в ЗУ
		int kol,	//	кол-во информационных байт, либо команда
		UCHAR *buf	//	указатель на буфер обмена
		);


int WriteDMA(UINT adrp, UINT dat);
int ReadComDMA(int col,UCHAR* buf);
void OnTaDMA(void); 
void OnNastrDMA(void); 
UINT ReadDMA(UINT adrp);
UINT PtoF(UINT adr);
extern void prmdi(CString str);
extern void prmdier(CString str);
extern void prsoob(CString str);
extern UCHAR	OU;
CString nOsTpo;
int InitKernel();
int TmpKernel(UINT adrw, UINT ,CString name);
extern CString StartBin,out;
extern CLdbgApp theApp;
extern CString DefaultDir,SystemDir;
////////////////////////////////////////////////////////////////////////
int InitKernel()
{
		CFile file;

	CWaitCursor gg;
	if(StartBin!="")
	{
		nOsTpo=StartBin;
			if(!file.Open(nOsTpo,
		CFile::modeRead|CFile::typeBinary, NULL))
			{
		out.Format("#Фатальная ошибка - нет файла %s ",nOsTpo);
		prmdier(out);
		out.SetAt(0,' ');AfxMessageBox(out,	MB_OK|MB_ICONSTOP);

		
			return(1);
			}
			file.Close();
	}
	else
	{
	 nOsTpo=DefaultDir+"/OsTpo.bin";
			if(!file.Open(nOsTpo,
		CFile::modeRead|CFile::typeBinary, NULL))
	{
				nOsTpo=SystemDir+"OsTpo.bin";
			if(!file.Open(nOsTpo,
		CFile::modeRead|CFile::typeBinary, NULL))
			{
		out.Format("#Фатальная ошибка - нет файла %s ",nOsTpo);
		prmdier(out);
		out.SetAt(0,' ');AfxMessageBox(out,	MB_OK|MB_ICONSTOP);

		
			return(1);
			}
			
	}
		file.Close();
	}
 if(TmpKernel(0xbFc00000, 0xbFc00000,nOsTpo))
 return(1);
 else
 {
	 Sleep(300);return(0);

}
}
UINT PtoF(UINT adr)
{
	
	if((adr>=0)&&(adr<=0x7FFFFFFF)) return(adr + 0x40000000);
	if((adr>=0x80000000)&&(adr<=0x9FFFFFFF)) return(adr & 0x3FFFFFFF);
	if((adr>=0xA0000000)&&(adr<=0xBFFFFFFF)) return(adr & 0x1FFFFFFF);
	return(adr);
}
////////////////////////////////////////////////////////////////////////
int WriteDMA(UINT adrp, UINT dat)
{
	union {
		UINT w;
		UCHAR a[4];
	}ad;
	int i;

	ad.w=dat;
	i= Pko(WMEMPS,	//запись словами без инвалидизации кеша
		OU,	
		 adrp,
		4,	
		&ad.a[0]
		);
	if(i)
	{
		prmdier("# Команда не выполнена 20");
		return(1);
	}
	return(0);

}
///////////////////////////////////////////////////////
UINT ReadDMA(UINT adrp)
{
	union {
		UINT w;
		UCHAR a[4];
	}ad;
	int i;

	 i= Pko(RMEMP,
		OU,
		 adrp,	
		4,	
		&ad.a[0]
		);
	if(i)
	{
		prmdier("# Команда не выполнена 21");
		return(0);
	}
	return(ad.w);
  }
// загрузка и запуск OsTpo.bin
UCHAR bufch1[1024];
int TmpKernel(UINT adrw, UINT ,CString name)
{
	CString otl;
	int otv;
	UINT adrwt;
		CFile file;
		union {
			UINT w;
		UCHAR ch[4];
		}buf;

////////////////////////////////////RESET
		adrwt=adrw;
			if(!file.Open(name,
		CFile::modeRead|CFile::typeBinary, NULL))
	{
		out.Format("#Фатальная ошибка - нет файла %s ",name);
		prmdier(out);
		out.SetAt(0,' ');AfxMessageBox(out,	MB_OK|MB_ICONSTOP);

		
			return(1);
	}

			//STOP-----------------------------
			buf.w=0x800044;
	otv=Pko(WREG,
		OU,	
		RAcCh,
		4,	
		&buf.ch[0]	
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcCh");
		return(1);
	}
	//=======================================
	//RESET----------------------------------
	buf.w=0x025;
	otv=Pko(WREG,
		OU,	
		RReset,
		1,
		&buf.ch[0]
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RReset");
		return(1);
	}
	Sleep(2);	//===============================================
	//RESET----------------------------------
	buf.w=0x020;
	otv=Pko(WREG,
		OU,	
		RReset,
		1,	
		&buf.ch[0]	
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RReset");
		return(1);
	}
	//===============================================


			for(;;)
			{
				int a=file.Read(&bufch1[0],512);
			if(!a)
			{
				file.Close(); break;
			}
	int i= Pko(WMEMPS,
		OU,	
		 adrwt,
		a,	
		&bufch1[0]	
		);
	if(i)
			{	file.Close();
				prmdier("# Не проходит загрузка образа ПЗУ");
				return(1);
			}
				adrwt+=512;
			}
			//////////GO
////////////////настройка и включение ловушки--------------------

			buf.w=0x80;	//снятие блокировки
	otv=Pko(WREG,
		OU,	
		RAcR,
		1,	
		&buf.ch[0]
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcR");
		return(1);
	}


			buf.w=0x84;	// установка блокировки
	otv=Pko(WREG,
		OU,	
		RAcW,
		1,	
		&buf.ch[0]	
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcW");
		return(1);
	}

	NewRegs();	// начальная установка новых регистров

			buf.w=(AdrForLov|3);	// включение ловушки
	otv=Pko(WREG,
		OU,	
		RRec,
		4,	
		&buf.ch[0]
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RRec");
		return(1);
	}

	return(0);
			
}


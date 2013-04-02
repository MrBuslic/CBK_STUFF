#include "stdafx.h"
#include "afxmt.h"
#include "Ldbg.h"
#include "sopdbgDoc.h"
#include "sopdbgView.h"
#include "Model.h"
#include "TrModel.h"
#include "MainFrm.h"
#include "ComandBar.h"
#include "Resource.h"
#include "Bp.h"
#include "ClientSocket.h"

#include "sharedmem.h"

#define WM_MDI1                      WM_APP+1
#define WM_MDI2                      WM_APP+2
#define WM_MDI3                      WM_APP+3
#define WM_MDI191                      WM_APP+191
#define WM_MDI38                      WM_APP+38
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
typedef struct _m_bp{
	UINT pr;	//признаки
	UINT adr;
	UINT save;
	UINT count;
}M_BP;
extern HANDLE hCom2;
extern UCHAR	OU;
extern M_BP m_bp[];
extern CBp *pBp;
typedef struct {
  UINT	st_name;		/* Symbol name, index in string tbl */
  UINT	st_value;		/* Value of the symbol */
  UINT	st_size;		/* Associated symbol size */
  UCHAR	st_info;		/* Type and binding attributes */
  UCHAR	st_other;		/* No defined meaning, 0 */
  USHORT	st_shndx;		/* Associated section index */
} Elf32_External_Sym;

typedef struct {
	UINT	n_strx;	// смещение в stabst
	UCHAR	n_type;	// тип
	UCHAR	n_other;	// =0
	USHORT	n_desc;	// обычно - номер строки
	UINT	n_value;	//  обычно - адрес
}Elf32_stab;
extern HWND hBp;
extern CComandBar *pCom;
extern int Pko(UINT rez,
		UCHAR ou,	//	номер ОУ
		UINT adr,	//	либо номер регистра,либо адрес в ЗУ
		int kol,	//	кол-во информационных байт, либо команда
		UCHAR *buf	//	указатель на буфер обмена
		);

extern CString direct,Errs,strmdi,strForBr,strForDel;
extern void fchsum( UCHAR* buf);	// KS
extern int last_ind;
extern HWND m_W;
extern HWND hDmod;
extern int on_model;
extern UINT paus;
extern UINT  widasa;
extern      CString   imakom;         //Имя исходного командного файла.
extern      UINT      adresost;       //Адрес останова /есть всегда.
extern      CString   mestost;        //Текст, описывающий место останова.
extern      UINT      konez;          //=7, если ЦМ завершила программу.
extern      UINT      avar;           //=7, если если авар.ситуация в ЦМ.
extern      UINT      snat;           //=7, если надо снять мою задачу.
extern      UINT      gruppa[];   //Для чтения группы романовских чисел.
extern      UINT      tiprom;         //Определяет тип романовской перем.
extern UCHAR bufprPKO[];
extern int Zapros(void);
extern CString ms_bp[];
extern int AttachObj(int i,CString name);
int AttachRom(CString name);


////////////////////////////////////////
extern CString StrAdr;

extern union
{
	int i;
	UCHAR b[4];
}un;

////////////////////////////////////////
CCriticalSection fkl;


UINT fpere(CString str);
DCB dcb;
HANDLE hCom=NULL;
DWORD dwErr, dwMask, kol;
BOOL fSuccess;
OVERLAPPED o;
UCHAR bufpr[2000], bufper[2000];
UCHAR bufch[600];
extern CString direct;
double dfpere(CString str);
extern CString strmdi;
CString fName;
extern int LoadObj(int i,CString name);
void prmdier(CString str);
CString out,out1;
void printkl(CString str);
void prmdi(CString str);
extern CLdbgApp theApp;
CEditView* ev,*evdoc;
CLdbgDoc* doc,*docdoc;
CString priem;
void prsoob(CString str);
void KillAll(void);
void OnTa(void); 
int OnDataForKl(UINT n);
int WriteCom(int col,UCHAR* buf);
extern void ThreaDeb(LPDWORD lpdwParam);
int ReadCom(int col,UCHAR* buf);
void OnNastr(void); 
int InitCom();
typedef struct _lrom{
	CString *rom;
	UINT start;
	UINT ftext;
	UINT etext;
	UINT fdata;
	UINT edata;
	UINT fbss;
	UINT end;
	Elf32_stab* pstab;
	UINT lstab;
	UCHAR* pstabst;
	UINT lstabst;
	Elf32_External_Sym* psym;
	UINT lsym;
	UCHAR* pstrtab;
	UINT lstrtab;


}Srom;
Srom lrom[100]={0};
CString from[100];
int LoadRom(CString name);
int WBufCom(UINT adr, int len, UCHAR *buf);
int timer;
void	KillBp(UINT adrs,UINT adre);	// delete breakpoints
int KillRom(CString name);

UINT fpere(CString str)
{	char  *ppa;
	unsigned long la=1;
	la=strtoul(str,&ppa,0);
	return((UINT)la);
}
double dfpere(CString str)
{	char  *ppa;
	double la;	
	la=strtod( str, &ppa );
	return(la);
}

//////////////////////////////////////////////////////////////////////
int ReadCom(int col,UCHAR* buf)
{
	CString otl;
	const char* lpm;
	LPVOID lp;
	fSuccess=ReadFile(hCom2, buf, col, &kol, NULL);
	if(!fSuccess)
	{
			FormatMessage(
			FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
			NULL,
			GetLastError(),
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
			(LPTSTR)&lp, 0, NULL);
			lpm=(const char*)lp;
			::MessageBox(NULL, lpm,"Чтение" , 
				MB_OK|MB_ICONINFORMATION);
			LocalFree(lp); return(0);
	}
	return((int)kol);
}
//////////////////////////////////////////////////////////
int WriteCom(int col,UCHAR* buf)
{

		const char* lpm;
	LPVOID lp;

	CString s;
	if(1==1)
		{
				fSuccess=WriteFile(hCom2, buf, col, &kol, NULL);
	if(!fSuccess)
	{
			FormatMessage(
			FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
			NULL,
			GetLastError(),
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
			(LPTSTR)&lp, 0, NULL);
			lpm=(const char*)lp;
			::MessageBox(NULL, lpm,"Запись" , 
				MB_OK|MB_ICONINFORMATION);
			LocalFree(lp); return(kol);
	}
	return((int)kol);
		}

			return((int)col);

}
/////////////////////////////////////////////////////////////////////////
void prmdi(CString str)
{
	if(widasa) return;
	fkl.Lock();
	strmdi=str;
	::SendMessage(m_W,WM_MDI1,0,0);
	if (mclient && mclient->IsValid())
	{
		mclient->TxMsg()->Clear();
		mclient->TxMsg()->SetMessage(str.GetBuffer());
		mclient->PostData();
	};
	fkl.Unlock();

}
void printkl(CString str)
{
	fkl.Lock();
	strmdi=str;
	::SendMessage(m_W,WM_MDI1,0,0);
	if (mclient && mclient->IsValid())
	{
		mclient->TxMsg()->Clear();
		mclient->TxMsg()->SetMessage(str.GetBuffer());
		mclient->PostData();
	};
	fkl.Unlock();

}
void prmdier(CString str)
{
	//Beep(200,300);//snat=7;
	fkl.Lock();
	strmdi=str;
	::SendMessage(m_W,WM_MDI1,0,0);
	if (mclient && mclient->IsValid())
	{
		mclient->TxMsg()->Clear();
		mclient->TxMsg()->SetMessage(str.GetBuffer());
		mclient->PostData();
	};
	fkl.Unlock();

}

	
///////////////////////////////////////////////////
void prsoob(CString str)
{
	fkl.Lock();
	strmdi=str;
	::SendMessage(m_W,WM_MDI1,0,0);
	fkl.Unlock();

}

	
///////////////////////////////////////////////////
//// загрузка программы в целевую машину
int LoadRom(CString name)
{
	CString otl,nam1,nam2;
	int i;

	prmdi(direct);
	out=name;
	nam1=name;
	nam1.MakeLower();

	for(i=0;i<99;i++)
	{
		nam2=from[i];nam2.MakeLower(); 
		if((nam2==nam1)&&(lrom[i].rom!=0)) break;
		if(lrom[i].rom==0)
		{
			lrom[i+1].rom=0;
			from[i]=name;
			lrom[i].rom=&from[i];
	lrom[i].pstab=0;
	lrom[i].lstab=0;
	lrom[i].pstabst=0;
	lrom[i].lstabst=0;
	lrom[i].psym=0;
	lrom[i].lsym=0;
	lrom[i].pstrtab=0;
	lrom[i].lstrtab=0;
			break;
		}
	}
	if(i==99)
	{
		prmdier("#  Слишком много программ - команда не выполнена");
		lrom[i].rom=0;
		return(1);
	}
	if(lrom[i].pstab) 
		free(lrom[i].pstab);
	if(lrom[i].pstabst) free(lrom[i].pstabst);
	if(lrom[i].psym) free(lrom[i].psym);
	if(lrom[i].pstrtab) free(lrom[i].pstrtab);
	lrom[i].pstab=0;
	lrom[i].lstab=0;
	lrom[i].pstabst=0;
	lrom[i].lstabst=0;
	lrom[i].psym=0;
	lrom[i].lsym=0;
	lrom[i].pstrtab=0;
	lrom[i].lstrtab=0;

	if(LoadObj(i,name))
	{
	if(lrom[i].pstab) 
		free(lrom[i].pstab);
	if(lrom[i].pstabst) free(lrom[i].pstabst);
	if(lrom[i].psym) free(lrom[i].psym);
	if(lrom[i].pstrtab) free(lrom[i].pstrtab);
			from[i]="";
	lrom[i].pstab=0;
	lrom[i].lstab=0;
	lrom[i].pstabst=0;
	lrom[i].lstabst=0;
	lrom[i].psym=0;
	lrom[i].lsym=0;
	lrom[i].pstrtab=0;
	lrom[i].lstrtab=0;
			
			lrom[i].rom=0;
		return(1);
	}
	return(0);
}
/////////////////////////////////////////////
///////////////////////////////////////////////////
//// подключение отладочной информации 
int AttachRom(CString name)
{
	CString otl,nam1,nam2;
	int i;

	prmdi(direct);
	out=name;
	nam1=name; nam1.MakeLower();

	for(i=0;i<99;i++)
	{
		nam2=from[i];nam2.MakeLower();
		if((nam2==nam1)&&(lrom[i].rom!=0)) break;
		if(lrom[i].rom==0)
		{
			lrom[i+1].rom=0;
			from[i]=name;
			lrom[i].rom=&from[i];
	lrom[i].pstab=0;
	lrom[i].lstab=0;
	lrom[i].pstabst=0;
	lrom[i].lstabst=0;
	lrom[i].psym=0;
	lrom[i].lsym=0;
	lrom[i].pstrtab=0;
	lrom[i].lstrtab=0;
			break;
		}
	}
	if(i==99)
	{
		prmdier("#  Слишком много программ - команда не выполнена");
		lrom[i].rom=0;
		return(1);
	}
	if(lrom[i].pstab) 
		free(lrom[i].pstab);
	if(lrom[i].pstabst) free(lrom[i].pstabst);
	if(lrom[i].psym) free(lrom[i].psym);
	if(lrom[i].pstrtab) free(lrom[i].pstrtab);
	lrom[i].pstab=0;
	lrom[i].lstab=0;
	lrom[i].pstabst=0;
	lrom[i].lstabst=0;
	lrom[i].psym=0;
	lrom[i].lsym=0;
	lrom[i].pstrtab=0;
	lrom[i].lstrtab=0;

	if(AttachObj(i,name))
	{
	if(lrom[i].pstab) 
		free(lrom[i].pstab);
	if(lrom[i].pstabst) free(lrom[i].pstabst);
	if(lrom[i].psym) free(lrom[i].psym);
	if(lrom[i].pstrtab) free(lrom[i].pstrtab);
			from[i]="";
	lrom[i].pstab=0;
	lrom[i].lstab=0;
	lrom[i].pstabst=0;
	lrom[i].lstabst=0;
	lrom[i].psym=0;
	lrom[i].lsym=0;
	lrom[i].pstrtab=0;
	lrom[i].lstrtab=0;
			
			lrom[i].rom=0;
		return(1);
	}
	return(0);
}
/////////////////////////////////////////////
/////////////////////////////////////////////
void KillAll(void)
{
	CString nam1,nam2;

	prmdi(direct);
	for(;;)
	{
	if(lrom[0].rom==0) {return;}
	nam1=*lrom[0].rom;
	KillRom(nam1);
	}
}
///////////////////////////////////////////////////
///////////////////////////////////////////////////
//// уничтожение программы 
int KillRom(CString name)
{
	int i,j,ind_kill=0;
	UINT adrs, adre;
	CString nam1,nam2,otl;
	otl="# kill "+name;prmdi(otl);
	out=name;
	nam1=name; nam1.MakeLower();
	for(i=0;i<=99;i++)
	{
		if(lrom[i].rom==0) break;
		nam2=*lrom[i].rom;nam2.MakeLower();
		if((nam2==nam1)&&(lrom[i].rom!=0))
		{
	if(lrom[i].pstab) 
		free(lrom[i].pstab);
	if(lrom[i].pstabst) free(lrom[i].pstabst);
	if(lrom[i].psym) free(lrom[i].psym);
	if(lrom[i].pstrtab) free(lrom[i].pstrtab);
	lrom[i].pstab=0;
	lrom[i].lstab=0;
	lrom[i].pstabst=0;
	lrom[i].lstabst=0;
	lrom[i].psym=0;
	lrom[i].lsym=0;
	lrom[i].pstrtab=0;
	lrom[i].lstrtab=0;
			ind_kill=i;break;
		}
	}
		if((lrom[i].rom==0)||(i==99))
		{
			prmdier("# Нет такой программы");
			return(1);
		}
	

	adrs=lrom[ind_kill].ftext;adre=lrom[ind_kill].etext;
	KillBp(adrs,adre);	// delete breakpoints

	////////// подтянем таблицу
	for (i=ind_kill,j=ind_kill+1;lrom[j].rom!=0;i++,j++)
	{
		lrom[i]=lrom[j];from[i]=from[j];
		lrom[i].rom=&from[i];


	}
	lrom[i].rom=0;
	last_ind=0;return(0);
}
//////////////////////////////////////////////
void	KillBp(UINT adrs,UINT adre)	// delete breakpoints
{
	int i;

		for(i=0;i<1000;i++)
	{
		if(((m_bp[i].adr)>=adrs)&&((m_bp[i].adr)<=adre)) 
		if(m_bp[i].pr&4)
		{
			strForDel=ms_bp[i];
	::SendMessage( m_W,WM_MDI38,0,0);
		}
	}

		if(pBp)		::SendMessage(hBp,WM_MDI3,0,0);
}

/////////////////////////////////////////////
///// передача массива байтов
int WBufCom(UINT adr, int len, UCHAR *buf)
{

	int i;
	CWaitCursor a;

	for(i=0;i<3;i++)
	{
		if(!Zapros()) break;
		Sleep(11);continue;
	}

	if(i>=3)
	{
  i= Pko(WMEMPS,
		OU,	
		 adr,	
		len,	
		&buf[0]	
		);

	if(i)
	{
		prmdier("# Команда не выполнена 1"); return(1);
	}

		//		prmdier("# Нет связи с ЭЦМ");
//		prmdier("# Команда не выполнена"); return(1);
	}		

  i= Pko(WMEMP,
		OU,	
		 adr,	
		len,	
		&buf[0]	
		);

	if(i)
	{
		prmdier("# Команда не выполнена 2"); return(1);
	}


	Sleep(11);return(0);
	}
///////////////////////////////////////////////////////////
int OnDataForKl(UINT n)
{
		CString out,out1;
	int i,j,kp;
	union
	{
	UINT icod;
	UCHAR c[4];
	}d;


	for(i=0,kp=0;i<(int)n;kp++)
	{
		d.icod=0;
		for(j=0;i<(int)n;j++,i++)
		{
			if(j>3) break;
			d.c[j]=bufprPKO[i];
		}
		gruppa[kp]=d.icod;
	}
	return(0);
}
//////////////////////////////////////


#include "stdafx.h"
#include "Ldbg.h"
#include "sopdbgDoc.h"
#include "sopdbgView.h"
#include "Model.h"
#include "TrModel.h"
#include "ComandBar.h"
#include "Bp.h"
#include "Dr.h"
#include "DismBar.h"
#include "Disloc.h"
#include "Newmem.h"


//////////////////////////////////////////////////////////////////////
//#include "Dima_Files/Func_Test_PKO.h"
#include "Dima_Files/Dima_Func.h" 
#include "Dima_Files/Type_stend.h" 

#include "visawrap.h"
#include "sharedmem.h"

//#include "Dima_Files/Func_PCI_MKO_BASE.h" 
//////////////////////////////////////////////////////////////////////
#define	COM		1	//	команда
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
#define	RMEMFAST	17	//	блочное чтение по физическому адресу

#define RReset	5
#define RAcCh	0x1B

#define WM_MDI2                      WM_APP+2
#define WM_MDI3                      WM_APP+3
#define WM_MDI8                      WM_APP+8
#define WM_MDI10                      WM_APP+10
#define WM_MDI18                      WM_APP+18
#define WM_MDI191                      WM_APP+191
#define WM_MDI188                      WM_APP+188
#define WM_MDI38                      WM_APP+38
#define WM_MDI101                      WM_APP+101

extern UINT PtoF(UINT adr);
extern int WBufComFa26(UINT adr, int len, UCHAR *buf);
extern HWND hDmem;
extern CNewmem* pMem;

UCHAR	OU=0;
extern UINT mul_ind[];
extern Srom lrom[];
extern void	OnType(UINT adr,Srom* p1,char*);
extern void	OnTypeSet(UINT adr,Srom* p1,char*,CString,UINT);
extern HWND hDg;
extern int pDglob;
extern int Pko(UINT rez,
		UCHAR ou,	//	номер ОУ
		UINT adr,	//	либо номер регистра,либо адрес в ЗУ
		int kol,	//	кол-во информационных байт, либо команда
		UCHAR *buf	//	указатель на буфер обмена
		);

extern Cdisloc* pDl;
extern CDr* pDr;
extern void	Inbufpr(int n);
extern int AdrFromIdent(CString im, UINT &adr,CString& e_im);
extern BOOL m_ActivAc;
extern HWND hDl;
extern HWND hDr;
extern HWND hDl;
extern CString DefaultDir,SystemDir;
extern int temp_ex;
extern CDismBar* pDism;

extern HWND hDism;
extern int LocalsInResult(UINT epc);
extern HANDLE eDirective ;
extern UCHAR bufpr[], bufper[];
extern UINT fpere(CString str);
extern double dfpere(CString str);

extern CComandBar *pCom;
extern      UINT      gruppa[];   //Для чтения группы чисел.
extern void KillAll(void);

extern CBp *pBp;
extern UCHAR bufch[];
extern int OnDataForKl(UINT n);
extern int WBufCom(UINT adr, int len, UCHAR *buf);
extern int KillRom(CString name);
extern int AttachRom(CString name);
extern UCHAR last_char;
extern int LoadRom(CString name);
extern void prmdier(CString str);
extern int NomToAdr( CString str, UINT& adr);
extern CString direct,Errs,strmdi,strForBr,strForDel;
extern void prsoob(CString str);
extern int WriteCom(int col,UCHAR* buf);
extern char* Disass(unsigned long int cod,unsigned long int epc,unsigned short pr);
extern int ReadCom(int col,UCHAR* buf);
extern void fnext(void);
extern void fstep(void);
extern void fnexti(void);
extern void fcontin(void);
extern void fstepi(void);
extern int PrintRegs(UINT adr, CString p[]);
extern int PrintFRegs(UINT adr, CString p[]);
extern int	AnalBreak(void);
extern void prmdi(CString);
extern CString imakom;
extern CString name_regs[];
extern CString name_regs_st[];
extern CString name_fregs[];
extern int prtab;
extern      void  intkom(LPDWORD aaa);
extern UINT adr_regs;
extern UINT adr_pc;
extern UINT adr_cause;
extern UINT adr_fregs;
extern UINT mk_print;

BOOL globError = FALSE;
extern int jarus;

//////////////////////
extern void printkl(CString str);
extern void	OnTypeForGetadrT(UINT adr,Srom* p1,char* p2);
//////////////////////
void OnTypeT(CString s, CString out_string);
///////////////////////

int uu=4;  //единица измерения
int nn=4;  //
extern int kolvo(CString stroka);
extern int format(CString st);
extern int perevod(UINT adr,UINT mn);

///// значения в contact
extern UINT mk_ok;
extern UINT mk_spok;
extern UINT mk_gop;
extern HWND hCom;
extern HWND hDmod;
extern HWND hBp;
extern HWND m_W;
extern int on_byte;
extern int on_model;
extern int VivRegs(CString s2,CString s3);
extern CString out,out1;
UINT ReadWord(UINT adr);
int OnDump(CString s2,CString s3);
void ThreaDeb(LPDWORD lpdwParam);
UCHAR last_char='\n';
UINT ADRI=0;	// адрес следующей выполняемой команды 
UINT ADRB=0;	// адрес следующего байта в ОЗУ по Х
UCHAR FORMAT='X';	// формат выдачи по Х или по I (instruction)
UINT GetAir(CString str);
UCHAR EDIZ='W';	// единица измерения по Х
UINT K_BREAK=015;
int OnWrite(CString s2,CString s3);
void	OnDisplay(void);	// In windows Display registers and memory
int prT=0;
int err_com=0;
int		OnPrintR(CString s2,CString s3);
int		OnPrintForGetadr(CString s2,CString s3);
extern void	OnTypeForGetadr(UINT adr,Srom* p1,char* p2);
UINT M_adr;
CString Me_im;
int OnSou(CString str);
HANDLE kDirective;
int fjmp(CString adrs, int pr);
void	OnDisLoc(void);	// In windows Display locals
UINT    prkom=0;
HANDLE Globkolp_k;
DWORD  Treadidp_k;
int 	OnDis(CString kol,CString f);
int WdatAdr(UINT adr, UINT dat);
void fchsum( UCHAR* buf);	// KS
int fLocInRes(void);
void InChar(UINT lp);
int prcommand=0;
UINT j_buf=0;
int fSet(CString str);
int fx(CString par, CString dat);
int ReadPrint(UINT n, UINT adr);
int RDatAdr(UINT n, UINT adr);
int Zapros(void);
int BreakIn(UINT adr);
int BreakOff(void);
int NoWait=0;
UCHAR bufchar[2000];
UCHAR bufprPKO[2000];
//////////////////////////////////////////////////////
//////// breakpoints
typedef struct _m_bp{
	UINT pr;	//признаки
	UINT adr;
	UINT save;
	UINT count;
}M_BP;
M_BP m_bp[1000]={0};
CString ms_bp[1000];
int DelBreak(CString str);
int DelAll(void);
void bib(void);
int AddBreak(int prbp, CString s, CString str);
CString NameExcCode[]={
		"Прерывание",
			"TLB - ячейка закрыта от записи",
			"TLB - при загрузке или выборке команды",
			"TLB - при запоминании",
			"ошибка адресации - загрузка или выборка команды",
			"ошибка адресации - запоминание",
			"ошибка шины - выборка команды",
			"ошибка шины - обращение к данным",
			"Syscall",
			"Breakpoint",
			"зарезервированная команда",
			"сопроцессор недоступен",
			"арифметическое переполнение"
};



/////////////////////////////////////////////////////

void bib(void)
{
	Beep(200,200);
}


////////////////////////////////////////////////
extern BOOL dirVis;
extern BOOL lineVis;
extern BOOL stopVis;
	UINT bpadr;
////////////////////////////////////////////////

	void ThreaDeb(LPDWORD )
	{
		try
		{
			int l,ls,i,t,it=0;
			CString otl,ss,s1,s2,s3,s,longstr;
			UINT bpadr;

			for(;;)
			{
				prcommand=0;

				if(!prkom)
				{
					dirVis = TRUE;
					lineVis = TRUE;
					stopVis = FALSE;
					::SendMessage(hCom,WM_MDI191,1,1);
					if(pBp)
					{
						HWND p2=GetDlgItem(hBp,IDC_BP);//->
						::EnableWindow(p2,TRUE);
						HWND p3=GetDlgItem(hBp,IDC_TBP);//->
						::EnableWindow(p3,TRUE);
						HWND p4=GetDlgItem(hBp,IDC_DELBP);//->
						::EnableWindow(p4,TRUE);
						HWND p5=GetDlgItem(hBp,IDC_DELALL);//->
						::EnableWindow(p5,TRUE);


					}
				}
				///////////////////////////////////////////////////
				if((prkom)&&!prT)
				{
					prT=1;SetEvent(kDirective);//PulseEvent(kDirective);
				}
				m_ActivAc=TRUE;		
				WaitForSingleObject(eDirective, INFINITE);
				ResetEvent(eDirective);

				prcommand=1;
				prT=0;
				if(pBp)
				{
					HWND p2=GetDlgItem(hBp,IDC_BP);//->
					::EnableWindow(p2,FALSE);
					HWND p3=GetDlgItem(hBp,IDC_TBP);//->
					::EnableWindow(p3,FALSE);
					HWND p4=GetDlgItem(hBp,IDC_DELBP);//->
					::EnableWindow(p4,FALSE);
					HWND p5=GetDlgItem(hBp,IDC_DELALL);//->
					::EnableWindow(p5,FALSE);
				}
				longstr=direct;
				while(longstr!="")
				{

					l=longstr.Find(';');
					if(l==(-1))
					{
						direct=longstr; longstr="";
					}
					else
					{
						direct=longstr.Left(l);
						for(i=0;i<=l;i++) longstr.SetAt(i,' ');
						longstr.TrimLeft();
					}

					Errs="# "+direct+" - "+"Ошибка";
					s=direct;
					s1=""; s2=""; s3="";

					s.TrimLeft(); s.TrimRight();
					if(s.IsEmpty()) 
					{
						prmdier(Errs);  continue;
					}

					i=s.Find(' ');t=s.Find('\t');
					if((i==(-1)) && (t==(-1)))
					{
						s1=s; s="";
					}
					else
					{
						if(i==(-1)) it=t;
						else if(t==(-1)) it=i;
						else
						{
							if((i!=(-1)) && (t!=(-1)))
							{
								if(i>t) it=t;
								else it=i;
							}
						}
						s1=s.Left(it);
						ls=s1.GetLength();
						for(i=0;i<ls; i++) s.SetAt(i,' ');
						s.TrimLeft();s.TrimRight();
					}
					s1.MakeUpper();
					//////////////////////
					if(s1=="SHELL")
					{
						system(s);
						prmdi(direct);  continue;
					}
					///////////////////////////////////////// s2
					if(!s.IsEmpty() && ((s1!="LOAD") &&(s1!="KILL") &&(s1!="ATTACH") &&(s1!="COMMAND") ))
					{
						i=s.Find(' ');t=s.Find('\t');
						if((i==(-1)) && (t==(-1)))
						{
							s2=s; s="";
						}
						else
						{
							if(i==(-1)) it=t;
							else if(t==(-1)) it=i;
							else
							{
								if((i!=(-1)) && (t!=(-1)))
								{
									if(i>t) it=t;
									else it=i;
								}
							}
							s2=s.Left(it);
							ls=s2.GetLength();
							for(i=0;i<ls; i++) s.SetAt(i,' ');
							s.TrimLeft();s.TrimRight();
						}
					}
					if((s1=="LOAD") ||(s1=="KILL") ||(s1=="ATTACH") ||(s1=="COMMAND") )
					{ s2=s; s="";s2.TrimLeft(); s2.TrimRight();}
					////////////////////////////////////////// s3
					if(!s.IsEmpty() && ((s1!="LOAD")&&(s1!="KILL")&&(s1!="ATTACH")&&(s1!="COMMAND")))
					{
						i=s.Find(' ');t=s.Find('\t');

						if((i==(-1)) && (t==(-1)))
						{
							s3=s; s="";
						}
						else
						{
							if(i==(-1)) it=t;
							else if(t==(-1)) it=i;
							else
							{
								if((i!=(-1)) && (t!=(-1)))
								{
									if(i>t) it=t;
									else it=i;
								}
							}
							s3=s.Left(it);
							ls=s3.GetLength();
							for(i=0;i<ls; i++) s.SetAt(i,' ');
							s.TrimLeft();s.TrimRight();
						}
					}
					///////////////////////////////////////// анализ директшвы
					//////////////////////////////////////////
					// Вставка функций для КИА ЦВМ101
					//prmdier(s1);
#include "Dima_Files\Add_to_ThDeb.cpp"
					//////////////////////////////////////////
					s1.MakeUpper();
					if(s1=="SET") {
						fSet(s2);
						OnDisplay();	// In windows Display registers and memory
						continue;};
						//////////////////////////////////
						if(s1=="X") {
							if((!s2.IsEmpty())&&(!s2.IsEmpty()))
							{
								if(s2.GetAt(0)!='/')
								{
									prmdier(Errs); continue;
								}
							}
							fx(s2,s3); continue;}
						/////////////////////////////////////////////////////////////

						if(s1=="ATTACH")
						{
							if(s2.IsEmpty())
							{
								prmdier(Errs); continue;
							}
							if(s3!="")
							{
								prmdier(Errs); continue;
							}
							if(AttachRom(s2))
							{
								prmdier("# Команда  не выполнена"); continue;
							}
							else
							{
								prmdi("# Команда выполнена"); continue;
							}
						}
						////////////////////////////////////////////////////////////
						if(s1=="LOAD")
						{
							if(s2.IsEmpty())
							{
								prmdier(Errs); continue;
							}
							if(s3!="")
							{
								prmdier(Errs); continue;
							}

							if(LoadRom(s2))
							{
								prmdier("# Загрузка не выполнена"); continue;
							}
							else
							{
								Sleep(56);
								OnDisplay();	// In windows Display registers and memory
								prmdi("# Загрузка выполнена"); continue;
							}
						}
						//////////////////////////////////////////////////////////
						if(s1=="SCD")
						{
							if(s2=="*")
							{
								SetCurrentDirectory( LPCTSTR (DefaultDir ));
								s1=s1+" * #" +DefaultDir;
								prmdi(s1); continue;
							}
							if(!SetCurrentDirectory( LPCTSTR (s2 )))
							{
								prmdier(Errs); continue;
							}
							s1=s1+" "+s2;
							prmdi(s1); continue;
						}
						/////////////////////////////////////////////////////
						if(s1=="SSD")
						{
							if(!SetCurrentDirectory( LPCTSTR (SystemDir )))
							{
								prmdier(Errs); continue;
							}
							prmdi(s1); continue;
						}
						///////////////////////////////////////////
						if(s1=="PCD")
						{char bufp[1000];

						GetCurrentDirectory(1000, &bufp[0]);  // найти текущую директорию
						s2=(char*)bufp;
						s2=s1+" # "+s2;

						prmdi(s2); continue;
						}
						/////////////////////////////////////////////////////////////
						if(s1=="KILL")
						{
							if(s2.IsEmpty())
							{
								prmdier(Errs); continue;
							}
							s3=s2;s3.MakeUpper();
							if(s3=="ALL")
							{
								KillAll(); continue;
							}
							else

							{prmdi(direct);KillRom(s2); continue;}
						}
						/////////////////////////////////////////////////
						if(s1=="JUMP")
						{
							if(s3!="")
							{
								prmdier(Errs); continue;
							}
							if(s2.IsEmpty())
							{
								prmdier(Errs); continue;
							}
							if(fjmp(s2,0))
							{
								prmdier("# команда не выполнена 3");
								continue;
							}
							OnDisplay();	// In windows Display registers and memory
							OnDisLoc();	 continue;
						}
						////////////////////////////////////
						/*	if(s1=="GETADR")
						{
						if(s3!="")
						{
						prmdier(Errs); continue;
						}
						if(s2.Find('/')==s2.Find('\\'))
						{
						if(AdrFromIdent( s2, M_adr, Me_im))
						{
						prmdier(Errs);
						prmdier("# невозможно определить адрес");
						continue;
						}
						ss.Format("%08X",M_adr);
						direct="GetAdr  "+Me_im;
						prmdi(direct);
						ss="# Адрес="+ss;
						prmdi(ss);
						gruppa[0]=M_adr;
						continue;
						}
						if( NomToAdr( s2, bpadr))	
						{
						prmdier(Errs);
						prmdier("# невозможно определить адрес");
						continue;
						}
						ss.Format("%08X",bpadr);
						gruppa[0]=bpadr;
						prmdi(direct);
						ss="# Адрес="+ss;
						prmdi(ss);
						continue;
						}
						*/
						////////////////////////////////////
						if(s1=="GETADR")
						{
							if(s3!="")
							{
								prmdier(Errs); continue;
							}
							OnPrintForGetadr(s2,s2);
							continue;
						}
						///////////////////////////////////////////////////////////
						////////////////////////////////////
						if(s1=="BREAK")
						{
							if(s3!="")
							{
								prmdier(Errs); continue;
							}
							if(s2.GetAt(0)=='*')
							{
								AddBreak(0,"",s2);	// добавление новой breakpoint
								continue;
							}
							if(s2.Find('/')==s2.Find('\\'))
							{
								if(AdrFromIdent( s2, M_adr, Me_im))
								{
									prmdier(Errs);
									prmdier("# невозможно определить адрес");
									continue;
								}
								ss.Format("*%08X",M_adr);
								direct="break  "+Me_im;
								AddBreak(0,Me_im,ss);	// добавление новой breakpoint
								continue;
							}
							if( NomToAdr( s2, bpadr))	
							{
								prmdier(Errs);
								prmdier("# невозможно определить адрес");
								continue;
							}
							ss.Format("*%08X",bpadr);
							AddBreak(0,s2,ss);	// добавление новой breakpoint
							::SendMessage(m_W,WM_MDI188,0,0);
							continue;
						}
						///////////////////////////////////////////////////////////
						if(s1=="TBREAK")
						{
							if(s3!="")
							{
								prmdier(Errs); continue;
							}
							if(s2.GetAt(0)=='*')
							{
								AddBreak(1,"",s2);	// добавление новой breakpoint
								continue;
							}
							if(s2.Find('/')==s2.Find('\\'))
							{
								if(AdrFromIdent( s2, M_adr, Me_im))
								{
									prmdier(Errs);
									prmdier("# невозможно определить адрес");
									continue;
								}
								ss.Format("*%08X",M_adr);
								direct="tbreak  "+Me_im;
								AddBreak(1,Me_im,ss);	// добавление новой breakpoint
								continue;
							}

							if( NomToAdr( s2, bpadr))		//BpAdr(s2,&bpadr))
							{
								prmdier(Errs);
								prmdier("# невозможно определить адрес");
								continue;
							}
							ss.Format("*%08X",bpadr);
							AddBreak(1,s2,ss);	// добавление новой breakpoint
							::SendMessage(m_W,WM_MDI188,0,0);
							continue;
						}
						/////////////////////////////////////////////////////////
						if(s1=="DELETE")
						{
							if(s2.IsEmpty()) 
							{
								DelAll(); continue;
							}
							DelBreak(s2);	// delete breakpoint


							continue;
						}
						/////////////////////////////////////////////////
						if(s1=="INFO")
						{
							s2.MakeUpper();

							if(s2=="LOCALS") 
							{

								//			fLocInRes();
								continue;
							}
							else
								VivRegs(s2,s3);
							continue;
						}
						////////////////////////////////////////////////
						if(s1=="STEPI")
						{
							fstepi();
							OnDisplay();OnDisLoc();	// In windows Display registers and memory
							continue;
						}
						////////////////////////////////////////////////
						if(s1=="NEXTI")
						{
							fnexti();
							OnDisplay();OnDisLoc();	// In windows Display registers and memory
							continue;
						}

						////////////////////////////////////////////////
						////////////////////////////////////////////////
						if(s1=="STEP")
						{
							fstep();
							OnDisplay();OnDisLoc();	// In windows Display registers and memory
							continue;
						}

						////////////////////////////////////////////////
						////////////////////////////////////////////////
						if(s1=="NEXT")
						{
							fnext();
							OnDisplay();OnDisLoc();	// In windows Display registers and memory
							continue;
						}

						////////////////////////////////////////////////
						if((s1=="CONTINUE") || (s1=="CONTIN"))
						{
							fcontin();
							OnDisplay();	OnDisLoc();// In windows Display registers and memory
							continue;
						}
						////////////////////////////////////////////////
						if ((s1=="DISASSEMBLE") || (s1=="DIS"))
						{
							OnDis(s2,s3);
							continue;
						}
						///////////////////////////////////
						/*
						if(s1=="PAUSE")
						{
						::MessageBox(NULL,"Для продолжения нажми кнопку ОК или клавишу Enter","Приостанов" , 
						MB_OK|MB_ICONINFORMATION);
						continue;
						}
						*/

						if(s1=="DUMP")
						{

							if(s3=="") {prmdier(Errs); continue;}
							if(s2=="") {prmdier(Errs); continue;}
							if(s2.GetAt(0)!='/') {prmdier(Errs); continue;}

							if(OnDump(s2,s3))
							{
								prmdier("# команда не выполнена 4");
							}
							continue;
						}
						//////////////////////////////////////////////////////////

						if(s1=="COMMAND")
						{
							OnSou(s2);
							continue;
						}
						//////////////////////////////////
						if(s1=="RESET")
						{
							union {
								UINT w;
								UCHAR ch[4];
							}buf;
							s2.MakeLower();
							if(s2=="")
							{
								buf.w=0x025;
								CHECK_PKO(Pko(WREG,
									OU,	
									RReset,
									1,	
									&buf.ch[0]
								), 1);
								prmdi("Reset");
								continue;
							}
							buf.w=0x2A;
							if(s2.Find("f")!=(-1))
							{

								buf.w=buf.w&0x33;buf.w=buf.w|0x4;
							}
							if(s2.Find("p")!=(-1))
							{

								buf.w=buf.w&0x3C;buf.w=buf.w|0x1;
							}

							if(buf.w!=0x2A)
							{
								CHECK_PKO(Pko(WREG,
									OU,	
									RReset,
									1,	
									&buf.ch[0]
								), 1);
								prmdi("Reset");
								continue;
							}
							continue;
						}
						/////////////////////////////////
						if(s1=="STARTROM")
						{
							union {
								UINT w;
								UCHAR ch[4];
							}buf;
							buf.w=0x0000000;
							CHECK_PKO(Pko(WREG,
								OU,	
								7,
								4,	
								&buf.ch[0]
							), 4);
							prmdi("StartRom");
							continue;
						}
						//////////////////////////////////
						/////////////////////////////////
						if(s1=="STARTRAM")
						{
							union {
								UINT w;
								UCHAR ch[4];
							}buf;
							buf.w=0x0000004;
							CHECK_PKO(Pko(WREG,
								OU,	
								7,
								4,	
								&buf.ch[0]
							), 4);
							prmdi("StartRam");
							continue;
						}
						//////////////////////////////////
						if(s1=="STOP")
						{
							union {
								UINT w;
								UCHAR ch[4];
							}buf;
							s2.MakeLower();
							if(s2=="")
							{
								buf.w=0x00800044;
								CHECK_PKO(Pko(WREG,
									OU,	
									RAcCh,
									1,	
									&buf.ch[0]
								), 1);
								prmdi("Stop");
								continue;
							}
							buf.w=0x00800088;
							if(s2.Find("t")!=(-1))
							{
								//останов времени
								buf.w=buf.w&0x008000C0;
								buf.w=buf.w|0x4;
							}

							if(s2.Find("p")!=(-1))
							{
								//останов CPU
								//buf.w=buf.w&0x0080000C;buf.w=buf.w|0x40;
								buf.w=buf.w&0x0080004C;
								buf.w=buf.w|0x40;//&&&&
							}

							if(buf.w!=0x00800088)
							{
								CHECK_PKO(Pko(WREG,
									OU,	
									RAcCh,
									1,	
									&buf.ch[0]
								), 1);
								prmdi(direct);
								continue;
							}
							continue;
						}
						//////////////////////////////////
						if(s1=="GO")
						{
							union {
								UINT w;
								UCHAR ch[4];
							}buf;

							s2.MakeLower();

							if(s2=="")
							{
								buf.w=0x00800000;

								CHECK_PKO(Pko(WREG,
									OU,	
									RAcCh,
									1,	
									&buf.ch[0]
								), 1);

								prmdi(direct);
								continue;
							}

							buf.w=0x00800088;

							if(s2.Find("t")!=(-1))
							{
								//buf.w=buf.w&0x008000C0;buf.w=buf.w|0x0;		
								buf.w=buf.w&0x0080000C4;
								//			buf.w=buf.w|0x0;//???
							}

							if(s2.Find("p")!=(-1))
							{
								///buf.w=buf.w&0x0080000C;buf.w=buf.w|0x00;		
								buf.w=buf.w&0x0080004C;
								//			buf.w=buf.w|0x00;//???
							}

							if(buf.w!=0x00800088)
							{
								CHECK_PKO(Pko(WREG,
									OU,	
									RAcCh,
									1,	
									&buf.ch[0]
								), 1);

								prmdi(direct);
								continue;
							}

							continue;
						}
						/////////////////////////////////
						//////////////////////////////////
						/*
						if(s1=="TYPE")
						{

						if(s2=="") 
						{prmdier(Errs); continue;}
						OnTypeT(s2); continue;
						}
						*/
						//////////////////////////////////
						if(s1=="PRINT")
						{

							if(s2=="") 
							{prmdier(Errs); continue;}
							OnPrintR(s2,s2); continue;
						}
						if(s1=="WRITE")
						{

							if(s3=="") {prmdier(Errs); continue;}
							if(s2=="") {prmdier(Errs); continue;}
							if(s2.GetAt(0)!='/') {prmdier(Errs); continue;}

							if(OnWrite(s2,s3))
							{
								prmdier("# команда не выполнена 5");
							}
							Sleep(46);
							OnDisplay();	// In windows Display registers and memory
							continue;
						}
						//////////////////////////////////////////////
						//	#include "Add_to_Thdeb.cpp"

						prmdier(Errs);bib(); continue;
				}
			}
		}
		catch(const SerialError& e)
		{
			prmdier("# Исключительная ситуация при валидации обменов по ПКО");
			prmdier(e.what());
            globError = TRUE;
            jarus = 1;
            SetEvent(kDirective);
		};
		ExitThread(TRUE);
	}
/////////////////////////////////////////////////////////
//обработка SET *////////////////////////////
int fSet(CString str)
{
		CString str1,str2,name,base_name,base_path,otl;
		UINT adr,dat=0,a;
		int i,j;
		union {
			UCHAR ch[8];
			UINT d1[2];
			UINT dat;
			double ddat;
			float datf;
		}dat1={0};
		UCHAR tip=0;
		

		if(str.IsEmpty())
	{
	prmdier(Errs); return(1);
	}

	i=str.Find('=');
	if(i==(-1))
	{	prmdier(Errs); return(1);	}
	str.SetAt(i,' ');
	str1=str.Left(i);str2=str.Mid(i+1);
	str1.TrimLeft();str1.TrimRight();
	str2.TrimLeft();str2.TrimRight();
	if(str2=="")
	{	prmdier(Errs); return(1);	}

	char ch=str2.GetAt(0); 
	if((!isdigit(ch))&&(ch!='f')&&(ch!='g')&&(ch!='-')&&(ch!='+')
		&&(ch!='c')&&(ch!='h')&&(ch!='w') )

	{
	prmdier(Errs); return(1);	}
	UINT air_tip;
	air_tip=GetAir(str2);
	if((ch=='c')||(ch=='h')||(ch=='w')||(ch=='f'))
	{
		str2.SetAt(0,' ');str2.TrimLeft();
	}
	char ch1=str2.GetAt(0); 

	if((str1.GetAt(0)=='*')||(str1.GetAt(0)=='$'))
	{
	
	if(!isdigit(ch1)&&(ch1!='-')&&(ch1!='+'))
	{
		prmdier(Errs);
		prmdier("# Можно записывать только слово");
		return 1;
	}
	
	
	if(isdigit(ch)||(ch=='-')||(ch=='+'))
	{
	dat=(UINT)fpere(str2);tip=0;
	}
	if(ch=='f')
	{
		dat1.datf=(float)atof(str2);tip='f';
	}
	if(ch=='g')
	{
		str2.SetAt(0,' ');str2.TrimLeft();

		dat1.ddat=dfpere(str2);tip='g';
	}

	if(str1.GetAt(0)=='*')
	{
	str1.SetAt(0,' ');str1.TrimLeft();str1.TrimRight();
	str1="0x"+str1; 
	adr=(UINT)fpere(str1);
	prmdi(direct);	
			if(!tip)
		{
	i=WdatAdr(adr,dat);
		}
		if(tip=='g')
		{
	i=WdatAdr(adr,dat1.d1[0]);
	i+=WdatAdr(adr+4,dat1.d1[1]);
		}
		if(tip=='f')
		{
		CHECK_PKO(Pko(WMEMP,
		OU,
		 adr,	
		4,	
		&dat1.ch[0]
		), 4);

		}

	return(i);
	}
	else
	{
		//////////////////////////// set $

		if(((str1.GetAt(1)=='f')&&(str1.GetAt(2)!='p')) ||
			((str1.GetAt(1)=='c')&&(str1.GetAt(2)=='s')))
		{
			for(j=0;j<33;j++)
			{
				if(str1==name_fregs[j]) break;
			}
			if(j==33)
	{	prmdier(Errs); return(1);	}

	adr=(j*4) +adr_mail + adr_fregs;
	 dat=(UINT)fpere(str2);
	prmdi(direct);
				if(!tip)
		{
	i=WdatAdr(adr,dat);
		}
		if(tip=='g')
		{
	i=WdatAdr(adr,dat1.d1[0]);
	i+=WdatAdr(adr+4,dat1.d1[1]);
		}
		if(tip=='f')
		{
	i=WdatAdr(adr,dat1.dat);
		}
	return(i);
		}
		CString lo,lo1;
	lo1=str1; lo1.MakeLower();
		for(j=0;j<38;j++)
			{
			lo=name_regs[j]; lo.MakeLower();
				if(lo1==lo)	//name_regs[j])
				{
					prtab=0; break;
				}
			}
			if(j==38)
			{
				for(j=0;j<38;j++)
			{
			lo=name_regs_st[j]; lo.MakeLower();
				if(lo1==lo)	//name_regs_st[j])
				{
					prtab=1; break;
				}
			}
			if(j==38) {	prmdier(Errs); return(1);	}


			}
	adr=(j*4) +adr_mail + adr_regs;
	 dat=(UINT)fpere(str2);
	prmdi(direct);	
			if(!tip)
		{
	i=WdatAdr(adr,dat);
		}
		if(tip=='g')
		{
	i=WdatAdr(adr,dat1.d1[0]);
	i+=WdatAdr(adr+4,dat1.d1[1]);
		}
		if(tip=='f')
		{
	i=WdatAdr(adr,dat1.dat);
		}
	return(i);
	}
	}
	else
	{
	CString s,progr_name,otl;
	char *p2;
	Srom *p1;

	p1=lrom;
	s=str1;
	int in=s.ReverseFind(':');
	if(in==(-1)) {name=s;base_name=s;progr_name="";}
	else 
	{
		progr_name=s.Left(in+1);
		base_name=s;
		for(int j=0;j<=in;j++)
		{
		base_name.SetAt(j,' ');
		}
	base_name.TrimRight(); base_name.TrimLeft();
	}
	name=base_name;
	in=base_name.FindOneOf(".[");
	if(in==(-1)) base_name=name;
	else  
	base_name=base_name.Left(in);
	progr_name=progr_name+base_name;
		if(str.Find('/')==str.Find('\\'))	//т.е. нет
		{
			if(AdrFromIdent( progr_name, M_adr, Me_im))
			{
			prmdier(Errs);
			prmdier("# невозможно определить адрес");
			return(1);
			}
			direct="set "+Me_im+"="+str2;
			in=direct.ReverseFind(':');
			direct=direct.Left(in+1)+name+"="+str2;
	a=	M_adr;
		}
		else
		{
	UCHAR ch=name.GetAt(0);
	if(isdigit(ch))

	{prmdier(Errs); return(1);}



	if(NomToAdr( progr_name, a)) 
	{prmdier(Errs); return(1);}
		}
	prmdi(direct);
	p2=(char*)name.GetBuffer(250);name.ReleaseBuffer(-1);
	p1=p1+mul_ind[0];
	OnTypeSet(a,p1,p2,str2,air_tip);
	return(0);


}

}

/////////

int WdatAdr(UINT adr, UINT dat)
{
	CString adrs,dats;
	int i;
	union
	{
		UINT dat;
		UCHAR c[4];
	}d;
	UINT contact=0;
	if(!((0xA0000000<=adr)&&(0xBFFFFFFF>=adr))) 
	{
	i= Pko(RMEMP,
		OU,	
		 adr_mail+adr_contact,
		4,
		&d.c[0]
		);
	contact=d.dat;
	}

	d.dat=dat;

	i= Pko(WMEMP,
		OU,	
		 adr,
		4,	
		&d.c[0]
		);
	if(i)
	{
		prmdier("# Команда не выполнена 6");
		return(1);
	}
	if(!((0xA0000000<=adr)&&(0xBFFFFFFF>=adr)))
	{
	for(;;)
	{
		Sleep(2);
			i= Pko(RMEMP,
		OU,
		 adr_mail+adr_contact,
		4,	
		&d.c[0]	//	указатель на буфер обмена
		);
			if(d.dat!=0xD000CACE)
				break;
	}
	Sleep(3);
	for(i=0;i<200;i++)
	{
		Sleep(2);
			i= Pko(RMEMP,
		OU,
		 adr_mail+adr_contact,
		4,
		&d.c[0]
		);

			if(d.dat==0x1234)
				break;
	}

	if(i>190)
	{
		prmdier("# Ошибка инвалидизации");
	return 1;
	}
	Sleep(5);
	d.dat=contact;
				i= Pko(WMEMPS,
		OU,
		 adr_mail+adr_contact,
		4,	
		&d.c[0]
		);
	}
	return(0);	
}

///////////////////////////////////////////////////////////////
//чтение по адресу
	int fx(CString pars, CString adrs)
{
		CString str1,str2;
		UINT adr=0,par=0;

		if((pars.IsEmpty())&&(!adrs.IsEmpty()))//
		{

			par=uu; //
			nn=uu;//

			if(adrs.GetAt(0)=='*')//
			{
				adrs.SetAt(0,' '); adrs.TrimLeft();//
			}

			adrs="0x"+adrs;//
			adr=fpere(adrs);//

			prmdi(direct);//

			ADRB=adr+par;//
		}

		if((pars.IsEmpty())&&(adrs.IsEmpty()))
		{
			par=uu;  //par=4;	// 4 байта
			nn=uu;//
			adr=ADRB; ADRB=adr+par;
			prmdi(direct);
		}
		
		if((!pars.IsEmpty())&&(!adrs.IsEmpty()))
		{
			if(adrs.GetAt(0)=='*')
			{
				adrs.SetAt(0,' '); adrs.TrimLeft();
			}

			adrs="0x"+adrs;
			adr=fpere(adrs);


			if(pars.GetAt(0)!='/')
			{
				prmdier(Errs); return(1);
			}

			format(pars);
			par=kolvo(pars);//

			prmdi(direct);

			if(par>128)
			{
			par=128;
			prmdier("# Разрешен вывод не более 32-х ячеек");
			}
	
			ADRB=adr+par;

		}

		if((!pars.IsEmpty())&&(adrs.IsEmpty()))
		{
			format(pars);
			par=kolvo(pars);//

			if(par>128)
				{
				par=128;
				prmdier("# Разрешен вывод не более 32-х ячеек");
				}

			adr=ADRB;
			ADRB=par+ADRB;
		}
////////////////////////////////////////////////////////////////
		//////////////////////////
		if(!pars.IsEmpty())
		{
			format(pars);//

		}
		int a=RDatAdr(par,adr);
			return(a);
}
///////////////////////////////////////////////////////////////////
UCHAR bufPrn[1000];
///////////////////////////////////////////////////////////////////
//// Чтение по адресу, n - кол-во байт (2*n+1 символов)
int ReadPrint(UINT n, UINT adr)
{
	CString adrs,ns,str1,s,otl;
	int i;
	i= Pko(RMEMP,
		OU,	
		adr,
		(int)n,	
		&bufPrn[0]	
		);
	if(i)
	{
	prmdier("# Команда не выполнена 7");
	return(2);
	}
	return(0);
}
	 
///////////////////////////////////////////////
//// Чтение по адресу, n - кол-во байт
int RDatAdr(UINT n, UINT adr)
{
	CString adrs,ns,str1,otl;
	int kp,k,i,j;
	UINT icod,iadr;
	char* pch;
	kp=2*n+1;
	i= Pko(RMEMP,
		OU,	
		 adr,
		(int)n,	
		 &bufprPKO[0]	
		);
	if(i)
	{
		prmdier("# Команда не выполнена 8");
		return(1);
	}
	OnDataForKl(n);	//n чисел в gruppa
		/// перевод в bufpr[]
	Inbufpr(n);
///////////////////////////////////////////
	iadr=adr;

	perevod(iadr,n);


	if(FORMAT=='I')
	{
		for(i=1;i<kp;)
		{
		
		out.Format("# %08X: ",iadr);
		out1="11111111";
		for(j=i+7,k=0;j>=i;k++,j--)
			out1.SetAt(k,bufpr[j]);
		out=out+out1+"\t";	out1="0X"+out1;
		icod=fpere(out1);

		if(prtab) pch=Disass((unsigned long int)icod,(unsigned long int)iadr,0);
	else pch=Disass((unsigned long int)icod,(unsigned long int)iadr,1);
	str1=(const unsigned  char*)pch;
		out+=str1;
		prmdi(out);


		 i=i+8; iadr+=4;
		}
		

	}
	return(0);
}
///////////////////////////////////////////
//////// переход по адресу adrs
int fjmp(CString adrs,int pr)	// pr=0 - JMP, CONTIN
								// pr=1 stepi, nexti, step, next 
{
		UINT adrp,lp;
	CString str,str1,prin,otl;
	char* pch;
	UCHAR last;
	UINT adr,a;

	prin="# ";
	if(adrs.GetAt(0)!='*')
	{
		if(adrs.Find('/')==adrs.Find('\\'))
		{
			if(AdrFromIdent( adrs, M_adr, Me_im))
			{
			prmdier(Errs);
			prmdier("# невозможно определить адрес");
			return(1);
			}
			direct="jump  "+Me_im;
		adr=M_adr;
		}
		else
		{
			if( NomToAdr( adrs, adr))		//BpAdr(s2,&bpadr))
			{
				prmdier(Errs);
				prmdier("# невозможно определить адрес");
				return(1);
			}
		}
	}
	// было *число
	else
	{
	adrs.SetAt(0,' '); adrs.TrimLeft();
	out="0x"+adrs;
	adr=fpere(out);
	}

	if(adr&3)
	{
		prmdier(Errs); return(1);
	}
	if(!pr)	prmdi(direct);
///////////////////////////////////////////////
	/// установим breakpoints
		if(!pr)
	BreakIn(adr);
	///////////////////////////////////////////

	if(WdatAdr(adr_mail+adr_pc,adr)) return(1);
	if(WdatAdr(adr_mail+adr_contact,mk_gop)) return(1);	
	//////// бесконечный цикл ожидания
	NoWait=0;
	for(;;)
   {
	while(!NoWait)
	{
		 Sleep(8);
		if(!Zapros()) break;
	}
	if(NoWait)
	{
		prmdi("# останов операторский");
	
	NoWait=0;
	break;
	}
	//////////////////////////////////////////////////////
		UINT contact=ReadWord(adr_mail + adr_contact);
		if(err_com) return(1);
	if(contact!=mk_print)	break;
	if(contact==mk_print)	// печать
	{
		adrp=ReadWord(adr_mail + adr_maila);
	lp=ReadWord(adr_mail + adr_maill);
	if((lp!=0)&&(lp<700))	//&&(lp!=1))
	{
	ReadPrint(lp,adrp);
	InChar(lp);		// формирование строки в bufchar[]

	last=last_char;
	
	pch=(char*)(&bufchar[0]);	str1=(const unsigned  char*)pch;
	if(last=='\n')
	{
		str1="# "+ str1;j_buf=0;
	str1.Replace("\n#","#");
	str1.Replace("#","\n#");

	prsoob(str1);Sleep(1);
	}
	}

	if(lp>=700)
	{
		otl.Format("# Недопустимо большой заказ символов для печати: 0x%X",lp);
		prmdier(otl);
	}
	}
	CHECK_MEMOP(WdatAdr(adr_mail+adr_contact,mk_gop));	// продолжим
	
	}
	/// уберем breakpoints
	if(!pr)
	{	
		BreakOff();
	///////////////////////////////////////////
	
	AnalBreak();

	}
	else
	{
		if(j_buf)
		{
				pch=(char*)(&bufchar[0]);	str1=(const unsigned  char*)pch;
				str1="# "+str1; prmdi(str1); j_buf=0;
		}
			UINT cause=ReadWord(adr_mail + adr_cause);
		if(err_com) return(1);
			if((cause & 0174)!=044)
		{
			a=cause; a=a & 0174; a=a>>2;
			str.Format("#  ExcCod=0x%02X",a);
			if(a<=12) str=str+" - "+NameExcCode[a];
			prmdier(str);
			return(1);
		}
	}


	return(0);
}
///////////////////////////////////////
void InChar(UINT lp)
{
	UINT i,j,j1;
	UCHAR b;
	CString s,otl;
	last_char=0;
	for(i=0,j1=j_buf,j=0;j<lp;j++,i++)

	{
	b=bufPrn[i];
		if(!b) break;
		if(b!='\n')	{	bufchar[j1]=b; j1++;continue ;}
		if(b=='\n')
		{
			last_char='\n';
			if((j!=0)&&(bufchar[j1-1]=='\r'))
			{	bufchar[j1]=b; j1++; }
		else
		{
//			bufchar[j1]='\r';bufchar[j1+1]='\n'; j1+=2;
		}
			if(j<(lp-2))
			{
			bufchar[j1]='#';
			j1++;
			}
		}
	}
	if(j1>200)
	{
//	bufchar[j1]='\r';bufchar[j1+1]='\n'; 
	j1+=2;last_char='\n';
	}
	bufchar[j1]=0;
	j_buf=j1;
}
		
//////////////////////////////////////////////////////////		
// Новая точка останова 0-bp, 1-tb
int AddBreak(int prbp, CString s, CString str)
{
	UINT adr;
	int i,is;
	CString sa;

	sa=str;

	sa.SetAt(0,' '); sa.TrimLeft(); sa="0X"+sa;
	adr=fpere(sa);
	if(!adr)
	{
		prmdier(Errs); return(1);
	}
	prmdi(direct);
	
	is=(-1);
	for(i=0;i<1000;i++)
	{
		if(((m_bp[i].pr)!=0)&&((m_bp[i].adr)==adr)) break;
		if((m_bp[i].pr==0)&&(is==(-1))) is=i;
	}
	if(m_bp[i].adr==adr)
	{
		out.Format("# повтор точки: адрес=%08X",adr);
		prmdier(out);
		return(1);
	}
	if(s.IsEmpty()) m_bp[is].pr=0; 
	else
	{
		m_bp[is].pr=4;
		ms_bp[is]=s;
	}
	if(prbp) m_bp[is].pr=m_bp[is].pr+2;
	else m_bp[is].pr=m_bp[is].pr+1;
	m_bp[is].adr=adr;
	m_bp[is].count=0;
	strForBr=s;


	if(pBp)		::SendMessage(hBp,WM_MDI2,is,0);
	return(0);
}
//////////////////////////////////////////
// чтение одного слова
UINT ReadWord(UINT adr)
{
	CString adrs;
	int i,kp;
	kp=9;
		union
	{
		UINT dat;
		UCHAR c[4];
	}d;

	i= Pko(RMEMP,
		OU,
		 adr,
		4,	
		&d.c[0]	
		);
	if(i)
	{
		prmdier("# Команда не выполнена 9");
		return(0);
	}
	return(d.dat);

}
///////////////////////////////
// Удаление всех точек останова
int DelAll(void)
{
		CString sa;

	prmdi(direct);
							strForDel="";

		for(int i=0;i<1000;i++)
		{
			if(m_bp[i].pr&4) sa=ms_bp[i];else sa="";
			if((sa.Find('/')!=(-1))||(sa.Find('\\')!=(-1)))
			{
					strForDel=sa;
	::SendMessage( m_W,WM_MDI38,0,0);
			}

		
			m_bp[i].pr=0;
		}
	if(pBp)		::SendMessage(hBp,WM_MDI3,0,0);
		return(0);
}
/////////////////////////////////////////////
// Удаление точки останова
/////////////////////////////////////////////
// Удаление точки останова
int DelBreak(CString str)
{
	UINT adr;
	int i;
	CString sa,ss;
	strForDel="";

	sa=str;ss=str;

	prmdi(direct);
	////////////////////////////////////////
		if((sa.Find('/')==(-1))&&(sa.Find('\\')==(-1))&&(sa.GetAt(0)!='*'))
		{
			if(AdrFromIdent( sa, M_adr, Me_im))
			{
			prmdier(Errs);
			prmdier("# невозможно определить адрес");
			return 1;
			}
	ss.Format("*%08X",M_adr);
		}
	else
	{
		if(sa.GetAt(0)!='*')
	{
						strForDel=str;
	::SendMessage( m_W,WM_MDI38,0,0);
		if( NomToAdr( sa, bpadr))	
	{
		prmdier(Errs);
		prmdier("# невозможно определить адрес");
	return 1;
	}
	ss.Format("*%08X",bpadr);

	/////////////////////////////////////////
	}
}
	sa=ss;
		if(ss.GetAt(0)=='*')
		{
	
	sa.SetAt(0,' '); sa.TrimLeft(); sa="0X"+sa;
	adr=fpere(sa);
	for(i=0;i<1000;i++)
	{
		if(((m_bp[i].pr)!=0)&&((m_bp[i].adr)==adr)) 
		{
			m_bp[i].pr=0; break;
		}
	}
		}
		else
		{
	for(i=0;i<1000;i++)
	{
		if(((m_bp[i].pr)!=0)&&((ms_bp[i])==str)) 
		{
			m_bp[i].pr=0; break;
		}
	}
		}

		if(pBp)		::SendMessage(hBp,WM_MDI3,0,0);

		return(0);
}

////////////////////////////////////////////////
// Заносит все точки останова 
int BreakIn(UINT )
{
	for(int i=0;i<1000;i++)
	{
		if((m_bp[i].pr==0)) //|| (m_bp[i].adr==adr) ||
			continue;
	m_bp[i].save=ReadWord(m_bp[i].adr);
		CHECK_MEMOP(WdatAdr(m_bp[i].adr,K_BREAK));
	}
	return(0);
}
//////////////////////////////////////////////////////////
//// Уничтожает все точки останова 
int BreakOff(void)
{
	for(int i=0;i<1000;i++)
	{
		if(m_bp[i].pr==0)  continue;
		CHECK_MEMOP(WdatAdr(m_bp[i].adr,m_bp[i].save));
	}
	return(0);
}
/////////////////////////////////////////////////
//////Запрос целевой машине.
///если 0 это MesDir
/// 1 это СПО         
int Zapros(void)
{
	int i;
	union
	{
		UINT dat;
		UCHAR c[4];
	}d;

	if(temp_ex) ExitThread(TRUE);
	i= Pko(RMEMP,
		OU,	
		adr_mail+adr_contact,	
		4,	
		&d.c[0]	
		);
	if(i)
	{
	prmdier("# Команда не выполнена 10");
	return(2);
	}

	if((d.dat==0x1234)||((d.dat&0xFFFF0000)==0xBAD0000)/*||(d.dat==0x4321)*/||(d.dat==0xD000FFFF))
		
		return(0);

	return(1);
  }	
/////////////////////////////////////////////////
int 	OnDis(CString kol,CString f)
{
	CString ad,k;
	UINT adr;

	if(NomToAdr( f,adr))
	{
		prmdier("# невозможно определить адрес");
		return(1);
	}
	ad.Format("%08X",adr);
	k="/" + kol +"i";
	fx(k,ad);
	return(0);
}
/////////////////////////////////////////////////
int OnSou(CString str)
{
	prmdi(direct);
	imakom=str;
		::CreateThread(NULL,
		0,(LPTHREAD_START_ROUTINE)intkom,&Globkolp_k,0,&Treadidp_k);
		Sleep(100);
		prT=1;
		return(0);
}
/////////////////////////////////////////////////////////////////////
int		OnPrintR(CString s2,CString s3)
{
	UINT a;
	CString s,name,progr_name,base_name,otl;
	char *p2;
	Srom *p1;

	p1=lrom;
	s=s3;
	int in=s.ReverseFind(':');
	if(in==(-1)) {name=s;base_name=s;progr_name="";}
	else 
	{
		progr_name=s.Left(in+1);
		base_name=s;
		for(int j=0;j<=in;j++)
		{
		base_name.SetAt(j,' ');
		}
	base_name.TrimRight(); base_name.TrimLeft();
	}
	name=base_name;
	in=base_name.FindOneOf(".[");
	if(in==(-1)) base_name=name;
	else  
	base_name=base_name.Left(in);
	progr_name=progr_name+base_name;
		if(s2.Find('/')==s2.Find('\\'))	//т.е. нет
		{
			if(AdrFromIdent( progr_name, M_adr, Me_im))
			{
			prmdier(Errs);
			prmdier("# невозможно определить адрес");
			return(1);
			}
			direct="print "+Me_im;
			in=direct.ReverseFind(':');
			direct=direct.Left(in+1)+name;
	a=	M_adr;
		}
		else
		{
	UCHAR ch=name.GetAt(0);
	if(isdigit(ch))

	{prmdier(Errs); return(1);}



	if(NomToAdr( progr_name, a)) 
	{prmdier(Errs); return(1);}
		}
	prmdi(direct);
	p2=(char*)name.GetBuffer(250);name.ReleaseBuffer(-1);
	p1=p1+mul_ind[0];
	OnType(a,p1,p2);
	return(0);
}

	/////////////////////////////////////////////////////////////////
void	OnDisplay(void)	// In windows Display registers and memory
{
	if(pDr)
			::SendMessage(hDr,WM_MDI8,1,0);
	if(pDglob)
			::SendMessage(hDg,WM_MDI10,1,0);
		if(pMem)
			::SendMessage(hDmem,WM_MDI101,1,0);

}
///////////////////////////////////////////////////////////////////
void	OnDisLoc(void)	// In windows Display locals
{
	UINT adr;
	if(pDl==NULL) return;
		 adr=ReadWord(adr_mail + adr_pc);
	if(pDl)
			::SendMessage(hDl,WM_MDI18,adr,0);
}
///////////////////////////////////////////////////////////////////
//запись файла в ОЗУ целевой машины, s3-файл, s2-параметры:
// \<adr>[,<offset>[,<col>]] adr,offset- шестнадцатеричные,
// col-любое
int OnWrite(CString s2,CString s3)
{
	LONG offset;
	DWORD len=0,lenf;
	UINT adr=0;
	CFile file;
	CString str1,otl;
	int in,i;

	if(!file.Open(s3,
		CFile::modeRead|CFile::typeBinary, NULL))
	{
		out1.Format("# Ошибка открытия файла %s",s3);
		prmdier(out1);
		  return(1);
	}
		lenf=file.GetLength();
	adr=0;  offset=0;
	s2.SetAt(0,' '); s2.TrimLeft();
	in=s2.Find(',');
	if(in==(-1))
	{
		str1=s2; s2="";
		str1="0X"+str1;
		adr=fpere(str1);
	len=file.GetLength();
	}
	if(in!=(-1))
	{
		str1=s2.Left(in);
		str1="0X"+str1;
		adr=fpere(str1);
		for(i=0;i<=in;i++) s2.SetAt(i,' ');
		s2.TrimLeft();
		len=file.GetLength();
	}
	if(s2!="")
	{
		in=s2.Find(',');
		if(in==(-1))
		{
			str1=s2;
			s2=""; str1="0X"+str1;
			offset=(LONG)fpere(str1); len=lenf-offset;
		}
		if(in!=(-1))
		{
			str1=s2.Left(in);
			str1="0X"+str1; offset=fpere(str1);
			for(i=0;i<=in;i++) s2.SetAt(i,' ');
			s2.TrimLeft();
			len=lenf-offset;
		}
	}
	if(s2!="")
	{
		len=fpere(s2);
		if((lenf-offset)<len) len=lenf-offset;
	}
	/////// чтение и запись

	file.Seek(offset, CFile::begin);
	UINT lt=len;
	if((int)len<=0)
	{
		prmdier("# ошибка в параметрах"); return(1);
	}
	prmdi(direct);
	for(;lt!=0;)
	{
		if(lt>512) { len=512; lt=lt-512;}
		else { len=lt; lt=0;}
		file.Read(bufch,len);
		
//	int	b=WBufCom(adr,len,bufch);
//------------------------------------------------------------07.04.06
		UINT adrf=PtoF(adr);
	int	b=WBufComFa26(adrf,len,bufch);
//------------------------------------------------------------
		if(b)
		{
		file.Close(); return(1);
	
		}
	adr=adr+len;
	}
		file.Close(); return(0);
}
/////////////////////////////////////////////////////////////////
int fLocInRes(void)
{
	prmdi(direct);
		UINT epc=ReadWord(adr_mail + adr_pc);
	int a=LocalsInResult(epc);	//(0xbc0038dc); //(epc);
	if(a)
	{
		prmdier("# Ошибка при поиске параметров");
	}
	return(0);
}
///////////////////////////////////////////////////////////////////
//запись части ОЗУ целевой машины  в бинарный файл, s3-файл, s2-параметры:
// \<adr1>,<adr2> adr1,adr2- шестнадцатеричный,
// 
int OnDump(CString s2,CString s3)
{
	DWORD len=0;
	UINT adr=0,adr2=0,kol,adrf;
	CFile file;
	CString str1,otl;
	int in,i;
	union {
		UINT w;
		UCHAR c[4];
	}am[1025];

	otl="DUMP "+s2+" "+s3;prmdi(otl);
	if(!file.Open(s3,
		CFile::modeWrite|CFile::modeCreate |CFile::typeBinary, NULL))
	{
		out1.Format("# Ошибка открытия файла %s",s3);
		prmdier(out1);
		  return(1);
	}
	s2.SetAt(0,' '); s2.TrimLeft();
	in=s2.Find(',');
	if(in==(-1))
	{
	file.Close();
	prmdier("# Ошибка синтаксиса"); return(1);
	}
	if(in!=(-1))
	{
		str1=s2.Left(in);
		str1="0X"+str1;
		adr=fpere(str1);
		for(i=0;i<=in;i++) s2.SetAt(i,' ');
		s2.TrimLeft();
	}
	if(s2=="")
	{
	file.Close();
	prmdier("# Ошибка синтаксиса"); return(1);
	}

	if(s2!="")
	{
			str1=s2;
			s2=""; str1="0X"+str1;
			adr2=fpere(str1);
			adr=adr&0xFFFFFFFC;adr2=adr2&0xFFFFFFFC;
			len=adr2-adr;
		}
			if(adr2<=adr)
			{
		file.Close();
		prmdier("# Ошибка синтаксиса"); return(1);
		}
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
//Pko(RMEMFAST,
i = Pko(RMEMF,
		OU,
		 adrf,
		kol,
		&am[0].c[0]	
		);
		if(i)
		{
			prmdier("#Ошибка обмена при DUMP");
  file.Close();
			return 1;
		}
				file.Write(&am[0].c[0],kol);
		adr=adr+kol;
			}



  file.Close();
			return(0);
	}
/////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////
UINT GetAir(CString str)
{
	char ch;

	ch=str.GetAt(0);
	if(isdigit(ch)) return(4);
	if((ch=='c')||(ch=='b')) return(2);
	if(ch=='h') return(9);
	if(ch=='w') return(4);
	if(ch=='f') return(12);
	if(ch=='g') return(13);
	return(4);

}
/////////////////////////////////////////////

int		OnPrintForGetadr(CString s2,CString s3)
{
	UINT a;
	CString s,name,progr_name,base_name,otl;
	char *p2;
	Srom *p1;

	p1=lrom;
	s=s3;
	int in=s.ReverseFind(':');
	if(in==(-1)) {name=s;base_name=s;progr_name="";}
	else 
	{
		progr_name=s.Left(in+1);
		base_name=s;
		for(int j=0;j<=in;j++)
		{
		base_name.SetAt(j,' ');
		}
	base_name.TrimRight(); base_name.TrimLeft();
	}
	name=base_name;
	in=base_name.FindOneOf(".[");
	if(in==(-1)) base_name=name;
	else  
	base_name=base_name.Left(in);
	progr_name=progr_name+base_name;
		if(s2.Find('/')==s2.Find('\\'))	//т.е. нет
		{
			if(AdrFromIdent( progr_name, M_adr, Me_im))
			{
			prmdier(Errs);
			prmdier("# невозможно определить адрес");
			return(1);
			}
			direct="GetAdr "+Me_im;
			in=direct.ReverseFind(':');
			direct=direct.Left(in+1)+name;
	p2=(char*)name.GetBuffer(250);name.ReleaseBuffer(-1);
	p1=p1+mul_ind[0];
	a=	M_adr;
	prmdi(direct);
	OnTypeForGetadr(a,p1,p2);	// это 
	return  (0);
		}
		else
		{
	UCHAR ch=name.GetAt(0);
	if(isdigit(ch))

	{
	if( NomToAdr( s2, bpadr))	/// определение адреса по номеру строки

	{
		prmdier(Errs);
		prmdier("# невозможно определить адрес");
return 1;
		//		continue;
	}
	otl.Format("%08X",bpadr);
	M_adr=bpadr;
		gruppa[0]=M_adr;
	prmdi(direct);
	otl="# Адрес="+otl;
	prmdi(otl);

	
	}

else
{

	if(NomToAdr( progr_name, a)) 

	{prmdier(Errs); return(1);}
		
	prmdi(direct);

	p2=(char*)name.GetBuffer(250);name.ReleaseBuffer(-1);
	p1=p1+mul_ind[0];
	OnTypeForGetadr(a,p1,p2);	// это 
		
		}
		}
		return(0);
}
//////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////
void OnTypeT(CString s, CString out_string="");
void OnTypeT(CString s, CString out_string)
{
CString s1,s3,s2,str,str1;
UINT adr,a;
	CString name,progr_name,base_name,otl;
	char *p2;
	Srom *p1;



	s1=s; s1.TrimLeft();s1.TrimRight();
			if(s1.GetAt(0)=='*')//
			{
				s1.SetAt(0,' '); s1.TrimLeft();//
			s1="0x"+s1;//
			adr=fpere(s1);//
			prmdi(direct);
			}
			else
			{
			p1=lrom;
			s3=s;
			s=s3;
			int in=s.ReverseFind(':');
	if(in==(-1)) {name=s;base_name=s;progr_name="";}
	else 
	{
		progr_name=s.Left(in+1);
		base_name=s;
		for(int j=0;j<=in;j++)
		{
		base_name.SetAt(j,' ');
		}
	base_name.TrimRight(); base_name.TrimLeft();
	}
	name=base_name;
	in=base_name.FindOneOf(".[");
	if(in==(-1)) base_name=name;
	else  
	base_name=base_name.Left(in);
	progr_name=progr_name+base_name;
		if(s1.Find('/')==s1.Find('\\'))	//т.е. нет
		{
			if(AdrFromIdent( progr_name, M_adr, Me_im))
			{
			prmdier(Errs);
			prmdier("# невозможно определить адрес");
			return;
			}
			direct="Type "+Me_im;
			in=direct.ReverseFind(':');
			direct=direct.Left(in+1)+name;
	p2=(char*)name.GetBuffer(250);name.ReleaseBuffer(-1);
	p1=p1+mul_ind[0];
	a=	M_adr;
	OnTypeForGetadrT(a,p1,p2);	// это 
	prmdi(direct);
		}
		else
		{
	UCHAR ch=name.GetAt(0);
	if(isdigit(ch))

	{
	if( NomToAdr( s1, bpadr))	/// определение адреса по номеру строки

	{
		prmdier(Errs);
		prmdier("# невозможно определить адрес");
	return;
	}
	otl.Format("%08X",bpadr);
	M_adr=bpadr;
		 gruppa[0]=M_adr;

	
	}

	else
	{

	if(NomToAdr( progr_name, a)) 

	{prmdier(Errs); return;}
		
	prmdi(direct);

	p2=(char*)name.GetBuffer(250);name.ReleaseBuffer(-1);
	p1=p1+mul_ind[0];
	OnTypeForGetadrT(a,p1,p2);	// это 
		
		}
		}
		adr=gruppa[0];

			}
	UCHAR *pgr=0;
	int n=64;
	int i= Pko(RMEMP,
		OU,	
		adr,
		(int)n,	
		&bufPrn[0]	
		);
	if(i) //////
	{
	prmdier("# Команда не выполнена 11");
	return;
	}
	bufPrn[n-1]=0;

		str=( unsigned  char*)(&bufPrn[0]);
		if((out_string.IsEmpty())||(out_string.Find('%')==-1))
		{
		  printkl(str);
		}
		else
		{
			out_string.Replace("%", str);
			printkl(out_string);
		}
}

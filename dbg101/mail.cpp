#include "stdafx.h"
#include "Ldbg.h"
#include "Resource.h"
#include "Bp.h"



#define WM_MDI2                      WM_APP+2
#define WM_MDI3                      WM_APP+3
#define WM_MDI5                      WM_APP+5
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
extern UCHAR OU;
extern char* Disass(unsigned long int cod,unsigned long int epc,unsigned short pr);
 extern M_BP m_bp[];
extern  CString NameExcCode[];
extern  CString a;
extern UINT baut;
extern int Pko(UINT rez,
		UCHAR ou,	//	номер ОУ
		UINT adr,	//	либо номер регистра,либо адрес в ЗУ
		int kol,	//	кол-во информационных байт, либо команда
		UCHAR *buf	//	указатель на буфер обмена
		);

extern DWORD OldFlag,NewFlag;
extern CString direct,Errs,strmdi,strForBr,strForDel;
extern void prmdi(CString);
extern UINT ReadWord(UINT adr);
extern int MetFromAdr(UINT adr, CString &str);
extern UCHAR bufpr[];
extern void fchsum( UCHAR* buf);	// KS
extern int WriteCom(int col,UCHAR* buf);
int ReadCom(int col,UCHAR* buf);
extern      UINT      adresost;       //Адрес останова /есть всегда.
extern      CString   mestost;        //Текст, описывающий место останова.
extern      UINT      konez;          //=7, если ЦМ завершила программу.
extern int LineFromAdr(UINT adr, CString &str);
extern HWND m_W;
extern HWND hCom;

extern  UCHAR bufper[];
extern int ReadPrint(UINT n, UINT adr);
extern      UINT      gruppa[];   //Для чтения группы чисел.
extern CString str_fors;
extern void prmdier(CString str);
extern CString Errs,direct,ms_bp[],out,out1;
extern void prsoob(CString str);
extern CBp *pBp;
extern CLdbgApp theApp;
extern UINT ADRI;	// адрес следующей выполняемой команды 
UINT fpere(CString str);
extern HWND hBp;
extern BOOL m_ActivDMA;
extern BOOL m_ActivRESET;
UINT regs[40];
//UINT adr_mail=0xA0000100;	//0xbc042000;////////////////////////////////!!!!!!
UINT adr_mail=0xA0000200;	//0xbc042000;////////////////////////////////!!!!!!
BOOL SOP=TRUE;
UINT adr_regs=4;
UINT adr_pc=128;
UINT adr_cause=148;
UINT adr_fregs=172;
UINT adr_contact=336;	//332;
UINT adr_maila=340;	//336;
UINT adr_maill=344;	//340;
int ReadRegs(UINT adr);
int VivRegs(CString s2,CString s3);
int PrintRegs(UINT adr, CString p[]);
int PrintFRegs(UINT adr, CString p[]);
void SelStrBreak(CString str);
CString str_fors;
//////// значения в contact
UINT mk_ok=0x1234;
UINT mk_gop=0xD0005678;
UINT mk_badexc=0x0BAD2345;
UINT mk_print=0x0BAD3452;
int prtab=0;
CString name_regs[]={
		"$at",		/* assembler temporary */
		"$v0",		/* return value 0 */
		"$v1",		/* return value 1 */
		"$a0",		/* argument 0 */
		"$a1",		/* argument 1 */
		"$a2",		/* argument 2 */
		"$a3",		/* argument 3 */
		"$t0",		/* caller saved 0 */
		"$t1",		/* caller saved 1 */
		"$t2",		/* caller saved 2 */
		"$t3",		/* caller saved 3 */
		"$t4",		/* caller saved 4 */
		"$t5",		/* caller saved 5 */
		"$t6",		/* caller saved 6 */
		"$t7",		/* caller saved 7 */
		"$s0",		/* callee saved 0 */
		"$s1",		/* callee saved 1 */
		"$s2",		/* callee saved 2 */
		"$s3",		/* callee saved 3 */
		"$s4",		/* callee saved 4 */
		"$s5",		/* callee saved 5 */
		"$s6",		/* callee saved 6 */
		"$s7",		/* callee saved 7 */
		"$t8",		/* code generator 0 */
		"$t9",		/* code generator 1 */
		"$k0",		/* kernel temporary 0 */
		"$k1",		/* kernel temporary 1 */
		"$gp",		/* global pointer */
		"$sp",		/* stack pointer */
		"$fp",		/* frame pointer */
		"$ra",		/* return address */
		"$EPC",		// EPC
		"$Status",		//Status
		"$lo",		//
		"$hi",
		"$BadVaddr",//BadVaddr
		"$Cause",	//Cause
		"$Config"	
		//		"$pc"		/* program counter */
};
CString name_regs_st[]={
		"$1",		/* assembler temporary */
		"$2",		/* return value 0 */
		"$3",		/* return value 1 */
		"$4",		/* argument 0 */
		"$5",		/* argument 1 */
		"$6",		/* argument 2 */
		"$7",		/* argument 3 */
		"$8",		/* caller saved 0 */
		"$9",		/* caller saved 1 */
		"$10",		/* caller saved 2 */
		"$11",		/* caller saved 3 */
		"$12",		/* caller saved 4 */
		"$13",		/* caller saved 5 */
		"$14",		/* caller saved 6 */
		"$15",		/* caller saved 7 */
		"$16",		/* callee saved 0 */
		"$17",		/* callee saved 1 */
		"$18",		/* callee saved 2 */
		"$19",		/* callee saved 3 */
		"$20",		/* callee saved 4 */
		"$21",		/* callee saved 5 */
		"$22",		/* callee saved 6 */
		"$23",		/* callee saved 7 */
		"$24",		/* code generator 0 */
		"$25",		/* code generator 1 */
		"$26",		/* kernel temporary 0 */
		"$27",		/* kernel temporary 1 */
		"$28",		/* global pointer */
		"$29",		/* stack pointer */
		"$30",		/* frame pointer */
		"$31",		/* return address */
		"$EPC",		// EPC
		"$Status",		//Status
		"$lo",		//
		"$hi",
		"$BadVaddr",//BadVaddr
		"$Cause",	//Cause
		"$Config"	

};
CString name_fregs[]={
		"$f0",		/* assembler temporary */
		"$f1",		/* assembler temporary */
		"$f2",		/* return value 0 */
		"$f3",		/* return value 1 */
		"$f4",		/* argument 0 */
		"$f5",		/* argument 1 */
		"$f6",		/* argument 2 */
		"$f7",		/* argument 3 */
		"$f8",		/* caller saved 0 */
		"$f9",		/* caller saved 1 */
		"$f10",		/* caller saved 2 */
		"$f11",		/* caller saved 3 */
		"$f12",		/* caller saved 4 */
		"$f13",		/* caller saved 5 */
		"$f14",		/* caller saved 6 */
		"$f15",		/* caller saved 7 */
		"$f16",		/* callee saved 0 */
		"$f17",		/* callee saved 1 */
		"$f18",		/* callee saved 2 */
		"$f19",		/* callee saved 3 */
		"$f20",		/* callee saved 4 */
		"$f21",		/* callee saved 5 */
		"$f22",		/* callee saved 6 */
		"$f23",		/* callee saved 7 */
		"$f24",		/* code generator 0 */
		"$f25",		/* code generator 1 */
		"$f26",		/* kernel temporary 0 */
		"$f27",		/* kernel temporary 1 */
		"$f28",		/* global pointer */
		"$f29",		/* stack pointer */
		"$f30",		/* frame pointer */
		"$f31",		/* return address */
		"$csr"
};
 int	AnalBreak(void);
int ReadRegs(UINT adr);
int VivRegs(CString s2,CString s3);
int PrintRegs(UINT adr, CString p[]);
int PrintFRegs(UINT adr, CString p[]);
extern UINT j_buf; 
extern UCHAR bufchar[]; 


int AnalBreak(void)
{
	UINT cod, a;
	CString str,str1,s,s1;
	char* pch,ch;

	UINT cause=ReadWord(adr_mail + adr_cause);
	UINT contact=ReadWord(adr_mail + adr_contact);
	UINT epc=ReadWord(adr_mail + adr_pc);

	if(j_buf)
		{
				pch=(char*)(&bufchar[0]);	str1=(const unsigned  char*)pch;
				str1="# "+str1; prmdi(str1); j_buf=0;
		}

	if((contact!=mk_badexc) &&(contact!=mk_print))
	{

		str.Format("# Конец программы, код завершения %08X",contact);
	konez=7; mestost="";
		prmdi(str); Beep(1000,50);
		return(0);
	}
	
	

	if((cause & 0174)!=044)
	{
		a=cause; a=a & 0174; a=a>>2;
		str.Format("# Останов, ExcCod=%02X",a);
			if(a<=12) str=str+" - "+NameExcCode[a];

		prmdier(str);
	}
	ADRI=epc;
	if(cause & 0X80000000) epc+=4;
	int i;
	for(i=0; i<1000; i++)
	{
		if((epc==m_bp[i].adr)&&(m_bp[i].pr)) break;
	}
	if(i==1000)	// не нашли
	{
	str.Format("# Не заказанный останов по адресу %08X",epc);
	
	prmdier(str);
	}
	else
	{
		if(m_bp[i].pr & 4)
		{
			str.Format("# Точка останова : %s",ms_bp[i]);
			prmdi(str);
		}
		else
		{
		str.Format("# Точка останова : *%08X",epc);
			prmdi(str);

		}
	}
	CString sm;
	adresost=epc;
	mestost="";
	cod=ReadWord(epc);
	if(prtab) pch=Disass((unsigned long int)cod,(unsigned long int)epc,0);
	else pch=Disass((unsigned long int)cod,(unsigned long int)epc,1);
	str1=(const unsigned  char*)pch;
		MetFromAdr( epc, sm);
	if(sm!="") sm=sm+":";

	str.Format("# %08X %08X %s\t",epc,cod,sm); str=str+str1;
	prmdi(str);
	if(m_bp[i].pr & 4)
		{
		mestost=ms_bp[i];
		s=ms_bp[i]; int in4=s.ReverseFind(':');
		ch=s.GetAt(in4+1);
		if(isdigit(ch))	
		{
	strForDel=mestost;
			SelStrBreak(ms_bp[i]);
		}
		else
			if(!LineFromAdr(epc,s1))	SelStrBreak(s1);
		
		}
		if(m_bp[i].pr &2)
		{
			OldFlag=0;
					::SendMessage(m_W,WM_MDI38,epc,0);Sleep(1);
					m_bp[i].pr =0;
				if(pBp)	
				{
					::SendMessage(hBp,WM_MDI3,epc,0);Sleep(1);
				}
		}
	
	return(0);
}
/////////////////////////////////////////////////////////////
///// печать регистров в Х-виде, adr в mail, таблица имен
int PrintRegs(UINT adr, CString p[])
{
	if(ReadRegs(adr)) return(1);

	for(int i=0;i<33;i=i+4)
	{
		out.Format("# %s=%08X, \t%s=%08X, \t%s=%08X, \t%s=%08X",
			p[i],regs[i],p[i+1],regs[i+1],p[i+2],regs[i+2],p[i+3],regs[i+3]);
		prmdi(out);
	}
	out.Format("# %s=%08X, \t%s=%08X",
			p[36],regs[36],p[37],regs[37]);
		prmdi(out);
	
return(0);
}
/////////////////////////////////////////////////////////////
///// печать f-регистров в Х-виде, adr в mail, таблица имен
int PrintFRegs(UINT adr, CString p[])
{
	if(ReadRegs(adr)) return(1);

	for(int i=0;i<29;i=i+4)
	{
		out.Format("# %s=%08X, \t%s=%08X, \t%s=%08X, \t%s=%08X",
			p[i],regs[i],p[i+1],regs[i+1],p[i+2],regs[i+2],p[i+3],regs[i+3]);
		prmdi(out);
	}
	out.Format("# %s=%08X",
			p[32],regs[32]);
		prmdi(out);
	
return(0);
}
/////////////////////////////////////////
// считывает группу регистров
// результат в regs[], gruppa[ir] 
int ReadRegs(UINT adr)
{
	CString adrs,ns;
	int i;

		union
	{
		UINT dat[38];
		UCHAR c[152];
	}d;


		i= Pko(RMEMP,
		OU,
		 adr,
		152,
		&d.c[0]	
		);
	if(i)
	{
		prmdier("# Команда не выполнена 22");
		return(1);
	}

	for(i=0;i<38;i++)
	{
			regs[i]=d.dat[i];
	gruppa[i]=regs[i];	// для Клямко
	}
	return(0);
}
//////////////////////////////////////////////////////////////
int VivRegs(CString s2,CString s3)
{
	UINT adr,dat;
	int i;
	if(s3.IsEmpty())
	{
		prmdi(direct);
		adr=adr_mail+adr_regs;
		if(prtab)
		{
		PrintRegs(adr,name_regs_st); return(0);
		}
		else
		{
		PrintRegs(adr,name_regs); return(0);
		}
	}
	s2.MakeUpper();
	if(s2=="ALL")
	{
		prmdi(direct);
		adr=adr_mail+adr_regs;
		if(prtab)
		{
		PrintRegs(adr,name_regs_st);
		}
		else
		{
		PrintRegs(adr,name_regs); 
		}
		adr=adr_mail+adr_fregs;
		PrintFRegs(adr,name_fregs);return(0); 
	}
	s3.MakeLower();
	CString lo;

	for(i=0;i<38;i++)
	{
		lo=name_regs[i];
		lo.MakeLower();
		if(s3==lo)	//name_regs[i])
			break;
	}
	if(i!=38)
	{
		prmdi(direct);
		prtab=0;
		adr=(i*4)+adr_mail+adr_regs;
		dat=ReadWord(adr);
		gruppa[0]=dat;	
		out.Format("# %s=%08X",name_regs[i], dat);
		prmdi(out);
		return(0);
	}
	///////////////////////////////////////////
	for(i=0;i<38;i++)
	{
	lo=name_regs_st[i];
	lo.MakeLower();
		if(s3==lo)	//name_regs_st[i])
			break;
	}
	if(i!=38)
	{
		prmdi(direct);
		prtab=1;
		adr=(i*4)+adr_mail+adr_regs;
		dat=ReadWord(adr); gruppa[0]=dat;
		out.Format("# %s=%08X",name_regs_st[i], dat);
		prmdi(out);
		return(0);
	}
	///////////////////////////////////////////
	for(i=0;i<33;i++)
	{
		if(s3==name_fregs[i])
			break;
	}
	if(i!=33)
	{
		prmdi(direct);
		
		adr=(i*4)+adr_mail+adr_fregs;
		dat=ReadWord(adr);gruppa[0]=dat;
		out.Format("# %s=%08X",name_fregs[i], dat);
		prmdi(out);return(0);
	}
	///////////////////////////////////////////
	prmdier(Errs); return(1);
}
/////////////////////////////////////////////
void SelStrBreak(CString str)
{
	str_fors=str;				
	::SendMessage(m_W,WM_MDI5,0,0);
	::SendMessage(hCom,WM_MDI191,0,0);


}

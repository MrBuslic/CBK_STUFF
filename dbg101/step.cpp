#include "stdafx.h"

extern UINT adr_mail;
extern UINT adr_regs;
extern UINT adr_pc;
extern UINT adr_cause;
extern UINT adr_fregs;
extern UINT adr_contact;
extern int LineFromAdr(UINT adr, CString &str);
extern UINT ReadWord(UINT adr);
extern int MetFromAdr(UINT adr, CString &str);
extern void SelStrBreak(CString str);
extern int OnFindDiap(UINT adr,UINT &adr_ns,UINT& adr_ks);
extern int WdatAdr(UINT adr, UINT dat);
extern UINT K_BREAK;
extern int fjmp(CString adrs, int pr);
extern char* Disass(unsigned long int cod,unsigned long int epc,unsigned short pr);
extern int prtab;
extern void prmdi(CString);
extern void prmdier(CString);
extern      UINT      adresost;       //Адрес останова /есть всегда.
extern      CString   mestost;        //Текст, описывающий место останова.
extern      UINT      konez;          //=7, если ЦМ завершила программу.

UINT st1[]={0x08000000, 0x0c000000,0};
UINT st2[]={0x00000008, 0x00000009,0};
UINT st3[]={0x10000000, 0x1c000000, 0x18000000, 0x14000000, 0};
UINT st4[]={0x04010000, 0x04110000, 0x04000000, 0x04100000, 0};
UINT st5[]={0x45000000, 0};

UINT next1[]={0x08000000, 0};
UINT next2[]={0x00000008, 0};
UINT next3[]={0x10000000, 0x1c000000, 0x18000000, 0x14000000, 0};
UINT next4[]={0x04010000, 0x04000000, 0};
UINT next5[]={0x45000000, 0};

int nexti_tag(UINT& nadr, UINT& ncom);
UINT dop_br_next(UINT adr, UINT cod);
void fnexti(void);
void fcontin(void);
void fnext(void);
void fstep(void);
void fstepi(void);
int step_tag(UINT& nadr, UINT& ncom);
UINT dop_br(UINT adr, UINT cod);

///////////////////
////// получает код и адрес команды перехода и возвращает новый адрес,
////// либо 1 ,если нет перехода данного типа в ее таблицах.
UINT dop_br(UINT adr, UINT cod)
{

	UINT c1,c2,cd,tag,c,ad;
	int c11,i;

	cd=cod & 0xfc000000; tag=cod & 0x03FFFFFF; 
	for(i=0;st1[i]!=0;i++)
	{
		if((st1[i] & 0xfc000000)!=cd) continue;
		ad=adr+4; c=tag<<2; c1=ad & 0xF0000000; c2=c | c1;
		return(c2);
	}

	cd=cod & 0xfc00003F; tag=cod & 0x03E00000; 
	for(i=0;st2[i]!=0;i++)
	{
		if((st2[i] & 0xfc00003F)!=cd) continue;
		/////// считывание регистра
		tag=tag>>21;
				ad=(tag*4)-4+adr_mail+adr_regs;
		cd=ReadWord(ad);
		
		return(cd);
	}

	cd=cod & 0xfc000000; tag=cod & 0x0000FFFF;
	if(tag & 0x00008000) tag=tag | 0xFFFF0000;
	for(i=0;st3[i]!=0;i++)
	{
		if((st3[i] & 0xfc000000)!=cd) continue;
		ad=adr+4; c=tag<<2;
		c11=(int)((int)ad+(int)c); c1=(UINT)c11;
		return(c1);
	}

	cd=cod & 0xfc1F0000; tag=cod & 0x0000FFFF;
	if(tag & 0x00008000) tag=tag | 0xFFFF0000;
	for(i=0;st4[i]!=0;i++)
	{
		if((st4[i] & 0xfc1F0000)!=cd) continue;
		ad=adr+4; c=tag<<2;
		c11=(int)((int)ad+(int)c); c1=(UINT)c11;
		return(c1);
	}
	cd=cod & 0xFFE00000; tag=cod & 0x0000FFFF;
	if(tag & 0x00008000) tag=tag | 0xFFFF0000;
	for(i=0;st5[i]!=0;i++)
	{
		if(st5[i] !=cd) continue;
		ad=adr+4; c=tag<<2;
		int c11=(int)((int)ad+(int)c); c1=(UINT)c11;
		return(c1);
	}
	return(1);
}
//////////////////////////////////////////////////////

UINT dop_br_next(UINT adr, UINT cod)
{

	UINT c1,c2,cd,tag,c,ad;
	int i,c11;

	cd=cod & 0xfc000000; tag=cod & 0x03FFFFFF; 
	for(i=0;next1[i]!=0;i++)
	{
		if((next1[i] & 0xfc000000)!=cd) continue;
		ad=adr+4; c=tag<<2; c1=ad & 0xF0000000; c2=c | c1;
		return(c2);
	}

	cd=cod & 0xfc00003F; tag=cod & 0x03E00000; 
	for(i=0;next2[i]!=0;i++)
	{
		if((next2[i] & 0xfc00003F)!=cd) continue;
		/////// считывание регистра
		tag=tag>>21;
		ad=(tag*4)-4+adr_mail+adr_regs;
		cd=ReadWord(ad);
		
		return(cd);
	}

	cd=cod & 0xfc000000; tag=cod & 0x0000FFFF;
	if(tag & 0x00008000) tag=tag | 0xFFFF0000;
	for(i=0;next3[i]!=0;i++)
	{
		if((next3[i] & 0xfc000000)!=cd) continue;
		ad=adr+4; c=tag<<2;
		int c11=(int)((int)ad+(int)c); c1=(UINT)c11;
		return(c1);
	}

	cd=cod & 0xfc1F0000; tag=cod & 0x0000FFFF;
	if(tag & 0x00008000) tag=tag | 0xFFFF0000;
	for(i=0;next4[i]!=0;i++)
	{
		if((next4[i] & 0xfc1F0000)!=cd) continue;
		ad=adr+4; c=tag<<2;
		 c11=(int)((int)ad+(int)c); c1=(UINT)c11;
		return(c1);
	}
	cd=cod & 0xFFE00000; tag=cod & 0x0000FFFF;
	if(tag & 0x00008000) tag=tag | 0xFFFF0000;
	for(i=0;next5[i]!=0;i++)
	{
		if((next5[i] )!=cd) continue;
		ad=adr+4; c=tag<<2;
		c11=(int)((int)ad+(int)c); c1=(UINT)c11;
		return(c1);
	}

	return(1);
}


///////////////////////////////////////////////////////
/////// функция выполняет один шаг в целевой машине с точки останова
/////// и возвращает новые адрес и код 
int step_tag(UINT& nadr, UINT& ncom)
{
	UINT ab1, ab2, cb1, cb2=0, adr,cod, caus;
	CString s;
	ab1=1; ab2=1;
	caus=ReadWord(adr_mail + adr_cause);
	adr=ReadWord(adr_mail + adr_pc);
	ab1=adr+4;
	if(caus & 0x80000000)
	{
		//////// слот задержки
		ab1=adr+8;
		cod=ReadWord(adr);	// чтение команды перехода
		ab2=dop_br(adr, cod);
		if(ab2==adr) ab2=1;
	}
	cb1=ReadWord(ab1);
		if(ab2!=1) cb2=ReadWord(ab2);
	CHECK_MEMOP(WdatAdr(ab1,K_BREAK));
	if(ab2!=1) CHECK_MEMOP(WdatAdr(ab2,K_BREAK));
	s.Format("*%08X",adr);
	int r=fjmp(s,1);

		CHECK_MEMOP(WdatAdr(ab1,cb1));
	if(ab2!=1) CHECK_MEMOP(WdatAdr(ab2,cb2));	// восстановление

	caus=ReadWord(adr_mail + adr_cause);
	adr=ReadWord(adr_mail + adr_pc);
	if(caus & 0x80000000) adr=adr+4;
	nadr=adr;
	ncom=ReadWord(adr);
	return(r);
}

///////////////////////////////////////////////////////
/////// функция выполняет один шаг (NEXTI) в целевой машине с точки останова
/////// и возвращает новые адрес и код 
int nexti_tag(UINT& nadr, UINT& ncom)
{
	UINT ab1, ab2, cb1, cb2=0, adr,cod, caus;
	CString s;
	ab1=1; ab2=1;
	caus=ReadWord(adr_mail + adr_cause);
	adr=ReadWord(adr_mail + adr_pc);
	ab1=adr+4;
	if(caus & 0x80000000)
	{
		//////// слот задержки
		ab1=adr+8;
		cod=ReadWord(adr);	// чтение команды перехода
		ab2=dop_br_next(adr, cod);if(ab2==adr) ab2=1;
	}
	cb1=ReadWord(ab1);
		if(ab2!=1) cb2=ReadWord(ab2);
	CHECK_MEMOP(WdatAdr(ab1,K_BREAK));
	if(ab2!=1) CHECK_MEMOP(WdatAdr(ab2,K_BREAK));
	s.Format("*%08X",adr);
	int r=fjmp(s,1);

		CHECK_MEMOP(WdatAdr(ab1,cb1));
	if(ab2!=1) CHECK_MEMOP(WdatAdr(ab2,cb2));	// восстановление

	caus=ReadWord(adr_mail + adr_cause);
	adr=ReadWord(adr_mail + adr_pc);
	if(caus & 0x80000000) adr=adr+4;
	nadr=adr;
	ncom=ReadWord(adr);
	return(r);
}

///////////////////////////////////
// шаг и вывод в окно протокола
void fstepi(void)
{
	UINT adr,com;
	CString str,str1,sm,s1,otl;
	char* pch;

	step_tag( adr,com);
	konez=0;adresost=adr;mestost="";
		if(prtab) pch=Disass((unsigned long int)com,(unsigned long int)adr,0);
	else pch=Disass((unsigned long int)com,(unsigned long int)adr,1);
	str1=(const unsigned  char*)pch;
	MetFromAdr( adr, sm);
	if(sm!="") sm=sm+":";
	str.Format("# %08X %08X %s\t",adr,com,sm); str=str+str1; str="stepi "+str;
	prmdi(str);
	return;
}

///////////////////////////////////////////////////////////////////////////////
void fnexti(void)
{
	UINT adr,com;
	CString s1,str,str1,sm;
	char* pch;

	nexti_tag( adr,com);
	konez=0;adresost=adr;mestost="";

		if(prtab) pch=Disass((unsigned long int)com,(unsigned long int)adr,0);
	else pch=Disass((unsigned long int)com,(unsigned long int)adr,1);
	str1=(const unsigned  char*)pch;
	MetFromAdr( adr, sm);
	if(sm!="") sm=sm+":";
	str.Format("# %08X %08X %s\t",adr,com,sm); str=str+str1; str="nexti "+str;
	prmdi(str);
	return;
}


///////////////////////////////////////////////////////////////////////////////
void fcontin(void)
{
	UINT adr,adrj,com, caus;
	CString s;

	step_tag(adr,com);
	caus=ReadWord(adr_mail + adr_cause);
	if(caus & 0x80000000) step_tag(adr,com);
	adrj=ReadWord(adr_mail + adr_pc);
	s.Format("*%08X",adrj);
	fjmp(s,0);
}

////////////////////////////////////////////
void fstep(void)
{
	UINT adr,adrn,adrk,adrt,com;
	int a;
	CString s1,otl;

	adr=ReadWord(adr_mail + adr_pc);
	a=OnFindDiap(adr,adrn,adrk);	//поиск диапазона адресов строки 
	if(a)
	{
		prmdier("step # нет отладочной информации");
		return;
	}
	for(;;)
	{
		if(step_tag(adrt,com)) break;
	if((com&0xFC00003F)==0xD)
		{
			otl.Format("*%08X",adrt);
			fjmp(otl,0);
			return;
		}
	
		if((adrt<adrn) || (adrt>=adrk)) break;
	}
		if(!LineFromAdr(adrt,s1))
		{
			otl.Format("step # адрес=%08X %s",adrt,s1);
			prmdi(otl);
			SelStrBreak(s1);
		}
		else
		{
			otl.Format("step # адрес=%08X",adrt);
			prmdi(otl);
			
		}

			konez=0;adresost=adrt;mestost="";
		return;
}
////////////////
void fnext(void)
{
	UINT adr,adrn,adrk,adrt,com;
	int a;
	CString s1,otl;

	adr=ReadWord(adr_mail + adr_pc);
	a=OnFindDiap(adr,adrn,adrk);
	if(a)
	{
		prmdier("next # нет отладочной информации");
		return;
	}
	for(;;)
	{
		if(nexti_tag(adrt,com)) break;
	
		if((com&0xFC00003F)==0xD)
		{
			otl.Format("*%08X",adrt);
			fjmp(otl,0);
			return;
		}
		if((adrt<adrn) || (adrt>=adrk)) break;
	}
		if(!LineFromAdr(adrt,s1))
		{
			otl.Format("next # адрес=%08X %s",adrt,s1);
			prmdi(otl);
			SelStrBreak(s1);
		}
		else
		{
			otl.Format("next # адрес=%08X",adrt);
			prmdi(otl);
			
		}
	konez=0;adresost=adrt;mestost="";
		return;
}

#include "stdafx.h"

#define	WREG	2	//	запись на регистр
#define	RREG	3	//	чтение с регистра
#define	WMEMP	4	//	запись по программному адресу
#define	RMEMP	5	//	чтение по программному адресу
#define	WMEMF	6	//	запись по физическому адресу
#define	RMEMF	7	//	чтение по физическому адресу
#define	RESPKO	8	//	сброс ПКО
#define	WMEMPS	9	//	запись слова по программному адресу
					//	без инвалидизации
#define	WMEMPSET	12	//	запись по программному адрес SET
extern int Pko(UINT rez,
		UCHAR ou,	//	номер ОУ
		UINT adr,	//	либо номер регистра,либо адрес в ЗУ
		int kol,	//	кол-во информационных байт, либо команда
		UCHAR *buf	//	указатель на буфер обмена
		);
extern void	OnDisLoc(void);	// In windows Display locals
extern UCHAR	OU;
extern      UINT      gruppa[];   //Для чтения группы романовских чисел.
extern UINT mul_tip[];	//=1 global, =2 static
extern double dfpere(CString str);
extern UINT fpere(CString str);
extern int WdatAdr(UINT adr, UINT dat);
extern void prmdi(CString str);
extern void prmdier(CString);
extern UINT ReadWord(UINT adr);
UINT SH[]=
	{0x0,
	0x1,	0x3,	0x7,	0xF,
	0x1F,	0x3F,	0x7F,	0xFF,
	0x1FF,	0x3FF,	0x7FF,	0xFFF,
	0x1FFF,	0x3FFF,	0x7FFF,	0xFFFF,
	0x1FFFF,	0x3FFFF,	0x7FFFF,	0xFFFFF,
	0x1FFFFF,	0x3FFFFF,	0x7FFFFF,	0xFFFFFF,
	0x1FFFFFF,	0x3FFFFFF,	0x7FFFFFF,	0xFFFFFFF,
	0x1FFFFFFF,	0x3FFFFFFF,	0x7FFFFFFF,	0xFFFFFFFF
};

typedef struct {
	UINT	n_strx;	// смещение в stabst
	UCHAR	n_type;	// тип
	UCHAR	n_other;	// =0
	USHORT	n_desc;	// обычно - номер строки
	UINT	n_value;	//  обычно - адрес
}Elf32_stab;

typedef struct {
  UINT	st_name;		/* Symbol name, index in string tbl */
  UINT	st_value;		/* Value of the symbol */
  UINT	st_size;		/* Associated symbol size */
  UCHAR	st_info;		/* Type and binding attributes */
  UCHAR	st_other;		/* No defined meaning, 0 */
  USHORT	st_shndx;		/* Associated section index */
} Elf32_External_Sym;

typedef struct
{
	UINT offset;
	UINT type;
	UINT shift;
	UINT len;
}About_t;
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
void	OnTypeForGetadr(UINT adr,Srom* p1,char* p2);
About_t TabDat[10000];
CString TabName[10000];
extern int FormType(UINT ,	//
				Srom *p1,
				UCHAR *p2,
				About_t *p3,
				CString *p4,
				UCHAR*);
void	OnType(UINT adr,Srom* p1,char*);
void	OnTypeSet(UINT adr,Srom* p1,char*,CString,UINT);
////////////////////////////////////////////////////
void	OnType(UINT adr,Srom* p1,char* p2)
{

	CString otl,nn(p2),*p4,res;
	int otv,it;
	About_t *p3;
	UINT dat,adrtype;
	UCHAR* p5;
UCHAR mp5[2]={0};
	union
	{
		UCHAR ch[8];
		double d;
		USHORT h;
		UINT w[2];
		float f;
		LONGLONG g;
	}d;

	otl=otl+nn;
	p3=TabDat;
	p4=TabName;
adrtype=adr;
if(mul_tip[0]==1) adrtype=0;
p5=mp5;

	otv=FormType( adrtype,
				p1,
				(UCHAR*)p2,
				p3,
				p4,
				
				(UCHAR*)p5);
	if(otv)
	{
	if((nn.Find(".")==(-1))&&(nn.Find("[")==(-1)))
	{
		TabDat[0].offset=0; TabDat[0].type=4;TabName[1]="";
		TabName[0]=nn;
	}
	else
	{
		prmdier("# Не определен тип переменной");
		return;
	}


	}


	UINT adrt=adr;

	for(it=0;it<10000;it++)
	{
		if(TabName[it]=="") break;
		switch (TabDat[it].type)
		{
		case 0:adrt=adr+TabDat[it].offset;
			dat=ReadWord(adrt); 
			dat=dat>>TabDat[it].shift;
			dat=dat&SH[TabDat[it].len];
		otl.Format("#%08X	0x%08X	%s	%u",adrt,dat,TabName[it],dat);
				prmdi(otl);
			gruppa[0]=dat;
				break;

		case 1:
		case 3:
			adrt=adr+TabDat[it].offset;
		 Pko(RMEMP,
		OU,
		 adrt,
		4,	
		&d.ch[0]
		);

			otl.Format("#%08X	0x%08X	%s	%d"
			,adrt,d.w[0],TabName[it],d.w[0]);
			gruppa[0]=d.w[0];
			
			prmdi(otl); break;

		case 2:
		case 11:
			adrt=adr+TabDat[it].offset;
		 Pko(RMEMP,
		OU,	
		 adrt,
		1,
		&d.ch[0]
		);

	otl.Format("#%08X	0x%X	%s	%u",adrt,d.ch[0],TabName[it],d.ch[0]);
			gruppa[0]=d.w[0]&(0xFF);
			
			prmdi(otl); break;

		case 4:
		case 5:
			adrt=adr+TabDat[it].offset;
		 Pko(RMEMP,
		OU,	
		 adrt,
		4,	
		&d.ch[0]
		);

			otl.Format("#%08X	0x%08X	%s	%u"
		,adrt,d.w[0],TabName[it],d.w[0]);
			gruppa[0]=d.w[0];
			prmdi(otl); break;
	
		case 6:
			adrt=adr+TabDat[it].offset;
		 Pko(RMEMP,
		OU,
		 adrt,	
		8,	
		&d.ch[0]
		);

			sprintf(otl.GetBuffer(512),"#%08X	0x%X%08X	%s	%I64d"
		,adrt,d.w[1],d.w[0],TabName[it],d.g);
			
			otl.ReleaseBuffer(-1);prmdi(otl);
			gruppa[0]=d.w[0];
			gruppa[1]=d.w[1];
			break;
		
		case 7:
			adrt=adr+TabDat[it].offset;
		 Pko(RMEMP,
		OU,
		 adrt,
		8,	
		&d.ch[0]
		);

			sprintf(otl.GetBuffer(512),"#%08X	0x%X%08X	%s	%I64u"
		,adrt,d.w[1],d.w[0],TabName[it],d.g);
			otl.ReleaseBuffer(-1);
						gruppa[0]=d.w[0];
			gruppa[1]=d.w[1];
				prmdi(otl); break;
		
		case 8:
			adrt=adr+TabDat[it].offset;
		 Pko(RMEMP,
		OU,
		 adrt,	
		2,	
		&d.ch[0]
		);

			otl.Format("#%08X	0x%04X	%s	%d"
		,adrt,(SHORT)d.h,TabName[it],(SHORT)d.h);
			prmdi(otl);
						gruppa[0]=d.w[0]&0xFFFF;
			break;
		case 9:
			adrt=adr+TabDat[it].offset;
		 Pko(RMEMP,
		OU,	
		 adrt,
		2,	
		&d.ch[0]
		);

			otl.Format("#%08X	0x%04X	%s	%u"
				,adrt,d.h,TabName[it],d.h);
			prmdi(otl); gruppa[0]=d.w[0]&0xFFFF;break;
		case 10:
			adrt=adr+TabDat[it].offset;
		 Pko(RMEMP,
		OU,
		 adrt,
		1,	
		&d.ch[0]	
		);

			otl.Format("#%08X	0x%X	%s	%d"
		,adrt,(char)d.ch[0],TabName[it],(char)d.ch[0]);
			prmdi(otl); gruppa[0]=d.w[0]&0xFF;break;

		case 12:
		case 16:
			adrt=adr+TabDat[it].offset;
		 Pko(RMEMP,
		OU,	
		 adrt,
		4,	
		&d.ch[0]
		);

		otl.Format("#%08X	0x%08X	%s	%e",adrt,d.w[0],TabName[it],d.f);
			prmdi(otl);gruppa[0]=d.w[0]; break;
		
		case 13:
		case 14:
		case 17:
		case 18:
			adrt=adr+TabDat[it].offset;
		 Pko(RMEMP,
		OU,
		 adrt,
		8,	
		&d.ch[0]
		);

			otl.Format("#%08X	0x%X%08X	%s	%.18g"
				,adrt,d.w[1],d.w[0],TabName[it],d.g);
			prmdi(otl);gruppa[0]=d.w[0];gruppa[1]=d.w[1]; break;
		
		case 19:
			adrt=adr+TabDat[it].offset;
		 Pko(RMEMP,
		OU,
		 adrt,
		4,	
		&d.ch[0]
		);

			otl.Format("#%08X	0x%X	%s",adrt,d.w,TabName[it]);
			prmdi(otl); gruppa[0]=d.w[0];break;

		case 15:
			int dat19;
			adrt=adr+TabDat[it].offset;
		 Pko(RMEMP,
		OU,
		 adrt,
		4,	
		&d.ch[0]
		);

			gruppa[0]=d.w[0];
			dat19=d.w[0];
			adrt=adrt+4;
		 Pko(RMEMP,
		OU,	
		 adrt,
		4,	
		&d.ch[0]	
		);

			otl.Format("#%08X	0x%08X	0x%08X	%s	%d	%d"
				,adrt,dat19,d.w[0],TabName[it],dat19,d.w[0]);
			prmdi(otl); 
			gruppa[1]=d.w[0];break;

		default:
	otl.Format("# Неизвестный тип переменной, тип=%d",TabDat[it].type);
		prmdier(otl);break;	
		}
	}
}
///////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
void	OnTypeSet(UINT adr,Srom* p1,char* p2,CString str,UINT air_tip)
{
	CString otl,nn(p2),*p4,res;
	int otv,it;
	About_t *p3;
	UINT dat2,dat,dat1,adrtype;
	UCHAR* p5;
	UCHAR mp5[2]={0};
	union
	{
		UCHAR ch[8];
		double d;
		USHORT h;
		UINT w;
		float f;
		LONGLONG g;
	}d;

	otl=otl+nn;
	p3=TabDat;
	p4=TabName;
	p5=mp5;
	adrtype=adr;
	if(mul_tip[0]==1) adrtype=0;

	otv=FormType( adrtype,	//
				p1,
				(UCHAR*)p2,
				p3,
				p4,
				(UCHAR*)	p5);
	if(otv)
	{
	if((nn.Find(".")==(-1))&&(nn.Find("[")==(-1)))
	{
		TabDat[0].offset=0; TabDat[0].type=air_tip;TabName[1]="";
		TabName[0]=nn;
	}
	else
	{
		prmdi("# Не определен тип переменной");
		return;
	}

	}


	if(TabName[1]!="")
	{
		prmdier("#Ошибка, у этого символа нет значения");return;

	}
	UINT adrt=adr;

	if((str.GetAt(0)=='f')||(str.GetAt(0)=='g'))
	{
		str.SetAt(0,' '); str.TrimLeft();
	}
	for(it=0;it<10000;it++)
	{
		if(TabName[it]=="") break;
		switch (TabDat[it].type)
		{
		case 0:adrt=adr+TabDat[it].offset;
			dat1=fpere(str);
		dat1=dat1&SH[TabDat[it].len];
			dat1=dat1<<TabDat[it].shift;
			 dat2=SH[TabDat[it].len]<<TabDat[it].shift;
			dat2=dat2^0xFFFFFFFF;
			dat=ReadWord(adrt); 
			dat=dat&dat2;dat=dat|dat1;
				CHECK_MEMOP(WdatAdr(adrt,dat));

			break;

		case 1:
		case 3:
			adrt=adr+TabDat[it].offset;
			dat=(int)fpere(str);
			CHECK_MEMOP(WdatAdr(adrt,dat));
			break;

		case 2:
		case 11:
			adrt=adr+TabDat[it].offset;
			d.ch[0]=(UCHAR)fpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adrt,	
		1,
		&d.ch[0]
		), 1);

			break;

		case 4:
		case 5:
			adrt=adr+TabDat[it].offset;
			dat=(UINT)fpere(str);
			WdatAdr(adrt,dat);
			break;

			
		case 6:
			adrt=adr+TabDat[it].offset;
			d.g=(LONGLONG)dfpere(str);
		Pko(WMEMPSET,
		OU,	
		 adrt,
		8,	
		&d.ch[0]
		);

			break;
		
		case 7:
			adrt=adr+TabDat[it].offset;
			d.g=(LONGLONG)dfpere(str);
		Pko(WMEMPSET,
		OU,
		 adrt,
		8,	
		&d.ch[0]	
		);

			break;
		
		case 8:
			adrt=adr+TabDat[it].offset;
			d.h=(short)fpere(str);
		Pko(WMEMPSET,
		OU,
		 adrt,
		2,	
		&d.ch[0]	
		);

			break;
		case 9:
			adrt=adr+TabDat[it].offset;
			d.h=(USHORT)fpere(str);
		Pko(WMEMPSET,
		OU,
		 adrt,
		2,	
		&d.ch[0]
		);

			break;
		case 10:
			adrt=adr+TabDat[it].offset;
			d.ch[0]=(char)fpere(str);
		Pko(WMEMPSET,
		OU,
		 adrt,
		1,	
		&d.ch[0]
		);

			break;

		case 12:
		case 16:
			adrt=adr+TabDat[it].offset;
			d.f=(float)atof(str);
		Pko(WMEMPSET,
		OU,
		 adrt,
		4,	
		&d.ch[0]	
		);
			break;
		
		case 13:
		case 14:
		case 17:
		case 18:
			adrt=adr+TabDat[it].offset;
			d.d=dfpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adrt,
		8,	
		&d.ch[0]
		), 8);

			break;
		
		case 19:
			adrt=adr+TabDat[it].offset;
			d.w=fpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,	
		 adrt,
		4,	
		&d.ch[0]
		), 4);
			break;

		default:
	otl.Format("# Неизвестный тип переменной, тип=%d",TabDat[it].type);
		prmdier(otl);break;	
		}
	}
OnDisLoc();

}
void	OnTypeForGetadr(UINT adr,Srom* p1,char* p2)
{

	CString otl="",nn(p2),*p4,res,s1;
	int otv;
	About_t *p3;
	UINT adrtype;
	UCHAR* p5;
	UCHAR mp5[2]={0};
	otl=otl+nn;
	p3=TabDat;
	p4=TabName;
	adrtype=adr;
	if(mul_tip[0]==1) adrtype=0;
	p5=mp5;
	otv=FormType( adrtype,	//
				p1,
				(UCHAR*)p2,
				p3,
				p4,
		(UCHAR*)p5);
	if(otv)
	{
	if((nn.Find(".")==(-1))&&(nn.Find("[")==(-1)))
	{
		TabDat[0].offset=0; TabDat[0].type=4;TabName[1]="";
		TabName[0]=nn;
	}
	else
	{
		s1.Format("# Не определен тип переменной %s %X",otl,adrtype);
		prmdier(s1);
		return;
	}

	}
	UINT adrt=adr;
	adrt=adrt+TabDat[0].offset;
			 gruppa[0]=adrt;
	s1.Format("# Адрес=%08X",adrt); prmdi(s1);
	return;

}
void	OnTypeForGetadrT(UINT adr,Srom* p1,char* p2)
{

	CString otl="",nn(p2),*p4,res,s1;
	int otv;
	About_t *p3;
	UINT adrtype;
	UCHAR* p5;
	UCHAR mp5[2]={0};
	otl=otl+nn;
	p3=TabDat;
	p4=TabName;
	adrtype=adr;
	if(mul_tip[0]==1) adrtype=0;
	p5=mp5;
	otv=FormType( adrtype,	//
				p1,
				(UCHAR*)p2,
				p3,
				p4,
		(UCHAR*)p5);
	if(otv)
	{
	if((nn.Find(".")==(-1))&&(nn.Find("[")==(-1)))
	{
		TabDat[0].offset=0; TabDat[0].type=4;TabName[1]="";
		TabName[0]=nn;
	}
	else
	{
		s1.Format("# Не определен тип переменной %s %X",otl,adrtype);
		prmdier(s1);
		return;
	}

	}
	UINT adrt=adr;
	adrt=adrt+TabDat[0].offset;
			 gruppa[0]=adrt;
	return;

}

// DismBar.cpp : implementation file
//

#include "stdafx.h"
#include "Ldbg.h"
#include "DismBar.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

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


#define WM_MDI10                      WM_APP+10
extern UCHAR	OU;
extern void prmdier(CString str);
extern void prmdi(CString);
extern BOOL m_ActivDm;
extern CString str_mem;
extern CString out,out1;///
extern int Pko(UINT rez,
		UCHAR ou,	//	номер ОУ
		UINT adr,	//	либо номер регистра,либо адрес в ЗУ
		int kol,	//	кол-во информационных байт, либо команда
		UCHAR *buf	//	указатель на буфер обмена
		);


int formatt(CString st,int id);///
int perevodd(int id,int kl);///
int vdat(int id,CString &st);///
int RDatAd(UINT n, UINT adr);///
extern void fchsum( UCHAR* buf);/// KS
extern int WriteCom(int col,UCHAR* buf);///
union {unsigned char bfc[8];///
				   USHORT h;///
				   UINT   w;///
				   float  f;///
				   double g;///
			} d ; ///

HWND hDism;
extern CDismBar* pDism;

typedef struct _DISMEM{
	UINT adr;
	UINT razm;///
	UCHAR format;///
	union {unsigned char bfc[8];///
					   USHORT h;///
					   UINT   w;///
					   float  f;///
					   double g;///
			} vid ; ///
	UINT offset;
	UINT dat;
	UINT pr;	//=0 адрес, =1 имя
	}DISMEM;

DISMEM dism[200];
CString namem[200];
int max_ind_mem = 0;
extern UINT ReadWord(UINT adr);
extern UCHAR bufpr[], bufper[];
extern int ReadCom(int col,UCHAR* buf);
extern int Zapros(void);
extern int NomToAdr( CString str, UINT& adr);
extern UINT fpere(CString str);
extern int AdrFromIdent(CString im, UINT &adr,CString& e_im);
extern UINT M_adr;
extern CString Me_im;

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
// CDismBar

CDismBar::CDismBar()
	: CMRCSizeDialogBar(/*SZBARF_STDMOUSECLICKS | */SZBARF_DLGAUTOSIZE | SZBARF_DESTROY_ON_CLOSE)
{
}

CDismBar::~CDismBar()
{
}


BEGIN_MESSAGE_MAP(CDismBar, CMRCSizeDialogBar)
	//{{AFX_MSG_MAP(CDismBar)
	ON_MESSAGE(WM_MDI10, OnDis)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDismBar message handlers

void CDismBar::OnSizedOrDocked(int cx, int cy, BOOL , int )
{
	CRect rect(0,0,cx,cy);		// rectangle for client area
		
	if (IsProbablyFloating())
		rect.InflateRect(-4,-4);		// shrink for border when floating
	else
		rect.InflateRect(-4,-6);
	
	m_listm = (CListBox*)GetDlgItem(IDC_LISTM);
	if(m_listm)	m_listm->MoveWindow(&rect);
}

///////////////////////////////////////////////////////////////////////
BOOL CDismBar::Create(CWnd * pParentWnd)
{
	if(!CMRCSizeDialogBar::Create(pParentWnd,IDD_DISMEM,CBRS_BOTTOM,IDD_DISMEM))	
		return FALSE;

	return TRUE;
	
}
///////////////////////////////////////////////////////////////////////

BOOL CDismBar::OnInitBar()
{
	m_listm = (CListBox*)GetDlgItem(IDC_LISTM);
	m_listm->SetHorizontalExtent(2000);

	CString sym ,s1,s2,s3,lo,otl;
	UINT adr,kol;
	int i,j,k,in,in3;
	
	hDism=m_hWnd;
		max_ind_mem=0; j=0;
	s1=str_mem; s1.TrimLeft(); s1.TrimRight();//s1.MakeLower();
	if(s1=="") return TRUE;
	for(;;)
	{
		in=s1.FindOneOf(",;");
		if((in==(-1))&&(s1==""))
		{
			break;
		}
		if((in==(-1))&&(s1!=""))
		{
			s2=s1; s1="";
		}

		if(in!=(-1))
		{
			s2=s1.Left(in);	// в s2 начало строки//////////////////////
			for(k=0;k<=in; k++)
			{
				s1.SetAt(k,' ');
			}
				s1.TrimLeft();
			if(s2=="") continue;	
		}

		s3="";///

		if(s2.GetAt(0)=='/')
		{
//----------------------------------------
			s2.SetAt(0,' '); s2.TrimLeft();//s2="0X"+s2;
			kol=fpere(s2);
			if(kol==0) kol=1;

			in3=s2.Find(' ');///
			s3=s2.Left(in3);///

		}
		else 
		{
			kol=1;
			s2.TrimLeft();
		}

		in=s2.Find(' ');

		if(in!=(-1))
		{
			for(k=0;k<=in; k++)
			{
				s2.SetAt(k,' ');
			}
			s2.TrimLeft();
		}


		if(s2.GetAt(0)=='*')
		{
				// это адрес
			s2.SetAt(0,' '); s2.TrimLeft();
			s2="0x"+s2; adr=fpere(s2);
			for(i=(int)(max_ind_mem),j=1;j<=(int)kol;j++,i++)
			{
				formatt(s3,i);///
				dism[i].adr=adr; namem[i]="";
				dism[i].offset=(j-1)*(dism[i].razm);dism[i].dat=0;//
				dism[i].pr=0;
				
			}
			max_ind_mem=max_ind_mem+kol;
			continue;
		}
		else
		{
				// символ или строка

			if((s2.Find('\\')!=(-1)) ||(s2.Find('/')!=(-1)))
			{
			in=s2.ReverseFind(':');
			if(in==(-1)) continue;
				if(NomToAdr( s2,  adr)) continue;
				for(i=(int)(max_ind_mem),j=1;j<=(int)kol;j++,i++)
				{
					formatt(s3,i);///
					dism[i].adr=adr; 
					dism[i].offset=(j-1)*(dism[i].razm);dism[i].dat=0;
					dism[i].pr=01;
					 namem[i]=s2;
					
				}
			max_ind_mem=max_ind_mem+kol;
			continue;
			
			}

			else
			{
			if(AdrFromIdent( s2, M_adr, Me_im)) continue;
	for(i=(int)(max_ind_mem),j=1;j<=(int)kol;j++,i++)
				{
					formatt(s3,i);///
					dism[i].adr=M_adr; 
					dism[i].offset=(j-1)*(dism[i].razm);dism[i].dat=0;
					dism[i].pr=01;
					 namem[i]=Me_im;

				}
			max_ind_mem=max_ind_mem+kol;
			continue;
			
			}
			

			}

		}

//////// далее чтение и вывод
		if (!Zapros())
		{
							// ответила

		for(i=0;i<max_ind_mem;i++)
		{
			adr=dism[i].adr+dism[i].offset;

			RDatAd(dism[i].razm,adr);///
		dism[i].vid.g=d.g;			
		}
		}
		/////////далее  вывод


		for(i=0;i<max_ind_mem;i++)
		{
				adr=dism[i].adr+dism[i].offset;
			if(dism[i].pr)
			{
				in=namem[i].ReverseFind(':');
				s1=namem[i];
				for(k=0;k<=in;k++)
				{
					s1.SetAt(k,' ');
				}
				s1.TrimLeft(); sym=s1;
				if(dism[i].offset)
				{
				s1.Format("+%X",dism[i].offset);
				sym=sym+s1;
				}
			}
			else
			{
				sym.Format("*%08X",adr);
			}

			vdat(i,s2);///
			for(;;)
			{
				in=s2.Find('f'); if(in==(-1)) break;
				s2.SetAt(in,'F');
			}
			if((sym.GetAt(0)=='*'))
			s1.Format("\t  %s\t%s\t%s",sym,s2,namem[i]);
			else
			{


			if((dism[i].offset==0))
			s1.Format("%08X  %s\t%s\t%s",adr,sym,s2,namem[i]);
			else s1.Format("%08X  %s\t%s",adr,sym,s2);
			}
			m_listm->AddString(s1);
		}
		
	return TRUE;
}

//////////////////////////////////////////////////////////////
LRESULT CDismBar::OnDis(WPARAM ,LPARAM ) 
{
	m_listm = (CListBox*)GetDlgItem(IDC_LISTM);
	
	
	CString s;
	UINT adr;

	int flag;


	CString sym ,s1,s2;
	int iz,i,k,in;
		for(iz=0;iz<=10;iz++)
		{
			Sleep(1);
		if (!Zapros())
			 break;
		}
		if(iz>=10)
		{
	 prmdier("# Не отвечает ЭЦМ"); return(1);
		}

	m_listm->ResetContent( );

		for(i=0;i<max_ind_mem;i++)
		{
			adr=dism[i].adr+dism[i].offset;

			RDatAd(dism[i].razm,adr);///
			if(dism[i].pr)
			{
				in=namem[i].ReverseFind(':');
				s1=namem[i];
				for(k=0;k<=in;k++)
				{
					s1.SetAt(k,' ');
				}
				s1.TrimLeft(); sym=s1;
				if(dism[i].offset)
				{
				s1.Format("+%X",dism[i].offset);
				sym=sym+s1;
				}
			}
			else
			{
				sym.Format("*%08X",adr);
			}
			
			if(d.g!=dism[i].vid.g)///
					flag=1;		  ///
			   else flag=0;	      ///
			
			dism[i].vid.g=d.g;///
			vdat(i,s2);       ///

			for(;;)
			{
				in=s2.Find('f'); if(in==(-1)) break;
				s2.SetAt(in,'F');
			}

			if(flag==1)
			{
				s2=s2+"*"; 
			}
			
			if((sym.GetAt(0)=='*'))
			s1.Format("\t  %s\t%s\t%s",sym,s2,namem[i]);
			else
			{
			
			if(dism[i].offset==0)
			s1.Format("%08X  %s\t%s\t%s",adr,sym,s2,namem[i]);
			else s1.Format("%08X  %s\t%s",adr,sym,s2);
			}
			m_listm->AddString(s1);
		}
	
	
	return(0);
}

///////////////////////////////////////
void CDismBar::OnDestroy() 
{
	m_ActivDm=1;
	pDism=NULL;	

	CMRCSizeDialogBar::OnDestroy();		
}

/////////////////////////////////////////////////
int formatt(CString st,int id)
{
	dism[id].format='X';
	dism[id].razm=4;
			if((st.Find('x')!=(-1)) || (st.Find('X')!=(-1)))
				dism[id].format='X';
			if((st.Find('d')!=(-1)) || (st.Find('D')!=(-1)))
				dism[id].format='D';
			if((st.Find('u')!=(-1)) || (st.Find('U')!=(-1)))
				dism[id].format='U';
			if((st.Find('f')!=(-1)) || (st.Find('F')!=(-1)))
				dism[id].format='F';
			if((st.Find('g')!=(-1)) || (st.Find('G')!=(-1)))
			{
				dism[id].format='G';
				dism[id].razm=8;
			}
		///////////////////////////////////
			if((st.Find('b')!=(-1)) || (st.Find('B')!=(-1)))
				dism[id].razm=1;
			if((st.Find('h')!=(-1)) || (st.Find('H')!=(-1)))
				dism[id].razm=2;
			if((st.Find('w')!=(-1)) || (st.Find('W')!=(-1)))
				dism[id].razm=4;

return 1;
}
///////////////////////////////////////
//// Чтение по адресу, n - кол-во байт
int RDatAd(UINT n, UINT adr)
{
	CString adrs,ns,str1;
	int i;

	i= Pko(RMEMP,
		OU,
		adr,	
		n,	
		&d.bfc[0]	
		);
	if(i)
	{
	prmdier("# Команда не выполнена 30");
	return(2);
	}
return(0);
}
///////////////////////////////////////////
///////////////////////////////////////////
int perevodd(int id,int kl)
{
 char l1,h1;

 union { unsigned char simb;
	     struct { int l:4;
		          int h:4;
				} hh;
       } cod;
//////////////////////////////
 for (int r=0;r<kl;r++)
      {
       l1=bufpr[1+r*2];
       h1=bufpr[1+r*2+1];

       if (l1=='1') cod.hh.l=1;
       if (l1=='2') cod.hh.l=2;
       if (l1=='3') cod.hh.l=3;
       if (l1=='4') cod.hh.l=4;
       if (l1=='5') cod.hh.l=5;
       if (l1=='6') cod.hh.l=6;
       if (l1=='7') cod.hh.l=7;
       if (l1=='8') cod.hh.l=8;
       if (l1=='9') cod.hh.l=9;
       if (l1=='0') cod.hh.l=0;
       if ((l1=='a')||(l1=='A')) cod.hh.l=10;
       if ((l1=='b')||(l1=='B')) cod.hh.l=11;
	   if ((l1=='c')||(l1=='C')) cod.hh.l=12;
	   if ((l1=='d')||(l1=='D')) cod.hh.l=13;
	   if ((l1=='e')||(l1=='E')) cod.hh.l=14;
	   if ((l1=='f')||(l1=='F')) cod.hh.l=15;
       
       if (h1=='1') cod.hh.h=1;
       if (h1=='2') cod.hh.h=2;
       if (h1=='3') cod.hh.h=3;
       if (h1=='4') cod.hh.h=4;
       if (h1=='5') cod.hh.h=5;
       if (h1=='6') cod.hh.h=6;
       if (h1=='7') cod.hh.h=7;
       if (h1=='8') cod.hh.h=8;
       if (h1=='9') cod.hh.h=9;
       if (h1=='0') cod.hh.h=0;
       if ((h1=='a')||(h1=='A')) cod.hh.h=10;
       if ((h1=='b')||(h1=='B')) cod.hh.h=11;
	   if ((h1=='c')||(h1=='C')) cod.hh.h=12;
	   if ((h1=='d')||(h1=='D')) cod.hh.h=13;
	   if ((h1=='e')||(h1=='E')) cod.hh.h=14;
	   if ((h1=='f')||(h1=='F')) cod.hh.h=15;

          dism[id].vid.bfc[r]=cod.simb;
      }

///////////////////////////////////////////////////

return 1;

}
/////////////////////////////////
int vdat(int id,CString &st)
{

UCHAR FORMAT;
int uu;

FORMAT=dism[id].format;
uu=dism[id].razm;

///////////////////////////////////////////////////
  if ((FORMAT=='D')&&(uu==1))
       {

	st.Format("%d",dism[id].vid.bfc[0]);
	
       }

////////////////////////////////////////////////////
  if ((FORMAT=='U')&&(uu==1))
       {

	st.Format("%u",dism[id].vid.bfc[0]);
		   
       }
////////////////////////////////////////////////////
  if ((FORMAT=='X')&&(uu==1))
       {

	st.Format("0x%02X",dism[id].vid.bfc[0]);
	
	   }
////////////////////////////////////////////////////

  if ((FORMAT=='D')&&(uu==2))
       {

	st.Format("%d",dism[id].vid.h);

	   }
////////////////////////////////////////////////////
  if ((FORMAT=='U')&&(uu==2))
       {

	st.Format("%u",dism[id].vid.h);

	   }

////////////////////////////////////////////////////
  if ((FORMAT=='X')&&(uu==2))
       {

	st.Format("0x%04X",dism[id].vid.h);

       }

////////////////////////////////////////////////////
  if ((FORMAT=='D')&&(uu==4))
       {

	st.Format("%d",dism[id].vid.w);

	   }
////////////////////////////////////////////////////
  if ((FORMAT=='U')&&(uu==4))
       {

	st.Format("%u",dism[id].vid.w);

	   }
////////////////////////////////////////////////////
  if ((FORMAT=='F')&&(uu==4))
       {

	double datd;
	datd=(double)dism[id].vid.f;
    st.Format("%e",datd);

       }
////////////////////////////////////////////////////
  if ((FORMAT=='X')&&(uu==4))
       {

	st.Format("0x%08X",dism[id].vid.w);

	   }
////////////////////////////////////////////////////
  if ((FORMAT=='G')&&(uu==8))
       {

	st.Format("%.18g",dism[id].vid.g);

	   }



return 1;

}


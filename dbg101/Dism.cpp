// Dism.cpp : implementation file
//

#include "stdafx.h"
#include "Ldbg.h"
#include "Dism.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDism dialog
#define WM_MDI10                      WM_APP+10
extern void prmdier(CString str);
extern void prmdi(CString);
extern BOOL m_ActivDm;
extern CString str_mem;
HWND hDism;
extern CDism* pDism;
typedef struct _DISMEM{
	UINT adr;
	UINT offset;
	UINT dat;
	UINT pr;	//=0 адрес, =1 имя
}DISMEM;
DISMEM dism[200];
CString namem[200];
int max_ind_mem=0;
extern UINT ReadWord(UINT adr);
extern UCHAR bufpr[], bufper[];
extern int ReadCom(int col,UCHAR* buf);
extern int Zapros(void);
extern int NomToAdr( CString str, UINT& adr);
extern UINT fpere(CString str);
extern int AdrFromIdent(CString im, UINT &adr,CString& e_im);
extern UINT M_adr;
extern CString Me_im;



CDism::CDism(CWnd* pParent /*=NULL*/)
	: CDialog(CDism::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDism)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CDism::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDism)
	DDX_Control(pDX, IDC_LISTM, m_listm);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDism, CDialog)
	//{{AFX_MSG_MAP(CDism)
	ON_MESSAGE(WM_MDI10, OnDis)
	ON_WM_CLOSE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDism message handlers

void CDism::OnCancel() 
{
	// TODO: Add extra cleanup here
	 m_ActivDm=1;

	pDism=NULL;	
	CDialog::OnCancel();

}

void CDism::OnClose() 
{
 m_ActivDm=1;

	pDism=NULL;	
	
	CDialog::OnClose();
}

BOOL CDism::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CString sym ,s1,s2,lo,otl;
	UINT adr,kol;
	int i,j,k,in;
	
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
//prmdi(s2);
			for(k=0;k<=in; k++)
			{
				s1.SetAt(k,' ');
			}
				s1.TrimLeft();
//prmdi(s1);
			if(s2=="") continue;	
		}
		if(s2.GetAt(0)=='/')
		{
			s2.SetAt(0,' '); s2.TrimLeft();//s2="0X"+s2;
			kol=fpere(s2);
			if(kol==0) kol=1;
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
				dism[i].adr=adr; namem[i]="";
				dism[i].offset=(j-1)*4;dism[i].dat=0;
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
					dism[i].adr=adr; 
					dism[i].offset=(j-1)*4;dism[i].dat=0;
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
					dism[i].adr=M_adr; 
					dism[i].offset=(j-1)*4;dism[i].dat=0;
					dism[i].pr=01;
					 namem[i]=Me_im;
				}
			max_ind_mem=max_ind_mem+kol;
			continue;
			
			}
			

			}
		}

//////// далее чтение и вывод
	int z=Zapros();
		if(!z) 
		{
							// ответила

		for(i=0;i<max_ind_mem;i++)
		{
			adr=dism[i].adr+dism[i].offset;
			dism[i].dat=ReadWord(adr);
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
			
			s2.Format("0x%08x",dism[i].dat);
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
			m_listm.AddString(s1);
		}
		
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
LRESULT CDism::OnDis(WPARAM wmdi,LPARAM lmdi) 
{
	CString s;
	UINT adr,d;
	CString sym ,s1,s2;
	int iz,i,k,in;
		for(iz=0;iz<=10;iz++)
		{
			Sleep(1);
			if(!Zapros()) break;
		}
		if(iz>=10)
		{
	 prmdier("# Не отвечает целевая машина"); return(1);
		}

	m_listm.ResetContent( );

		for(i=0;i<max_ind_mem;i++)
		{
			adr=dism[i].adr+dism[i].offset;
			d=ReadWord(adr);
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
			
			s2.Format("0x%08x",d);
			for(;;)
			{
				in=s2.Find('f'); if(in==(-1)) break;
				s2.SetAt(in,'F');
			}
			if(d!=dism[i].dat)
			{
				s2=s2+"*"; dism[i].dat=d;
			}
			
			if((sym.GetAt(0)=='*'))
			s1.Format("\t  %s\t%s\t%s",sym,s2,namem[i]);
			else
			{
			
			if(dism[i].offset==0)
			s1.Format("%08X  %s\t%s\t%s",adr,sym,s2,namem[i]);
			else s1.Format("%08X  %s\t%s",adr,sym,s2);
			}
			m_listm.AddString(s1);
		}
	
	
	return(0);
}


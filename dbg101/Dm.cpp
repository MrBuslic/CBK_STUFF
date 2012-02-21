// Dm.cpp : implementation file
//

#include "stdafx.h"
#include "Ldbg.h"
#include "Dm.h"
#include "MainFrm.h"
#include "DIAGLOB.h"
#include "DismBar.h"
#include "ComandBar.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


extern HWND m_W;

CString str_mem=" ";
CDm* pDm=NULL;
 
CDismBar* pDism=NULL;

extern int NomToAdr( CString str, UINT& adr);
extern CString last_file, last_select;
extern int last_nom;
extern UINT prkom;
extern int prcommand;
extern BOOL m_ActivDm;
extern int pDglob;
/////////////////////////////////////////////////////////////////////////////
// CDm dialog


CDm::CDm(CWnd* pParent /*=NULL*/)
	: CDialog(CDm::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDm)
	m_em = _T("");
	//}}AFX_DATA_INIT
}


void CDm::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDm)
	DDX_Text(pDX, IDC_EM, m_em);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDm, CDialog)
	//{{AFX_MSG_MAP(CDm)
	ON_BN_CLICKED(IDC_OKM, OnOkm)
	ON_BN_CLICKED(IDC_PLM, OnPlm)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDm message handlers

BOOL CDm::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_em=str_mem; UpdateData(FALSE);
	OnOkm();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

extern CLdbgApp theApp;
extern CComandBar *pCom;
void CDm::OnOkm() 
{
	UpdateData(TRUE);
	str_mem=m_em;			
		
//---------------------------------------------------		
	CDIAGLOB *p= new CDIAGLOB();
			pDglob=1;
	p->Create(IDD_DISGLOB,NULL);

  m_ActivDm=FALSE;
	OnCancel();
	
}
/////////////////////////////////
void CDm::OnPlm() 
{
	UINT adr;

	CString s,st,st1,sym;

	UpdateData(TRUE);
	s=m_em;	
	

	s.TrimLeft(); s.TrimRight(); s.MakeUpper(); 
	if((last_select=="")&&(last_file=="")) 
		{
			//Beep(200,200); 
			return;
		}
	if(last_select=="")
	{
		st1.Format("%d",last_nom+1); st=last_file+":"+st1;
		if (NomToAdr( st,  adr))
		{
			//Beep(200,200); 
			return;
		}
	m_em=m_em+ " " +st; 
	UpdateData(FALSE);
	return;
	}
	else	// on line

	{
			sym=last_select;

	for(;;)
	{
		if(sym=="")
		{
			//Beep(200,200); 
			return;
		}
		char ch=sym.GetAt(0);
		if((ch=='$') ||(ch=='%')||(ch=='^')||(ch=='&')||(ch=='*')
			||(ch=='(') ||(ch==')') ||(ch=='-') ||(ch=='=')
			||(ch=='+') ||(ch=='|')||(ch=='\\') ||(ch=='[')
			||(isdigit(ch))||(ch==' ')
			||(ch==']') ||(ch=='{')||(ch=='}') ||(ch==';')
			||(ch=='"') ||(ch==':')||(ch=='\'') ||(ch==',')
			||(ch=='.') ||(ch=='/')||(ch=='<') ||(ch=='>')||(ch=='~'))
		{
			sym.SetAt(0,' '); sym.TrimLeft();
			continue;
		}
		break;
	}
	for(;;)
	{
		if(sym=="")
		{
			//Beep(200,200); 
			return;
		}
		int dd=sym.GetLength(); dd--;
		char ch=sym.GetAt(dd);
		if((ch=='$') ||(ch=='%')||(ch=='^')||(ch=='&')||(ch=='*')
			||(ch==' ')||(ch=='(') ||(ch==')') ||(ch=='-') ||(ch=='=')
			||(ch=='+') ||(ch=='|')||(ch=='\\') ||(ch=='[')
			||(ch==']') ||(ch=='{')||(ch=='}') ||(ch==';')
			||(ch=='"') ||(ch==':')||(ch=='\'') ||(ch==',')
			||(ch=='.') ||(ch=='/')||(ch=='<') ||(ch=='>')||(ch=='~'))
		{
			sym.SetAt(dd,' '); sym.TrimRight();
			continue;
		}
		break;
	}
			 st=last_file+":"+sym;
		if (NomToAdr( st,  adr))
		{
			//Beep(200,200); 
			return;
		}
	m_em=m_em+ " " +st; 
	UpdateData(FALSE);
	return;
	}	
}

void CDm::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	CEdit * ed = (CEdit*)GetDlgItem(IDC_EM);
	if(ed)
	{
		CRect r;
		ed->GetWindowRect(&r);
		CRect rect(6,6,cx-6,r.Height()+6);
		ed->MoveWindow(&rect);
	}	
}

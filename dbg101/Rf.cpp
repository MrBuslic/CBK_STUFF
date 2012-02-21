// Rf.cpp : implementation file
//

#include "stdafx.h"
#include "Ldbg.h"
#include "Rf.h"
#include "Dr.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern UINT prkom;
extern int prcommand;
extern HWND m_W;

CString str_regs="a0,a1,a2,a3,v0,v1,cause";
CDr* pDr=NULL;
extern BOOL m_ActivDr;
/////////////////////////////////////////////////////////////////////////////
// CRf dialog


CRf::CRf(CWnd* pParent /*=NULL*/)
	: CIMultiAccelDialog(CRf::IDD, pParent)
{
	//{{AFX_DATA_INIT(CRf)
	m_er = _T("");
	//}}AFX_DATA_INIT
}


void CRf::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CRf)
	DDX_Text(pDX, IDC_ER, m_er);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CRf, CDialog)
	//{{AFX_MSG_MAP(CRf)
	ON_BN_CLICKED(IDC_OKR, OnOkr)
	ON_WM_CLOSE()
	ON_COMMAND(ID_D_COPY, OnDCopy)
	ON_COMMAND(ID_D_CUT, OnDCut)
	ON_COMMAND(ID_D_PASTE, OnDPaste)

	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRf message handlers

BOOL CRf::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	m_er=str_regs; UpdateData(FALSE);
		return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CRf::OnOkr() 
{
	
	if(prkom || prcommand)
	{
			//Beep(200,300);//snat=7;

	return;
	}

	UpdateData(TRUE);
	str_regs=m_er;			
	CDr *p= new CDr();

			pDr=p;
	p->Create(IDD_DR,NULL);
	m_ActivDr=FALSE;
	OnCancel();

}

void CRf::OnClose() 
{
	CDialog::OnClose();
}

////////////////////////////////////////////////////
void CRf::OnDCopy() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Copy();
	
}

void CRf::OnDCut() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Cut();
	
}

void CRf::OnDPaste() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Paste();
	
}

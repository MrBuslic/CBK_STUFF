// Multi.cpp : implementation file
//

#include "stdafx.h"
#include "Ldbg.h"
#include "Multi.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMulti dialog
extern UINT adr_vib;
extern CString met_vib;
extern UINT multi_adr[];
extern CString multi_met[];
extern UINT mul_ind[];
extern UINT mul_tip[];
extern int multi_ind;
HWND hMulti;

CMulti::CMulti(CWnd* pParent /*=NULL*/)
	: CDialog(CMulti::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMulti)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CMulti::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMulti)
	DDX_Control(pDX, IDC_POINTS, m_points);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMulti, CDialog)
	//{{AFX_MSG_MAP(CMulti)
	ON_BN_DOUBLECLICKED(IDOK, OnDoubleclickedOk)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMulti message handlers

BOOL CMulti::OnInitDialog() 
{
	CString s;
	int i;
	CDialog::OnInitDialog();
		hMulti=m_hWnd;

	for (i=0;i<multi_ind;i++)
	{
		s.Format("%08X	",multi_adr[i]); s+=multi_met[i];
		if(mul_tip[i]==1) s+="\tglobals"; else s+="\tstatic";
		m_points.AddString(s);
	}
	m_points.SetCurSel(0); 
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CMulti::OnCancel() 
{
	met_vib="";		
	CDialog::OnCancel();
}

void CMulti::OnOK() 
{
int i=m_points.GetCurSel();
	met_vib=multi_met[i];
	adr_vib=multi_adr[i];
	mul_ind[0]=mul_ind[i];
	mul_tip[0]=mul_tip[i];

	CDialog::OnOK();
}

void CMulti::OnDoubleclickedOk() 
{
	OnOK();	
}

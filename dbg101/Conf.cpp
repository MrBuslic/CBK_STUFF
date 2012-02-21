// Conf.cpp : implementation file
//

#include "stdafx.h"
#include "Ldbg.h"
#include "Conf.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CConf dialog
 int on_byte=1;
 int on_model=0;
 UINT paus=10000;


CConf::CConf(CWnd* pParent /*=NULL*/)
	: CDialog(CConf::IDD, pParent)
{
	//{{AFX_DATA_INIT(CConf)
	m_edit = 0;
	//}}AFX_DATA_INIT
}


void CConf::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CConf)
	DDX_Control(pDX, IDC_POTOK, m_potok);
	DDX_Control(pDX, IDC_MOD, m_mod);
	DDX_Control(pDX, IDC_SIMV, m_simv);
	DDX_Control(pDX, IDC_NOMOD, m_nomod);
	DDX_Text(pDX, IDC_EDIT, m_edit);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CConf, CDialog)
	//{{AFX_MSG_MAP(CConf)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CConf message handlers

BOOL CConf::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_edit=paus;
	if(on_model) m_mod.SetCheck(TRUE); else m_nomod.SetCheck(TRUE);
	if(on_byte) m_simv.SetCheck(TRUE);else m_potok.SetCheck(TRUE);


	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CConf::OnOK() 
{
	UpdateData(TRUE); paus=m_edit;
	if(m_mod.GetCheck()) on_model=1; else on_model=0;
	if(m_simv.GetCheck()) on_byte=1; else on_byte=0;

	CDialog::OnOK();
}

// Model.cpp : implementation file
//

#include "stdafx.h"
#include "Ldbg.h"
#include "Model.h"
#include "TrModel.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CModel dialog
//extern void prmdi( CString priem);
extern CString priem;
extern CTrModel *pModel;
HWND hDmod;


CModel::CModel(CWnd* pParent /*=NULL*/)
	: CDialog(CModel::IDD, pParent)
{
	//{{AFX_DATA_INIT(CModel)
	m_zapr = _T("");
	m_otvet = _T("");
	//}}AFX_DATA_INIT
}


void CModel::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CModel)
	DDX_Text(pDX, IDC_ZAPR, m_zapr);
	DDX_Text(pDX, IDC_OTVET, m_otvet);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CModel, CDialog)
	//{{AFX_MSG_MAP(CModel)
	ON_BN_CLICKED(IDC_BOTV, OnBotv)
	ON_WM_CLOSE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CModel message handlers

void CModel::OnBotv() 
{
	UpdateData(TRUE);
//	priem=m_otvet;

}

void CModel::OnClose() 
{
	pModel=0;	
	CDialog::OnClose();
}

BOOL CModel::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	hDmod=m_hWnd;	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

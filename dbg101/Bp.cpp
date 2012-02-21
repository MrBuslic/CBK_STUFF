// Bp.cpp : implementation file
//

#include "stdafx.h"
#include "Ldbg.h"
#include "Bp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CBp dialog
#define WM_MDI2                      WM_APP+2
#define WM_MDI3                      WM_APP+3

typedef struct _m_bp{
	UINT pr;	//признаки
	UINT adr;
	UINT save;
	UINT count;
}M_BP;
extern CString direct,Errs,strmdi;
extern M_BP m_bp[];
extern CString ms_bp[];
extern UINT fpere(CString str);
extern CString out, out1;
extern HANDLE eDirective ;
extern CBp* pBp;
extern void prmdi(CString s);
HWND hBp;

CBp::CBp(CWnd* pParent /*=NULL*/)
	: CDialog(CBp::IDD, pParent)
{
	//{{AFX_DATA_INIT(CBp)
	//}}AFX_DATA_INIT
	m_hAccel = NULL;
}


void CBp::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CBp)
	DDX_Control(pDX, IDC_COMBP, m_combp);
	DDX_Control(pDX, IDC_DELBP, m_delbp);
	DDX_Control(pDX, IDC_DELALL, m_delall);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CBp, CDialog)
	//{{AFX_MSG_MAP(CBp)
	ON_WM_CLOSE()
	ON_MESSAGE(WM_MDI2, Onpr)
	ON_MESSAGE(WM_MDI3, Ondel)
	ON_BN_CLICKED(IDC_DELBP, OnDelbp)
	ON_BN_CLICKED(IDC_DELALL, OnDelall)
	ON_COMMAND(IDCANCEL, OnCancel)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBp message handlers

void CBp::OnClose() 
{
	pBp=0;	
	CDialog::OnClose();
}

BOOL CBp::OnInitDialog() 
{
	m_hAccel = ::LoadAccelerators(AfxGetResourceHandle(), MAKEINTRESOURCE(IDR_MAINFRAME));
	CDialog::OnInitDialog();
	hBp=m_hWnd;	
	
	for(int i=0;i<1000;i++)
	{
		if (m_bp[i].pr==0) continue;
		out.Format("%08X  ",m_bp[i].adr);
		if(m_bp[i].pr&1) out+="bp ";
			else out=out+"tb ";
			if(((m_bp[i].pr)&4)==4) out=out+ms_bp[i];
			m_combp.AddString(out);

	}
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
////////////////////////////////////////////////
///// wmdi=индекс в m_bp[]
LRESULT CBp::Onpr(WPARAM wmdi,LPARAM ) 
{
	int i=(int)wmdi;
		out.Format("%08X ",m_bp[i].adr);
		if(m_bp[i].pr&1) out+="bp ";
			else out=out+"tb ";
			if(((m_bp[i].pr)&4)==4) out=out+ms_bp[i];
			m_combp.AddString(out);
	return(0);
}

LRESULT CBp::Ondel(WPARAM ,LPARAM ) 
{
	m_combp.ResetContent();
	for(int i=0;i<1000;i++)
	{
		if (m_bp[i].pr==0) continue;
		out.Format("%08X  ",m_bp[i].adr);
		if(m_bp[i].pr&1) out+="bp ";
			else out=out+"tb ";
			if(((m_bp[i].pr)&4)==4) out=out+ms_bp[i];
			m_combp.AddString(out);

	}
	
	
	return(0);
}
void CBp::OnDelbp() 
{
	CString otl,s,s1;
	int i=m_combp.GetCurSel();
	if(i==(-1)) return;

	m_combp.GetText(i,s);
	m_combp.DeleteString(i);
	s1="0X"+s; 
	UINT d=fpere(s1);
	int j;
	for(j=0;j<1000;j++)
	{
		if(m_bp[j].adr==d) break;
	}
	if(m_bp[j].pr&4)
	{
		direct="DELETE "+ms_bp[j];
	}
	else{ direct="DELETE *";
	s1.Format("%0X",d);
	direct=direct+s1;}
	PulseEvent(eDirective);
	
}

void CBp::OnDelall() 
{
	m_combp.ResetContent();
	direct="DELETE ";
	PulseEvent(eDirective);
	
}
void CBp::OnCancel() 
{
	pBp=0;
	CDialog::OnCancel();
}

void CBp::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	
if(m_combp)
{	
		CRect r;
	CListBox * ed= (CListBox *)GetDlgItem(IDC_COMBP);
		ed->GetWindowRect(&r);
		CRect rect(70,1,cx,cy);
		m_combp.MoveWindow(&rect);
}	
	
}

BOOL CBp::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if (pMsg->message >= WM_KEYFIRST && pMsg->message <= WM_KEYLAST)
	{
		if (m_hAccel != NULL)
		{
			if (::TranslateAccelerator(/*m_hWnd*/AfxGetMainWnd()->m_hWnd, m_hAccel, pMsg))
				return TRUE;
		}
	}	
	
	return CDialog::PreTranslateMessage(pMsg);
}

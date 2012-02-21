// ChildFrm.cpp : implementation of the CChildFrame class
//

#include "stdafx.h"
#include "Ldbg.h"

#include "ChildFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CChildFrame

IMPLEMENT_DYNCREATE(CChildFrame, CMDIChildWnd)

BEGIN_MESSAGE_MAP(CChildFrame, CMDIChildWnd)
	//{{AFX_MSG_MAP(CChildFrame)
	ON_WM_SHOWWINDOW()
	ON_WM_CONTEXTMENU()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CChildFrame construction/destruction

CChildFrame::CChildFrame()
{
	// TODO: add member initialization code here
	
}

CChildFrame::~CChildFrame()
{
}

extern CLdbgApp theApp;
BOOL CChildFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs
	CRect rect;
	theApp.m_pMainWnd->GetClientRect(&rect);
	cs.cx = rect.Width()/2;
	cs.cy = rect.Height()/2 +50;

	return CMDIChildWnd::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CChildFrame diagnostics

#ifdef _DEBUG
void CChildFrame::AssertValid() const
{
	CMDIChildWnd::AssertValid();
}

void CChildFrame::Dump(CDumpContext& dc) const
{
	CMDIChildWnd::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CChildFrame message handlers
#include "Dima_Files\Type_Stend.h"
extern int Stend_Type;

void CChildFrame::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CString str;
	CRect rect;
	GetWindowText(str);
	theApp.m_pMainWnd->GetClientRect(&rect);
	if((str == "Results.txt")||(str == "Results"))
	{
		
		switch(Stend_Type)
		{
		case KIA101:
		case TNAR3K:
		case KIACBK:
		case ETTCBK:
		case NK1BCVMC:
		case NK1BVM:
		case NK1SVM:
		case TNACBK:
		case SCMVS:
		case KIAV4U:
//		case NOKV4U:
		case KIABVM:
		case KIABVMm:
		case KIABCVMS:
		case KIABCVMS01:
		case KIACBKR:
				{ShowWindow(SW_MAXIMIZE); break;}
		default:{MoveWindow(rect.Width()/2,0,rect.Width()/2,rect.Height()-150);}
		};
		//ShowWindow(SW_MAXIMIZE);
		//MoveWindow(0,0,rect.Width(),rect.Height()-150);
		

	}
	else
		MoveWindow(0,0,rect.Width()/2,rect.Height()-150);

	
	
	CMDIChildWnd::OnShowWindow(bShow, nStatus);	
}
BOOL CChildFrame::OnCreateClient(LPCREATESTRUCT, CCreateContext* pContext) 
{
	return m_wndSplitter.Create(this, 2, 2, CSize(30, 30), pContext);
}

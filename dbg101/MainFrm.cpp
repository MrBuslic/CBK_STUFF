// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "Ldbg.h"
#include "ComandBar.h"
#include "sopdbgDoc.h"
#include "LdbgView.h"
#include "editcmd.h"

#include "MainFrm.h"
#include "Multi.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMainFrame
#define WM_MDI19                      WM_APP+19
#define WM_MDI20                      WM_APP+20
#define WM_MDI30                   WM_APP+30
#define WM_MDI32                   WM_APP+32
#define WM_MDI188                      WM_APP+188
#define WM_MDI191                      WM_APP+191
#define WM_MDI38                      WM_APP+38
CString NewStrel,OldStrel;
DWORD OldFlag,NewFlag;
extern HWND m_W;
extern HWND m_W2;
extern HWND hCom;
extern int	open_write;
extern 	CMultiDocTemplate* pDocT;
extern UINT prkom;
extern int NomToAdr( CString str, UINT& adr);
extern int last_nom;
extern int kill_work;
extern CString last_file, last_select;
extern CLdbgDoc* doc;
extern CLdbgDoc* docdoc;
extern CComandBar *pCom;
extern CString direct,Errs,strmdi,strForBr,strForDel;

extern CEditView* ev;
extern CEditView* evdoc;
extern BOOL m_ActivAc;
extern void prmdier(CString);
extern void prmdi(CString);
extern UINT fpere(CString str);
extern CLdbgApp theApp;
extern CString fName, strmdi,str_fors,direct;
#define WM_MDI1                      WM_APP+1
#define WM_MDI5                      WM_APP+5
CMulti Ma;
BOOL IsFileExist(LPCTSTR fName);
IMPLEMENT_DYNAMIC(CMainFrame, CMDIFrameWnd)
BEGIN_MESSAGE_MAP(CMainFrame, CMDIFrameWnd)
	//{{AFX_MSG_MAP(CMainFrame)
	ON_WM_CREATE()
	ON_MESSAGE(WM_MDI1, Onprmdi)
	ON_MESSAGE(WM_MDI188, OnSetBreak)
	ON_MESSAGE(WM_MDI38, OnDelBreak)
	ON_MESSAGE(WM_MDI5, OnSstr)
	ON_MESSAGE(WM_MDI30, OnMulti)
	ON_MESSAGE(WM_MDI32, OnStrel)
	ON_COMMAND(ID_STEP_AC, OnStepAc)
	ON_UPDATE_COMMAND_UI(ID_STEP_AC, OnUpdateStepAc)
	ON_UPDATE_COMMAND_UI(ID_NEXT_AC, OnUpdateNextAc)
	ON_COMMAND(ID_NEXT_AC, OnNextAc)
	ON_UPDATE_COMMAND_UI(ID_GOCURAC, OnUpdateGocurac)
	ON_COMMAND(ID_BR, OnBrea)
	//}}AFX_MSG_MAP
	// Global help commands
	//ON_COMMAND(ID_HELP_FINDER, CMDIFrameWnd::OnHelpFinder)
	//ON_COMMAND(ID_HELP, CMDIFrameWnd::OnHelp)
	//ON_COMMAND(ID_CONTEXT_HELP, CMDIFrameWnd::OnContextHelp)
	//ON_COMMAND(ID_DEFAULT_HELP, CMDIFrameWnd::OnHelpFinder)
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_EDIT_INDICATOR_POSITION,
    ID_INDICATOR_OVR,
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
	ID_EDIT_INDICATOR_READ
};


/////////////////////////////////////////////////////////////////////////////
// CMainFrame construction/destruction

CMainFrame::CMainFrame()
{
	// TODO: add member initialization code here
	
}

CMainFrame::~CMainFrame()
{
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	if (!m_wndToolBar.Create(this) ||
		!m_wndToolBar.LoadToolBar(IDR_MAINFRAME))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}

	if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,
		  sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("Failed to create status bar\n");
		return -1;      // fail to create
	}

	// TODO: Remove this if you don't want tool tips or a resizeable toolbar
	m_wndToolBar.SetBarStyle(m_wndToolBar.GetBarStyle() |
		CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC);

	// TODO: Delete these three lines if you don't want the toolbar to
	//  be dockable
	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndToolBar);

	return 0;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CMDIFrameWnd::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CMainFrame diagnostics

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CMDIFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CMDIFrameWnd::Dump(dc);
}

#endif //_DEBUG

#include <memory>
/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers
int prn=0;
LRESULT CMainFrame::Onprmdi(WPARAM ,LPARAM ) 
{
	CString s;
	int len;

	open_write=1;

	
	doc=(CLdbgDoc*)theApp.OpenDocumentFile(fName);
	if(!doc) {
			open_write=0;
	return(1);
	}

	POSITION pos=doc->GetFirstViewPosition();
	CLdbgView* pV=(CLdbgView*)doc->GetNextView(pos);
	pV->SetTabSize(2);
	len=strmdi.GetLength();
	if(((strmdi.GetAt(0)!='\n')&&(prn==0))||(strmdi.GetAt(0)=='#'))
	strmdi="\n"+strmdi;
	strmdi.Replace("\n","\r\n");
	strmdi.Replace("\r\r","\r");
	if((len>0) && (strmdi.GetAt(len-1)!='\n')&&(strmdi.GetAt(len-1)!='\r')) prn=0;else prn=1;

	int x, y;
	int lnCnt = pV->GetLineCount();
	int lnLen = pV->m_pTextBuffer->GetLineLength(lnCnt-1);

	//wchar_t* temp_buf = reinterpret_cast<wchar_t*>(strmdi.GetBuffer());
	//int buf_len = wcslen(temp_buf);
	//std::auto_ptr<char> s_buf = std::auto_ptr<char>(new char[buf_len + 1]);

	//::MultiByteToWideChar(1251, MB_COMPOSITE,	strmdi.GetBuffer(), strmdi.GetLength(), temp_buf, strmdi.GetLength());
	//wcstombs(s_buf.get(), temp_buf, buf_len);
	//swprintf(temp_buf, L"%S", );
	//pV->m_pTextBuffer->InsertText(pV,lnCnt-1,lnLen ,s_buf.get() /*temp_buf*/, y, x, CE_ACTION_PASTE); //	[JRT]
	pV->m_pTextBuffer->InsertText(pV,lnCnt-1,lnLen , strmdi, y, x, CE_ACTION_PASTE); //	[JRT]
	CPoint ptCursorPos(0,y);
	pV->m_pTextBuffer->SetModified(TRUE);
	pV->RedrawWindow();
	pV->EnsureVisible(ptCursorPos);

	open_write=0;
	return(0);
}

LRESULT CMainFrame::OnSstr(WPARAM ,LPARAM ) 
{
	CString selt,snam,otl, snam1,st;
		POSITION posdoc=pDocT->GetFirstDocPosition( ) ;

	if(posdoc!=NULL) 
	{
	}
	 NewStrel=str_fors;
::SendMessage(m_W,WM_MDI32,0,0);
	return(0);
}




void CMainFrame::OnStepAc() 
{

	direct="step";
			::SendMessage(hCom,WM_MDI19,0,0);


}

void CMainFrame::OnUpdateStepAc(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ActivAc);
	
}

void CMainFrame::OnUpdateNextAc(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ActivAc);
	
}

void CMainFrame::OnNextAc() 
{
	direct="next";
			::SendMessage(hCom,WM_MDI19,0,0);
	
}

void CMainFrame::OnUpdateGocurac(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ActivAc);
	
}
LRESULT CMainFrame::OnSetBreak(WPARAM ,LPARAM ) 
{
	int lnom,len;
	CString fil,s,st;
	char ch;
	
	s=strForBr;
	if(s=="") return 1;
	int n=s.ReverseFind(':');
	fil=s.Left(n);
	len=s.GetLength();
	st=s.Right(len-n-1);
	ch=st.GetAt(0);
	if(!isdigit(ch)) return 1;
	lnom=fpere(st);
		if(!IsFileExist(fil)) 
		return 1;

		doc=(CLdbgDoc*)theApp.OpenDocumentFile(fil);
	POSITION pos=doc->GetFirstViewPosition();
	CLdbgView* pV=(CLdbgView*)doc->GetNextView(pos);
	pV->m_pTextBuffer->SetLineFlag(lnom-1,LF_BREAKPOINT,TRUE,FALSE);
	pV->UpdateView(NULL,NULL,UPDATE_RESET);
	CPoint pt;
	pt.x=0; pt.y=lnom-1;
	
		pV->EnsureVisible(pt);

	pV->RedrawWindow();

return 0;
}///////////////////////////
LRESULT CMainFrame::OnDelBreak(WPARAM ,LPARAM ) 
{
	int lnom,len;
	CString fil,s,st;
	char ch;
	DWORD NewFl;
	
	s=strForDel;
	if(s=="") return 1;
	int n=s.ReverseFind(':');
	fil=s.Left(n);
	len=s.GetLength();
	st=s.Right(len-n-1);
	ch=st.GetAt(0);
	if(!isdigit(ch)) return 1;
	lnom=fpere(st);
	if(!IsFileExist(fil)) 
		return 1;

		doc=(CLdbgDoc*)theApp.OpenDocumentFile(fil);
	POSITION pos=doc->GetFirstViewPosition();
	CLdbgView* pV=(CLdbgView*)doc->GetNextView(pos);
	NewFl=pV->m_pTextBuffer->GetLineFlags(lnom-1);

	NewFl=NewFl&(~0x00020000L);
	pV->m_pTextBuffer->SetLineFlag(lnom-1,LF_BREAKPOINT,FALSE,FALSE);
	if(NewFl)
	pV->m_pTextBuffer->SetLineFlag(lnom-1,LF_EXECUTION,TRUE,TRUE);
	pV->UpdateView(NULL,NULL,UPDATE_RESET);
	CPoint pt;
	pt.x=0; pt.y=lnom-1;
	
		pV->EnsureVisible(pt);

	pV->RedrawWindow();

return 0;
}
LRESULT CMainFrame::OnStrel(WPARAM ,LPARAM ) 
{
	int lnom,len;
	CString fil,s,st;
	char ch;
	
	s=OldStrel;
	if(s!="")
	{
		int n=s.ReverseFind(':');
	fil=s.Left(n);
	len=s.GetLength();
	st=s.Right(len-n-1);
	ch=st.GetAt(0);
	if(!isdigit(ch)) return 1;
	lnom=fpere(st);
	if(!IsFileExist(fil))
		return 1;

		doc=(CLdbgDoc*)theApp.OpenDocumentFile(fil);
	POSITION pos=doc->GetFirstViewPosition();
	CLdbgView* pV=(CLdbgView*)doc->GetNextView(pos);
	OldFlag =pV->m_pTextBuffer->GetLineFlags(lnom-1);
	if(OldFlag==0) 	pV->m_pTextBuffer->SetLineFlag(lnom-1,LF_EXECUTION,FALSE,TRUE);
	else
	if (OldFlag&0x00020000L)	pV->m_pTextBuffer->SetLineFlag(lnom-1,LF_BREAKPOINT,TRUE,TRUE);
	if (OldFlag&0x00010000L)	pV->m_pTextBuffer->SetLineFlag(lnom-1,LF_EXECUTION,TRUE,TRUE);
	pV->UpdateView(NULL,NULL,UPDATE_RESET);
	CPoint pt;
	pt.x=0; pt.y=lnom-1;
	
		pV->EnsureVisible(pt);

	pV->RedrawWindow();
	}
	s=NewStrel;
	if(s!="") 
	{
	int	n=s.ReverseFind(':');
	fil=s.Left(n);
	len=s.GetLength();
	st=s.Right(len-n-1);
	ch=st.GetAt(0);
	if(!isdigit(ch)) return 1;
	lnom=fpere(st);

		if(!IsFileExist(fil)) 
		return 1;
	doc=(CLdbgDoc*)theApp.OpenDocumentFile(fil);
	POSITION	pos=doc->GetFirstViewPosition();
	CLdbgView* pV=(CLdbgView*)doc->GetNextView(pos);
	NewFlag=pV->m_pTextBuffer->GetLineFlags(lnom-1);
	pV->m_pTextBuffer->SetLineFlag(lnom-1,LF_EXECUTION,TRUE,TRUE);
	pV->UpdateView(NULL,NULL,UPDATE_RESET);
	CPoint pt;
	pt.x=0;// pt.y=lnom-1;
	if(int count=pV->m_pTextBuffer->GetLineCount()>(lnom+5)) pt.y=lnom+5;
	else pt.y=lnom-1;
	
		pV->EnsureVisible(pt);

	pV->RedrawWindow();

	OldStrel=NewStrel;
	OldFlag=NewFlag;
	}
	return 0;
}
BOOL IsFileExist(LPCTSTR fName)
{
	return ::GetFileAttributes(fName)!=DWORD(-1);
} 

void CMainFrame::OnBrea() 
{
	UINT adr;
	CString s,st1,st;
	if(!IsFileExist(last_file)) 
		return ;

	doc=(CLdbgDoc*)theApp.OpenDocumentFile(last_file);
	POSITION pos=doc->GetFirstViewPosition();
	ev=(CEditView*)doc->GetNextView(pos);
	CEdit &a=ev->GetEditCtrl();//last_file=s1;
	last_nom=a.LineFromChar();
	if((last_select=="")&&(last_file==""))
		{
			//Beep(200,200); return;
		}
		st1.Format("%d",last_nom+1); st=last_file+":"+st1;
		if (NomToAdr( st,  adr))
		{
			//Beep(200,200); return;
		}
		direct="break";
	direct=direct+ " " +st;
	::SendMessage(hCom,WM_MDI19,0,0);
	
	
}


LRESULT CMainFrame::OnMulti(WPARAM ,LPARAM ) 
{
	CMulti*	pDr=&Ma;

	Ma.DoModal();
	return(0);
}


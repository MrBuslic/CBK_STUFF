// LdbgView.cpp : implementation of the CLdbgView class
//

#include "stdafx.h"
#include "Ldbg.h"

#include "sopdbgDoc.h"
#include "LdbgView.h"
#include "MainFrm.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#define WM_MDI19                      WM_APP+19
#define WM_MDI20                      WM_APP+20
#define WM_MDI188                      WM_APP+188
#define WM_MDI191                      WM_APP+191
#define WM_MDI38                      WM_APP+38


typedef struct _m_bp{
	UINT pr;	//признаки
	UINT adr;
	UINT save;
	UINT count;
}M_BP;
extern M_BP m_bp[];
extern CString ms_bp[];
extern int NomToAdr( CString str, UINT& adr);
extern CLdbgApp theApp;
extern HWND hCom;
extern CEditView* ev;
extern CLdbgDoc* doc;
extern CString str_fors;
extern UINT fpere(CString str);
extern CString fName,direct;
extern CString last_file, last_select;
extern int last_nom;
extern HWND m_W;
extern BOOL IsFileExist(LPCTSTR fName);
extern void prmdi(CString str);
CString direct,Errs,strmdi,strForBr,strForDel;
int open_write=0;
int kill_work=0;
/////////////////////////////////////////////////////////////////////////////
// CLdbgView

#define WM_MDI1                      WM_APP+1
#define WM_MDI19                      WM_APP+19

IMPLEMENT_DYNCREATE(CLdbgView, CCrystalEditView)

BEGIN_MESSAGE_MAP(CLdbgView, CCrystalEditView)
	//{{AFX_MSG_MAP(CLdbgView)
	ON_WM_SHOWWINDOW()
	ON_WM_KILLFOCUS()
	ON_COMMAND(ID_GOCUR, OnGocur)
	ON_COMMAND(ID_BR, OnBre)
	ON_COMMAND(ID_TBR, OnTbr)
	ON_COMMAND(ID_DE, OnDe)
	ON_COMMAND(ID_RES, OnRes)
	ON_WM_CONTEXTMENU()
	ON_WM_SETFOCUS()
	//}}AFX_MSG_MAP
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CCrystalEditView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CCrystalEditView::OnFilePrint)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLdbgView construction/destruction

CLdbgView::CLdbgView()
{

}

CLdbgView::~CLdbgView()
{
}

BOOL CLdbgView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	BOOL bPreCreated = CCrystalEditView::PreCreateWindow(cs);

//	cs.style &= ~(ES_AUTOHSCROLL|WS_HSCROLL);	// Enable word-wrapping

			return bPreCreated;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
// CLdbgView diagnostics

#ifdef _DEBUG
void CLdbgView::AssertValid() const
{
	//return; // FIXME!
	CCrystalEditView::AssertValid();
}

void CLdbgView::Dump(CDumpContext& dc) const
{
	CCrystalEditView::Dump(dc);
}

CLdbgDoc* CLdbgView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CLdbgDoc)));
	return (CLdbgDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CLdbgView message handlers
CCrystalTextBuffer *CLdbgView::LocateTextBuffer()
{
	return &GetDocument()->m_xTextBuffer;
}



void CLdbgView::OnKillFocus(CWnd* pNewWnd) 
{
	CCrystalEditView::OnKillFocus(pNewWnd);

	CPoint p1,p2,p3;
	CWnd wn;
	CString otl,s,s1,sel,s2,s3;
	int n,k;
	char buf[200], *pc;

	pc=&buf[0];
	doc=(CLdbgDoc*)GetDocument( );
	s1=doc->GetPathName();
	s2=s1;n=s2.ReverseFind('\\');k=s2.GetLength();
	s3=s2.Right(k-n-1);s3.MakeLower();
	if((s3=="results.txt")||(s3=="results")) return;
	last_file=s1;
	CPoint pt = GetCursorPos();
	last_nom=pt.y;
	GetSelection(p1, p2);
	if(p1==p2)
	{
		last_select="";
		return;
	}
	GetText( p1, p2, sel);
	sel.TrimLeft();sel.TrimRight();
	last_select=sel;
}
//////////////////////////////////////////////////////////////////////


void CLdbgView::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CCrystalEditView::OnShowWindow(bShow, nStatus);
	
}
void CLdbgView::OnInitialUpdate() 
{
	CCrystalEditView::OnInitialUpdate();

	SetFont(GetDocument()->m_lf);
	OnRes();
}
void CLdbgView::OnGocur() 
{

	CString s,st1,st;
	UINT adr;
if(last_file=="") return;
	if(!IsFileExist(last_file))
		return ;

	doc=(CLdbgDoc*)theApp.OpenDocumentFile(last_file);
//	POSITION pos=doc->GetFirstViewPosition();
doc->GetFirstViewPosition();
	CPoint pt = GetCursorPos();
	last_nom=pt.y;
		st1.Format("%d",last_nom+1); st=last_file+":"+st1;
		if (NomToAdr( st,  adr))
		{
			Beep(200,200); return;
		}
		direct="tbreak";
	direct=direct+ " " +st; 
	direct=direct+"; continue";

	::SendMessage(hCom,WM_MDI19,0,0);
	
}

void CLdbgView::OnBre() 
{
	CString s,st1,st;
	UINT adr;
	if(last_file=="") return;
	if(!IsFileExist(last_file))
		return ;

	doc=(CLdbgDoc*)theApp.OpenDocumentFile(last_file);
	POSITION pos=doc->GetFirstViewPosition();
	CPoint pt = GetCursorPos();
	last_nom=pt.y;
		st1.Format("%d",last_nom+1); st=last_file+":"+st1;
		if (NomToAdr( st,  adr))
		{
			Beep(200,200); return;
		}
		direct="break";
	direct=direct+ " " +st; 
	::SendMessage(hCom,WM_MDI19,0,0);
	
}

void CLdbgView::OnTbr() 
{
	CString s,st1,st;
	UINT adr;
	if(last_file=="") return;
	if(!IsFileExist(last_file))
		return ;

	doc=(CLdbgDoc*)theApp.OpenDocumentFile(last_file);
	POSITION pos=doc->GetFirstViewPosition();
	CPoint pt = GetCursorPos();
	last_nom=pt.y;
		st1.Format("%d",last_nom+1); st=last_file+":"+st1;
		if (NomToAdr( st,  adr))
		{
			Beep(200,200); return;
		}
		direct="tbreak";
	direct=direct+ " " +st; 
	::SendMessage(hCom,WM_MDI19,0,0);
	
}

void CLdbgView::OnDe() 
{
	CString s,st1,st;
	UINT adr;
	if(last_file=="") return;
	if(!IsFileExist(last_file))
		return ;
	doc=(CLdbgDoc*)theApp.OpenDocumentFile(last_file);
	POSITION pos=doc->GetFirstViewPosition();
	CPoint pt = GetCursorPos();
	last_nom=pt.y;
		st1.Format("%d",last_nom+1); st=last_file+":"+st1;
		if (NomToAdr( st,  adr))
		{
			Beep(200,200); return;
		}
		direct="delete";
	direct=direct+ " " +st; 
	::SendMessage(hCom,WM_MDI19,0,0);
	
}
////////////////////////////////////////
void CLdbgView::OnRes() 
{
		CString s,s2;
	int i;

	for (i=0;i<1000;i++)
	{
		if(m_bp[i].pr==0) continue;
		if(!(m_bp[i].pr&4)) continue;
		s=ms_bp[i]; 
		int in4=s.ReverseFind(':');
		UCHAR ch=s.GetAt(in4+1);
		if(!isdigit(ch)) continue;
		s2=s.Left(in4);
	doc=(CLdbgDoc*)GetDocument( );
	CString	s1=doc->GetPathName();
	int otv=s2.CompareNoCase( s1); 
	if(otv) continue;
	strForBr=s;
			::SendMessage(m_W,WM_MDI188,0,0);

	continue;
	
	}
	
}

void CLdbgView::OnContextMenu(CWnd*, CPoint point) 
{
	CMenu menu;
	menu.LoadMenu(IDR_EDIT_MENU);
	menu.GetSubMenu(0)->TrackPopupMenu(TPM_LEFTALIGN |TPM_RIGHTBUTTON,
		point.x,point.y, AfxGetMainWnd());

}

void CLdbgView::OnSetFocus(CWnd* pOldWnd) 
{
	CCrystalEditView::OnSetFocus(pOldWnd);
	
	CPoint p1,p2,p3;
	CWnd wn;
	CString otl,s,s1,sel,s2,s3;
	int n,k;
	char buf[200], *pc;

	pc=&buf[0];
	doc=(CLdbgDoc*)GetDocument( );
	s1=doc->GetPathName();
	s2=s1;n=s2.ReverseFind('\\');k=s2.GetLength();
	s3=s2.Right(k-n-1);s3.MakeLower();
	if((s3=="results.txt")||(s3=="results")) return;
		last_select="";
		return;
}

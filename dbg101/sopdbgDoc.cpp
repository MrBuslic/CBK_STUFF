// LdbgDoc.cpp : implementation of the CLdbgDoc class
//

#include "stdafx.h"
#include "Ldbg.h"

#include "sopdbgDoc.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLdbgDoc
extern CString DefaultDir,SystemDir;

IMPLEMENT_DYNCREATE(CLdbgDoc, CDocument)

BEGIN_MESSAGE_MAP(CLdbgDoc, CDocument)
	//{{AFX_MSG_MAP(CLdbgDoc)
	ON_COMMAND(ID_FILE_SAVE_AS, OnFileSaveAs)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLdbgDoc construction/destruction

CLdbgDoc::CLdbgDoc(): m_xTextBuffer(this)
{
	// TODO: add one-time construction code here

	//	Initialize LOGFONT structure
	memset(&m_lf, 0, sizeof(m_lf));
	m_lf.lfWeight = FW_NORMAL;
	m_lf.lfCharSet = ANSI_CHARSET;
	m_lf.lfOutPrecision = OUT_DEFAULT_PRECIS;
	m_lf.lfClipPrecision = CLIP_DEFAULT_PRECIS;
	m_lf.lfQuality = DEFAULT_QUALITY;
	m_lf.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
	strcpy(m_lf.lfFaceName, "Courier");
}

CLdbgDoc::~CLdbgDoc()
{
}

BOOL CLdbgDoc::OnNewDocument()
{

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)
	if (!CDocument::OnNewDocument())
		return FALSE;

	m_xTextBuffer.InitNew();
	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
void CLdbgDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
	}
}

/////////////////////////////////////////////////////////////////////////////
// CLdbgDoc diagnostics

#ifdef _DEBUG
void CLdbgDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CLdbgDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CLdbgDoc commands

void CLdbgDoc::OnFileSaveAs() 
{
CDocument::OnFileSaveAs();
	SetCurrentDirectory( LPCTSTR (DefaultDir ));
	
}

extern CString SystemDir, StartTimestamp;
CString CLdbgDoc::SaveLog()
{
	CString startlines;
	if (m_xTextBuffer.GetLineCount()<2) 
		return "";

	m_xTextBuffer.GetText(0, 0, min(m_xTextBuffer.GetLineCount(), 1), 0, startlines);
    if (startlines.Find("Протокол") == -1)
		return "";

	CString fname = SystemDir+"\\Logs\\"+StartTimestamp;
	m_xTextBuffer.SaveToFile(fname);
	//MessageBox(NULL, fname.GetBuffer(), "Saved!", 32);
	//prmdi(fname);
	return fname;
};

void CLdbgDoc::OnCloseDocument()
{
	SaveLog();
	CDocument::OnCloseDocument();
}

////////////////////////////////////////
void CLdbgDoc::DeleteContents() 
{
	CDocument::DeleteContents();

	m_xTextBuffer.FreeAll();
}

BOOL CLdbgDoc::OnOpenDocument(LPCTSTR lpszPathName) 
{
	CString s1,s2,s;
	if (!CDocument::OnOpenDocument(lpszPathName))
		return FALSE;
	
	BOOL a= m_xTextBuffer.LoadFromFile(lpszPathName);
	 return a;
}

BOOL CLdbgDoc::OnSaveDocument(LPCTSTR lpszPathName) 
{
	m_xTextBuffer.SaveToFile(lpszPathName);
	return TRUE;	//	Note - we didn't call inherited member!
}
////////////////////////////////////////////////////////////
void CLdbgDoc::OnReadOnly() 
{
	if (! m_xTextBuffer.GetReadOnly())
	{
		m_xTextBuffer.SetReadOnly(TRUE);
		AfxMessageBox("Document now read-only!");
	}
	else
		m_xTextBuffer.SetReadOnly(FALSE);
}
void CLdbgDoc::OnUpdateReadOnly(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_xTextBuffer.GetReadOnly());
}
//////////////////////////////////////////////////////

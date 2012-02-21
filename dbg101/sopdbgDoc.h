// LdbgDoc.h : interface of the CLdbgDoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_LDBGDOC_H__4A5C1AFF_1E44_11D3_8FE1_00605204D67A__INCLUDED_)
#define AFX_LDBGDOC_H__4A5C1AFF_1E44_11D3_8FE1_00605204D67A__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "CCrystalTextBuffer.h"

class CLdbgDoc : public CDocument
{
protected: // create from serialization only
	CLdbgDoc();
	DECLARE_DYNCREATE(CLdbgDoc)

// Attributes
public:

// Operations
public:
	class CSampleTextBuffer : public CCrystalTextBuffer
	{
	private:
		CLdbgDoc *m_pOwnerDoc;
	public:
		CSampleTextBuffer(CLdbgDoc *pDoc) { m_pOwnerDoc = pDoc; };
		virtual void SetModified(BOOL bModified = TRUE)
			{ m_pOwnerDoc->SetModifiedFlag(bModified); };
	};

	CSampleTextBuffer m_xTextBuffer;
	LOGFONT m_lf;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLdbgDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	virtual void DeleteContents();
	virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
	virtual BOOL OnSaveDocument(LPCTSTR lpszPathName);
	virtual void OnCloseDocument();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CLdbgDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CLdbgDoc)
	afx_msg void OnReadOnly();
	afx_msg void OnUpdateReadOnly(CCmdUI* pCmdUI);
	afx_msg void OnFileSaveAs();
	afx_msg CString SaveLog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LDBGDOC_H__4A5C1AFF_1E44_11D3_8FE1_00605204D67A__INCLUDED_)

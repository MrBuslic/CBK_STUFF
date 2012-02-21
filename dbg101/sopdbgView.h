// LdbgView.h : interface of the CLdbgView class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_LDBGVIEW_H__4A5C1B01_1E44_11D3_8FE1_00605204D67A__INCLUDED_)
#define AFX_LDBGVIEW_H__4A5C1B01_1E44_11D3_8FE1_00605204D67A__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

class CLdbgView : public CEditView
{
protected: // create from serialization only
	CLdbgView();
	DECLARE_DYNCREATE(CLdbgView)

// Attributes
public:
	CLdbgDoc* GetDocument();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLdbgView)
	public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CLdbgView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CLdbgView)
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnSetfocus();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in LdbgView.cpp
inline CLdbgDoc* CLdbgView::GetDocument()
   { return (CLdbgDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LDBGVIEW_H__4A5C1B01_1E44_11D3_8FE1_00605204D67A__INCLUDED_)

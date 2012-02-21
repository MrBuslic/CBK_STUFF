// MainFrm.h : interface of the CMainFrame class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_MAINFRM_H__4A5C1AFB_1E44_11D3_8FE1_00605204D67A__INCLUDED_)
#define AFX_MAINFRM_H__4A5C1AFB_1E44_11D3_8FE1_00605204D67A__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
#include "afxmt.h"

#define MainFrameParent CMRCMDIFrameWndSizeDock
class CMainFrame : public CMRCMDIFrameWndSizeDock//CMDIFrameWnd
{
	DECLARE_DYNAMIC(CMainFrame)
public:
	CMainFrame();

// Attributes
public:
CCriticalSection CRS;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMainFrame)
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // control bar embedded members
	CStatusBar  m_wndStatusBar;
	CToolBar    m_wndToolBar;

// Generated message map functions
protected:
	//{{AFX_MSG(CMainFrame)
	afx_msg LRESULT Onprmdi(WPARAM wmdi,LPARAM lmdi);
	afx_msg LRESULT OnSetBreak(WPARAM wmdi,LPARAM lmdi);
	afx_msg LRESULT OnDelBreak(WPARAM wmdi,LPARAM lmdi);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg LRESULT OnSstr(WPARAM wmdi,LPARAM lmdi);
	afx_msg LRESULT OnMulti(WPARAM wmdi,LPARAM lmdi);
	afx_msg LRESULT OnStrel(WPARAM wmdi,LPARAM lmdi);
	afx_msg void OnStepAc();
	afx_msg void OnUpdateStepAc(CCmdUI* pCmdUI);
	afx_msg void OnUpdateNextAc(CCmdUI* pCmdUI);
	afx_msg void OnNextAc();
	afx_msg void OnUpdateGocurac(CCmdUI* pCmdUI);
	afx_msg void OnBrea();
//	afx_msg void OnGocurac();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MAINFRM_H__4A5C1AFB_1E44_11D3_8FE1_00605204D67A__INCLUDED_)

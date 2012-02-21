#if !defined(AFX_DR_H__704C6DA3_98EE_11D3_9039_00605204D67A__INCLUDED_)
#define AFX_DR_H__704C6DA3_98EE_11D3_9039_00605204D67A__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Dr.h : header file
//
#include"listeditview.h"

/////////////////////////////////////////////////////////////////////////////
// CDr dialog

class CDr : public CIMultiAccelDialog
{
// Construction
public:
	void Resize();
	CDr(CWnd* pParent = NULL);   // standard constructor
	CListEditView	m_list;
	CFont m_font;

	int top_ind;

// Dialog Data
	//{{AFX_DATA(CDr)
	enum { IDD = IDD_DR };
//	CListBox	m_list;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDr)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDr)
	afx_msg void OnClose();
	afx_msg void OnCancel();
	virtual BOOL OnInitDialog();
	afx_msg LRESULT OnDisM(WPARAM wmdi,LPARAM lmdi);
	afx_msg LRESULT OnDifM(WPARAM wmdi,LPARAM lmdi);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnDestroy();
	afx_msg void OnDCopy();
	afx_msg void OnDCut();
	afx_msg void OnDPaste();

	//}}AFX_MSG
public:
LRESULT OnDis(WPARAM wmdi,LPARAM lmdi);
LRESULT OnDif(WPARAM wmdi,LPARAM lmdi);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DR_H__704C6DA3_98EE_11D3_9039_00605204D67A__INCLUDED_)

#if !defined(AFX_DISM_H__D5740794_A63C_11D3_9044_00605204D67A__INCLUDED_)
#define AFX_DISM_H__D5740794_A63C_11D3_9044_00605204D67A__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Dism.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDism dialog

class CDism : public CDialog
{
// Construction
public:
	CDism(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDism)
	enum { IDD = IDD_DIALOG2 };
	CListBox	m_listm;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDism)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDism)
	virtual void OnCancel();
	afx_msg void OnClose();
	virtual BOOL OnInitDialog();
	afx_msg LRESULT OnDis(WPARAM wmdi,LPARAM lmdi);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DISM_H__D5740794_A63C_11D3_9044_00605204D67A__INCLUDED_)

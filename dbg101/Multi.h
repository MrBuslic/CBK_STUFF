#if !defined(AFX_MULTI_H__A715EFF3_355B_11D4_90D1_00605204D67A__INCLUDED_)
#define AFX_MULTI_H__A715EFF3_355B_11D4_90D1_00605204D67A__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Multi.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMulti dialog

class CMulti : public CDialog
{
// Construction
public:
	CMulti(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CMulti)
	enum { IDD = IDD_MULTI };
	CListBox	m_points;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMulti)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMulti)
	virtual BOOL OnInitDialog();
	virtual void OnCancel();
	virtual void OnOK();
	afx_msg void OnDoubleclickedOk();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MULTI_H__A715EFF3_355B_11D4_90D1_00605204D67A__INCLUDED_)

#if !defined(AFX_DM_H__D5740793_A63C_11D3_9044_00605204D67A__INCLUDED_)
#define AFX_DM_H__D5740793_A63C_11D3_9044_00605204D67A__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Dm.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDm dialog

class CDm : public CDialog
{
// Construction
public:
	CDm(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDm)
	enum { IDD = IDD_MF };
	CString	m_em;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDm)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDm)
	virtual BOOL OnInitDialog();
	afx_msg void OnOkm();
	afx_msg void OnPlm();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DM_H__D5740793_A63C_11D3_9044_00605204D67A__INCLUDED_)

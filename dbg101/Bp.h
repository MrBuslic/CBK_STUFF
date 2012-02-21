#if !defined(AFX_BP_H__06B43A83_2E28_11D3_8FEE_00605204D67A__INCLUDED_)
#define AFX_BP_H__06B43A83_2E28_11D3_8FEE_00605204D67A__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Bp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CBp dialog

class CBp : public CDialog
{
// Construction
public:
	CBp(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CBp)
	enum { IDD = IDD_SBP };
	CListBox	m_combp;
	CButton	m_bpoint;
	CButton	m_tbp;
	CButton	m_delbp;
	CButton	m_delall;
	//}}AFX_DATA
	HACCEL	m_hAccel;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBp)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CBp)
	afx_msg void OnClose();
	afx_msg void OnCancel();
	virtual BOOL OnInitDialog();
	afx_msg LRESULT Onpr(WPARAM wmdi,LPARAM lmdi);
	afx_msg LRESULT Ondel(WPARAM wmdi,LPARAM lmdi);
	afx_msg void OnDelbp();
	afx_msg void OnDelall();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BP_H__06B43A83_2E28_11D3_8FEE_00605204D67A__INCLUDED_)

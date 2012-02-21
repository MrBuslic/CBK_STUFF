#if !defined(AFX_DIADMA_H__E90F4C83_B207_11D3_904E_00605204D67A__INCLUDED_)
#define AFX_DIADMA_H__E90F4C83_B207_11D3_904E_00605204D67A__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Diadma.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDiadma dialog

class CDiadma : public CIMultiAccelDialog
{
// Construction
public:
	CDiadma(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDiadma)
	enum { IDD = IDD_DIADMA };
	CString	m_edita;
	CString	m_editd;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDiadma)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDiadma)
	afx_msg void OnClose();
	afx_msg LRESULT OnM(WPARAM wmdi,LPARAM lmdi);
	afx_msg void OnRN();
	afx_msg void OnPrN();
	afx_msg void OnWN();
	afx_msg void OnPwN();
	afx_msg void OnPusk();
	virtual BOOL OnInitDialog();
	afx_msg void OnDCopy();
	afx_msg void OnDCut();
	afx_msg void OnDPaste();

	//}}AFX_MSG
public:
	 void OnR();
	 void OnPr();
	 void OnW();
	 void OnPw();

	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIADMA_H__E90F4C83_B207_11D3_904E_00605204D67A__INCLUDED_)

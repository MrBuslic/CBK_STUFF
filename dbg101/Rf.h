#if !defined(AFX_RF_H__3A6676F3_98E1_11D3_9038_00605204D67A__INCLUDED_)
#define AFX_RF_H__3A6676F3_98E1_11D3_9038_00605204D67A__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Rf.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CRf dialog

class CRf : public CIMultiAccelDialog
{
// Construction
public:
	CRf(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CRf)
	enum { IDD = IDD_RF };
	CString	m_er;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRf)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CRf)
	virtual BOOL OnInitDialog();
	afx_msg void OnOkr();
	afx_msg void OnClose();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDCopy();
	afx_msg void OnDCut();
	afx_msg void OnDPaste();

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_RF_H__3A6676F3_98E1_11D3_9038_00605204D67A__INCLUDED_)

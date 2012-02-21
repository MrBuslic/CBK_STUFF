#if !defined(AFX_MODEL_H__8B7BCE23_2304_11D3_8FE4_00605204D67A__INCLUDED_)
#define AFX_MODEL_H__8B7BCE23_2304_11D3_8FE4_00605204D67A__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Model.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CModel dialog

class CModel : public CDialog
{
// Construction
public:
	CModel(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CModel)
	enum { IDD = IDD_DIALOG1 };
	CString	m_zapr;
	CString	m_otvet;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CModel)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CModel)
	afx_msg void OnBotv();
	afx_msg void OnClose();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MODEL_H__8B7BCE23_2304_11D3_8FE4_00605204D67A__INCLUDED_)

#if !defined(AFX_CONF_H__E5EFA293_1F0C_11D3_8FE2_00605204D67A__INCLUDED_)
#define AFX_CONF_H__E5EFA293_1F0C_11D3_8FE2_00605204D67A__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Conf.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CConf dialog

class CConf : public CDialog
{
// Construction
public:
	CConf(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CConf)
	enum { IDD = IDD_DCONF };
	CButton	m_potok;
	CButton	m_mod;
	CButton	m_simv;
	CButton	m_nomod;
	UINT	m_edit;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CConf)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CConf)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CONF_H__E5EFA293_1F0C_11D3_8FE2_00605204D67A__INCLUDED_)

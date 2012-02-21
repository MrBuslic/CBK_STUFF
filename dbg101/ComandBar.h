#if !defined(AFX_COMANDBAR_H__078312E3_7E0C_11D4_8763_D9DBBF205C37__INCLUDED_)
#define AFX_COMANDBAR_H__078312E3_7E0C_11D4_8763_D9DBBF205C37__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ComandBar.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CComandBar window

class CComandBar : public CMRCSizeDialogBar
{
private:
	HACCEL	m_hAccel,m_hGlobalAccel;

// Construction
public:
	CComandBar();
	
	CButton	*m_line;
	CButton	*m_stop;
	CButton	*m_dir;
	CComboBox	*m_combo;

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CComandBar)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	//}}AFX_VIRTUAL

// Implementation
public:
	BOOL Create(CWnd * pParentWnd);
	BOOL OnInitBar();
	virtual ~CComandBar();

	// Generated message map functions
protected:
	void OnSizedOrDocked(int cx, int cy, BOOL bFloating, int flags);
	//{{AFX_MSG(CComandBar)
	afx_msg void OnDestroy();
	afx_msg LRESULT OnAccMen(WPARAM wmdi,LPARAM lmdi);
	afx_msg LRESULT OnAccMenInt(WPARAM wmdi,LPARAM lmdi);
	afx_msg void OnDir();
	afx_msg void OnStop();
	afx_msg void OnLine();
	afx_msg void OnTa();
	afx_msg void OnCancel();
	
	afx_msg void OnUpdateDir(CCmdUI* pCmdUI);
	afx_msg void OnUpdateLine(CCmdUI* pCmdUI);
	afx_msg void OnUpdateStop(CCmdUI* pCmdUI);
	afx_msg void OnUpdateTa(CCmdUI* pCmdUI);
	afx_msg void OnEditCopy();
	afx_msg void OnEditCut();
	afx_msg void OnEditPaste();


	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMANDBAR_H__078312E3_7E0C_11D4_8763_D9DBBF205C37__INCLUDED_)

#if !defined(AFX_DISMBAR_H__7BC4D513_81A4_11D4_8766_D492DA713A32__INCLUDED_)
#define AFX_DISMBAR_H__7BC4D513_81A4_11D4_8766_D492DA713A32__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DismBar.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDismBar window

class CDismBar : public CMRCSizeDialogBar
{
// Construction
public:
	CDismBar();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDismBar)
	//}}AFX_VIRTUAL

// Implementation
public:
	BOOL OnInitBar();
	BOOL Create(CWnd * pParentWnd);
	CListBox *m_listm;
	virtual ~CDismBar();

	// Generated message map functions
protected:
	void OnSizedOrDocked(int cx, int cy, BOOL bFloating, int flags);
	//{{AFX_MSG(CDismBar)
		afx_msg LRESULT OnDis(WPARAM wmdi,LPARAM lmdi);
	afx_msg void OnDestroy();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DISMBAR_H__7BC4D513_81A4_11D4_8766_D492DA713A32__INCLUDED_)

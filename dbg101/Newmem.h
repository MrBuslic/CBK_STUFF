#if !defined(AFX_NEWMEM_H__E3409891_49DA_4721_9E59_4E8D7C08A54B__INCLUDED_)
#define AFX_NEWMEM_H__E3409891_49DA_4721_9E59_4E8D7C08A54B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Newmem.h : header file
//
#include"listeditview.h"

/////////////////////////////////////////////////////////////////////////////
// CNewmem dialog

class CNewmem : public CIMultiAccelDialog
{
// Construction
public:
	CNewmem(CWnd* pParent = NULL);   // standard constructor
	CListEditView	m_lloc;
	CFont m_font;
int ind_loc;
struct
{
	UINT adr;
	UINT dat_new;
	UINT dat_old;
	UCHAR len;
	UCHAR tip;
}mem[1000];
	int top_ind;


// Dialog Data
	//{{AFX_DATA(CNewmem)
	enum { IDD = IDD_DIAMEM };
	CEdit	m_mem;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNewmem)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CNewmem)
	virtual BOOL OnInitDialog();
	afx_msg void OnCancel();
	afx_msg LRESULT OnDisM(WPARAM wmdi,LPARAM lmdi);
	afx_msg LRESULT OnDifM(WPARAM wmdi,LPARAM lmdi);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnClose();
	afx_msg void OnButok();
	afx_msg void OnDCopy();
	afx_msg void OnDCut();
	afx_msg void OnDPaste();

	//}}AFX_MSG
public:
 LRESULT OnDis(WPARAM wmdi,LPARAM lmdi);
 LRESULT OnDif(WPARAM wmdi,LPARAM lmdi);
	int Form_mem(int indt,CString str);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NEWMEM_H__E3409891_49DA_4721_9E59_4E8D7C08A54B__INCLUDED_)

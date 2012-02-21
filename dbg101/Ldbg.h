// Ldbg.h : main header file for the LDBG application
//

#if !defined(AFX_LDBG_H__4A5C1AF7_1E44_11D3_8FE1_00605204D67A__INCLUDED_)
#define AFX_LDBG_H__4A5C1AF7_1E44_11D3_8FE1_00605204D67A__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

/////////////////////////////////////////////////////////////////////////////
// CLdbgApp:
// See Ldbg.cpp for the implementation of this class
//

class CLdbgApp : public CWinApp
{
public:
	CLdbgApp();
	 

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLdbgApp)
	public:
	virtual BOOL InitInstance();
	virtual BOOL OnIdle(LONG lCount);
	virtual int ExitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CLdbgApp)
	afx_msg void OnAppAbout();
	afx_msg void OnTarget();
	afx_msg void OnCrmod();
	afx_msg void OnStd();
	afx_msg void OnCmd();
	afx_msg void OnNostd();
	afx_msg void OnDr();
	afx_msg void OnUpdateDr(CCmdUI* pCmdUI);
	afx_msg void OnDm();
	afx_msg void OnUpdateDm(CCmdUI* pCmdUI);
	afx_msg void OnDma();
	afx_msg void OnReset();
	afx_msg void OnDl();
	afx_msg void OnUpdateDl(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDma(CCmdUI* pCmdUI);
	afx_msg void OnUpdateReset(CCmdUI* pCmdUI);
	afx_msg void OnFileNew();
	afx_msg void OnOpenWrite();
	afx_msg void OnStep();
	afx_msg void OnUpdateStep(CCmdUI* pCmdUI);
	afx_msg void OnUpdateNext(CCmdUI* pCmdUI);
	afx_msg void OnNext();
	afx_msg void OnUpdateGocur(CCmdUI* pCmdUI);
	afx_msg void OnGocur();
	afx_msg void OnInter();
	afx_msg void OnUpdateInter(CCmdUI* pCmdUI);
	afx_msg void OnStop();
	afx_msg void OnGo();
	afx_msg void OnFileOpen();
	afx_msg void OnContin();
	afx_msg void OnUpdateContin(CCmdUI* pCmdUI);
	afx_msg void OnMem();
	afx_msg void OnUpdateMem(CCmdUI* pCmdUI);
	//}}AFX_MSG
//	friend int ReadCom(int col,UCHAR* buf);
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LDBG_H__4A5C1AF7_1E44_11D3_8FE1_00605204D67A__INCLUDED_)

#if !defined(AFX_WATCHDLG_H__28DDACA5_2072_4C3F_A8D0_ABB342D392B3__INCLUDED_)
#define AFX_WATCHDLG_H__28DDACA5_2072_4C3F_A8D0_ABB342D392B3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WatchDlg.h : header file
//
/////////////////////////////////////////////////////////////////////////////
// CWatchDlg dialog

class CWatchDlg : public CDialog
{
// Construction
public:
	enum
	{	colFmt=0x00,
		colAdr=0x01,
		colMod=0x02,
		colDat=0x03	};

	CWatchDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CWatchDlg)
	enum { IDD = IDD_WATCH_DIALOG };
	CStatic	m_lDt;
	CComboBox	m_cbDt;
	CListCtrl	m_lcWatch;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWatchDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
	void _RefreshData();
	void _EndEdit();
	void _ChangeDt();

protected:
	void __ReadData(UINT32 fadr,ULONG cnt,char size,char type,CString &sOut);


public:
	static CEvent _eWatchEndEdit;
	static CEvent _eWatchRefresh;
	static CEvent _eKillWatch;
	

protected:
	CWinThread* pWatchTh;

	int			_iEndEdit;	//index of edited item
	CString		_tEndEdit;	//text of edited item

	CCtrlResize m_CtrlsResize;
	CFont		m_font;
	UINT		timerID;


	// Generated message map functions
	//{{AFX_MSG(CWatchDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnEndEdit(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnKeydown(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDblClk(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnSelchangeDt();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WATCHDLG_H__28DDACA5_2072_4C3F_A8D0_ABB342D392B3__INCLUDED_)

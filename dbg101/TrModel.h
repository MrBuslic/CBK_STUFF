#if !defined(AFX_TRMODEL_H__835489A1_231C_11D3_8FE4_00605204D67A__INCLUDED_)
#define AFX_TRMODEL_H__835489A1_231C_11D3_8FE4_00605204D67A__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// TrModel.h : header file
//



/////////////////////////////////////////////////////////////////////////////
// CTrModel thread

class CTrModel : public CWinThread
{
	DECLARE_DYNCREATE(CTrModel)
protected:
	CTrModel();           // protected constructor used by dynamic creation

// Attributes
public:
	HWND m_W;
// Operations
public:
	CTrModel(HWND hwndParent);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTrModel)
	public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CTrModel();

	// Generated message map functions
	//{{AFX_MSG(CTrModel)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TRMODEL_H__835489A1_231C_11D3_8FE4_00605204D67A__INCLUDED_)

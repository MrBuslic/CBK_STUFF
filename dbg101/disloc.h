#if !defined(AFX_DISLOC_H__5CBFFBC3_D4BA_11D3_9074_00605204D67A__INCLUDED_)
#define AFX_DISLOC_H__5CBFFBC3_D4BA_11D3_9074_00605204D67A__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// disloc.h : header file
//
#include"listeditview.h"

/////////////////////////////////////////////////////////////////////////////
// Cdisloc dialog
typedef struct {
  UINT	st_name;		/* Symbol name, index in string tbl */
  UINT	st_value;		/* Value of the symbol */
  UINT	st_size;		/* Associated symbol size */
  UCHAR	st_info;		/* Type and binding attributes */
  UCHAR	st_other;		/* No defined meaning, 0 */
  USHORT	st_shndx;		/* Associated section index */
} Elf32_External_Sym;
typedef struct {
	UINT	n_strx;	// смещение в stabst
	UCHAR	n_type;	// тип
	UCHAR	n_other;	// =0
	USHORT	n_desc;	// обычно - номер строки
	UINT	n_value;	//  обычно - адрес
}Elf32_stab;
typedef struct _lrom{
	CString *rom;
	UINT start;
	UINT ftext;
	UINT etext;
	UINT fdata;
	UINT edata;
	UINT fbss;
	UINT end;
	Elf32_stab* pstab;
	UINT lstab;
	UCHAR* pstabst;
	UINT lstabst;
	Elf32_External_Sym* psym;
	UINT lsym;
	UCHAR* pstrtab;
	UINT lstrtab;


}Srom;

class Cdisloc : public CIMultiAccelDialog
{
// Construction
public:
	Cdisloc(CWnd* pParent = NULL);   // standard constructor
	CListEditView	m_lloc;
	CFont m_font;

	int top_ind;

// Dialog Data
	//{{AFX_DATA(Cdisloc)
	enum { IDD = IDD_DISLOC };
	CEdit	m_efail;
	CEdit	m_efun;
	UINT adr_fun;
	int iForStek;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Cdisloc)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	void Resize();

	// Generated message map functions
	//{{AFX_MSG(Cdisloc)
	virtual BOOL OnInitDialog();
	afx_msg void OnCancel();
	afx_msg void OnClose();
	afx_msg LRESULT OnDifM(WPARAM wmdi,LPARAM lmdi);
	afx_msg LRESULT OnDisM(WPARAM wmdi,LPARAM lmdi);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDCopy();
	afx_msg void OnDCut();
	afx_msg void OnDPaste();

	//}}AFX_MSG
public:
	 LRESULT OnDif(WPARAM wmdi,LPARAM lmdi);
	 LRESULT OnDis(WPARAM wmdi,LPARAM lmdi);

void OnTypeSetCtrl(UINT adr,Srom* p1,char* p2,CString str,UINT air_tip,CString FuncName,UINT FuncAdr );
	int	OnTypeCtrl(UINT adr,Srom* p1,char* p2,int,CString,UINT);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DISLOC_H__5CBFFBC3_D4BA_11D3_9074_00605204D67A__INCLUDED_)

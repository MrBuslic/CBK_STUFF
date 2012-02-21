#if !defined(AFX_DIAGLOB_H__94C99AFF_4B0E_409D_A4E4_EE868287B52F__INCLUDED_)
#define AFX_DIAGLOB_H__94C99AFF_4B0E_409D_A4E4_EE868287B52F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DIAGLOB.h : header file
//
#include"listeditview.h"

/////////////////////////////////////////////////////////////////////////////
// CDIAGLOB dialog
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

class CDIAGLOB : public CIMultiAccelDialog
{
// Construction
public:
	CDIAGLOB(CWnd* pParent = NULL);   // standard constructor
	CListEditView	m_lloc;
	CFont m_font;
CString name_loc[10000];
struct _dat_loc
{
	UINT adr;
	UINT dat;
	UINT format;
		UINT tip;	//1 global, 2 static

}dat_loc[10000];

int ind_loc;


// Dialog Data
	//{{AFX_DATA(CDIAGLOB)
	enum { IDD = IDD_DISGLOB };
	CEdit	m_new;
	CButton	m_hex;
	CString	m_efail;
	CString	m_efun;
	int top_ind;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDIAGLOB)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	void Resize();

	// Generated message map functions
	//{{AFX_MSG(CDIAGLOB)
	virtual BOOL OnInitDialog();
	afx_msg void OnOKe();
	afx_msg void OnCancel();
	afx_msg LRESULT OnDisM(WPARAM wmdi,LPARAM lmdi);
	afx_msg LRESULT OnDifM(WPARAM wmdi,LPARAM lmdi);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnBnew();
	afx_msg void OnNewline();
	afx_msg void OnClose();
	afx_msg void OnHex();
	afx_msg void OnDCopy();
	afx_msg void OnDCut();
	afx_msg void OnDPaste();

	//}}AFX_MSG
public:
 LRESULT OnDis(WPARAM wmdi,LPARAM lmdi);
 LRESULT OnDif(WPARAM wmdi,LPARAM lmdi);
	void	OnTypeSetCtrb(UINT adr,Srom* p1,char* p2,CString str,UINT air_tip,UINT tip);
	int	OnTypeCtrb(UINT adr,Srom* p1,char* p2,int,UINT);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIAGLOB_H__94C99AFF_4B0E_409D_A4E4_EE868287B52F__INCLUDED_)

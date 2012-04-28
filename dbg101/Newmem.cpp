// Newmem.cpp : implementation file
//

#include "stdafx.h"
#include "Ldbg.h"
#include "Newmem.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CNewmem dialog
#define WM_MDI101                      WM_APP+101
#define WM_MDI80                      WM_APP+80
#define	RMEMP	5	//	чтение по программному адресу
#define	WMEMPSET	12	//	запись по программному адрес SET
CString str_new_mem="/2wx bfc00000,/2wu a0000250 ";

extern void	OnDisplay(void);	// In windows Display registers and memory
extern double dfpere(CString str);
extern int Pko(UINT rez,
		UCHAR ou,	//	номер ОУ
		UINT adr,	//	либо номер регистра,либо адрес в ЗУ
		int kol,	//	кол-во информационных байт, либо команда
		UCHAR *buf	//	указатель на буфер обмена
		);
extern UCHAR OU;
extern int NewItem;
extern int NewCol;
extern UINT fpere(CString str);
extern HANDLE eDismem ;
extern HANDLE eDifmem;
extern BOOL m_Activmem;
CNewmem* pMem;
HWND hDmem;
CWinThread *pDifmem,*pDismem;
DWORD WINAPI ThreaDismem(LPVOID lpParam);
DWORD WINAPI ThreaDifmem(LPVOID lpParam);
UINT OnWaitDismem=0,OnWaitDifmem=0;
int indt,indmax,TermMem=0;


CNewmem::CNewmem(CWnd* pParent /*=NULL*/)
	: CIMultiAccelDialog(CNewmem::IDD, pParent)
{
	//{{AFX_DATA_INIT(CNewmem)
	//}}AFX_DATA_INIT

}


void CNewmem::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNewmem)
	DDX_Control(pDX, IDC_EDITMEM, m_mem);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNewmem, CDialog)
	//{{AFX_MSG_MAP(CNewmem)
	ON_MESSAGE(WM_MDI101, OnDisM)
	ON_MESSAGE(WM_MDI80, OnDifM)
	ON_WM_SIZE()
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_BUTOK, OnButok)
	ON_COMMAND(ID_D_COPY, OnDCopy)
	ON_COMMAND(ID_D_CUT, OnDCut)
	ON_COMMAND(ID_D_PASTE, OnDPaste)

	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNewmem message handlers
void CNewmem::OnCancel() 
{
}
///////////////////////////////////
// преобразование кадра заказа и заполнение mem[]
int CNewmem::Form_mem(int indt,CString str)
{
	CString s,sl,sr;
	int kol,ind;
	UINT adr,dadr;
	UCHAR l,t;

	s=str;kol=1;ind=indt;
	s.TrimLeft();s.TrimRight();
	int len=s.GetLength();
	int n=s.Find(" ");
	if(n==(-1))	return indt;
	sl=s.Left(n); sr=s.Right(len-n-1);
	sl.Replace(" ","");	sr.Replace(" ","");
	sl.MakeLower();sr.MakeLower();
	sr="0x"+sr; adr=fpere(sr);kol=(int)fpere(sl);
	l='w';t='x';dadr=4;
	for(;;)
	{
		n=sl.Find("g");
		if(n!=(-1))
		{
			dadr=8; l='g'; t='g';break;
		}

		n=sl.Find("f");
		if(n!=(-1))
		{
			dadr=4; l='f'; t='f';break;
		}

		n=sl.Find("c");
		if(n!=(-1))
		{
			dadr=1; l='c';
		}

		n=sl.Find("h");
		if(n!=(-1))
		{
			dadr=2; l='h';
		}
		n=sl.Find("u");
		if(n!=(-1))
		{
			 t='u';
		}
		n=sl.Find("d");
		if(n!=(-1))
		{
			 t='d';
		}
	break;
	}

	for(int i=0;i<kol;i++)
	{
		mem[ind].adr=adr;
		mem[ind].len=l; mem[ind].tip=t;
		ind++; mem[ind].adr=0xFFFFFFFF;
		if(ind>=indmax) return ind;
		adr=adr+dadr;
	}
	return (ind);
}
//////////////////////
void CNewmem::OnButok() 
{

	CString str,s1,s2,*p;

p=&str;
	m_mem.GetWindowText(*p);
str_new_mem=str;
	str.Replace(";",",");
	str.Replace("\t"," ");
	str.Replace("/"," ");
	str.Replace("*"," ");
	indt=0; indmax=990;
	str.TrimLeft(); str.TrimRight();
	mem[0].adr=0xFFFFFFFF;
	for(;;)
	{

	int n=str.Find(",");
	if(n==(-1)){ indt=Form_mem(indt,str);break;}
	int len=str.GetLength();
	s1=str.Left(n); s2=str.Right(len-n-1); str=s2;
	indt=Form_mem(indt,s1);
	if (indt<indmax) continue;break;
	}
	SetEvent(eDismem);

}
BOOL CNewmem::OnInitDialog() 
{
	CRect rect;
	GetClientRect(rect);
	rect.top=rect.top+26;


	CString str,s1,s2,s;
	CString name,base_name,progr_name;
	CDialog::OnInitDialog();
	hDmem=m_hWnd;
		CWnd *pNewmem=GetDlgItem(IDC_EDITMEM);
	pNewmem->SetWindowText(str_new_mem);
	TermMem=0;
	m_lloc.Create(LVS_REPORT|LVS_SINGLESEL|LVS_SHOWSELALWAYS|LVS_EDITLABELS|WS_VISIBLE, rect,this,IDC_LISTMEM);

	if (!m_font.CreatePointFont(110, "Courier"/*"System"*/))
		if(!m_font.CreateStockObject(DEFAULT_GUI_FONT)) return -1;

	m_lloc.SetFont(&m_font);
	m_lloc.InsertColumn(0,"adres",LVCFMT_LEFT,rect.Width()/2-20);
	m_lloc.InsertColumn(1,"data",LVCFMT_LEFT,rect.Width()/2);
	m_lloc.InsertColumn(2,"*",LVCFMT_LEFT,20);
	m_Activmem=0;
		pDismem = AfxBeginThread((AFX_THREADPROC)ThreaDismem,this);
	pDifmem = AfxBeginThread((AFX_THREADPROC)ThreaDifmem,this);

	OnButok();
		return TRUE;

}
////////////////////////////////////////////////
void CNewmem::OnClose() 
{
	CString *p;
	if((OnWaitDismem==0)||(OnWaitDifmem==0)) return;
	pDismem->Delete();
	pDifmem->Delete();
	 m_Activmem=1;
	p=&str_new_mem;
	m_mem.GetWindowText(*p);
	pMem=0;	
			TermMem=1;
	SetEvent(eDismem);
	SetEvent(eDifmem);
	CDialog::OnCancel();
	
	CDialog::OnClose();
}
////////////////////////////
void CNewmem::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
			if(m_lloc)
	{
		CRect r;
		CListEditView * ed= (CListEditView *)GetDlgItem(IDC_LISTMEM);
		ed->GetWindowRect(&r); ScreenToClient(&r);
		CRect rect(r.left,r.top,cx,cy);

		m_lloc.MoveWindow(&rect);
	}
	if(m_mem)
	{
		CRect r;
		CEdit * ed= (CEdit *)GetDlgItem(IDC_EDITMEM);
		ed->GetWindowRect(&r); ScreenToClient(&r);
		
		CRect rect(r.left,r.top,cx,r.bottom);
		
		m_mem.MoveWindow(&rect);
	}

}
////////////////////////////////////
/////////////////////////////////
LRESULT CNewmem::OnDisM(WPARAM ,LPARAM ) 
{
	SetEvent(eDismem);
	return 0;


}
/////////////////////////////////
LRESULT CNewmem::OnDifM(WPARAM ,LPARAM ) 
{
	SetEvent(eDifmem);
	return 0;


}
///////////////////////////////////
DWORD WINAPI ThreaDismem(LPVOID lpParam)
{
			CNewmem* pW = (CNewmem*)lpParam;

	for(;;)
	{
		OnWaitDismem=1;
					WaitForSingleObject(eDismem, INFINITE);
	  	 ResetEvent(eDismem);
		if(TermMem)
	{
	ExitThread(TRUE);
	}
		OnWaitDismem=0;

		pW->OnDis(0,0);
	}
}
//////////////////////////////////////////////////////////
DWORD WINAPI ThreaDifmem(LPVOID lpParam)
{
			CNewmem* pW = (CNewmem*)lpParam;

	for(;;)
	{
		OnWaitDifmem=1;
					WaitForSingleObject(eDifmem, INFINITE);
	  	 ResetEvent(eDifmem);
		if(TermMem)
	{
	ExitThread(TRUE);
	}
		OnWaitDifmem=0;

		pW->OnDif(0,0);
	}
}
//////////////////////////////////////////////////////////
LRESULT CNewmem::OnDis(WPARAM ,LPARAM ) 
{
	CString s1,s2,s3;
		union
	{
		UCHAR ch[8];
		double d;
		USHORT h;
		UINT w[2];
		float f;
		LONGLONG g;
	}d={0};

	LV_ITEM item;
	item.iItem=0;item.iImage=0;
	int pos=(int)m_lloc.GetFirstSelectedItemPosition();
	if(pos) top_ind=pos;
	m_lloc.DeleteAllItems( );

	for(item.iItem=0;;item.iItem++)
	{
		s1.Format("%08X",mem[item.iItem].adr);
		if(mem[item.iItem].adr==0xFFFFFFFF) break;
		switch(mem[item.iItem].len)
		{
		case 'c':
			d.w[0]=0;

		CHECK_PKO(Pko(RMEMP,
		OU,
		 mem[item.iItem].adr,
		1,	
		&d.ch[0]	
		), 1);
	mem[item.iItem].dat_new=d.w[0];
	if(mem[item.iItem].tip=='u') s2.Format("%u",d.ch[0]);
	if(mem[item.iItem].tip=='d') s2.Format("%d",d.ch[0]);
	if(mem[item.iItem].tip=='x') s2.Format("0x%02X",d.ch[0]);
	s3=" ";
	if(mem[item.iItem].dat_new!=mem[item.iItem].dat_old) s3="*";
	mem[item.iItem].dat_old=mem[item.iItem].dat_new;
				item.mask=LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
			item.iSubItem=0;
			item.pszText=s1.GetBuffer(100);
			s1.ReleaseBuffer();
			m_lloc.InsertItem(&item);
			item.mask=LVIF_TEXT;
			item.iSubItem=1;
			item.pszText=s2.GetBuffer(100);
			s2.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iSubItem=2;
			item.pszText=s3.GetBuffer(100);
			s3.ReleaseBuffer();
			m_lloc.SetItem(&item);
			break;

		case 'h':

			d.w[0]=0;
		CHECK_PKO(Pko(RMEMP,
		OU,
		 mem[item.iItem].adr,
		2,	
		&d.ch[0]	
		), 2);
	mem[item.iItem].dat_new=d.w[0];
	if(mem[item.iItem].tip=='u') s2.Format("%u",d.h);
	if(mem[item.iItem].tip=='d') s2.Format("%d",d.h);
	if(mem[item.iItem].tip=='x') s2.Format("0x%04X",d.h);
	s3=" ";
	if(mem[item.iItem].dat_new!=mem[item.iItem].dat_old) s3="*";
	mem[item.iItem].dat_old=mem[item.iItem].dat_new;
				item.mask=LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
			item.iSubItem=0;
			item.pszText=s1.GetBuffer(100);
			s1.ReleaseBuffer();
			m_lloc.InsertItem(&item);
			item.mask=LVIF_TEXT;
			item.iSubItem=1;
			item.pszText=s2.GetBuffer(100);
			s2.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iSubItem=2;
			item.pszText=s3.GetBuffer(100);
			s3.ReleaseBuffer();
			m_lloc.SetItem(&item);
			break;

		case 'w':

			d.w[0]=0;
		CHECK_PKO(Pko(RMEMP,
		OU,
		 mem[item.iItem].adr,
		4,	
		&d.ch[0]	
		), 4);
	mem[item.iItem].dat_new=d.w[0];
	if(mem[item.iItem].tip=='u') s2.Format("%u",d.w[0]);
	if(mem[item.iItem].tip=='d') s2.Format("%d",d.w[0]);
	if(mem[item.iItem].tip=='x') s2.Format("0x%08X",d.w[0]);
	s3=" ";
	if(mem[item.iItem].dat_new!=mem[item.iItem].dat_old) s3="*";
	mem[item.iItem].dat_old=mem[item.iItem].dat_new;
				item.mask=LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
			item.iSubItem=0;
			item.pszText=s1.GetBuffer(100);
			s1.ReleaseBuffer();
			m_lloc.InsertItem(&item);
			item.mask=LVIF_TEXT;
			item.iSubItem=1;
			item.pszText=s2.GetBuffer(100);
			s2.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iSubItem=2;
			item.pszText=s3.GetBuffer(100);
			s3.ReleaseBuffer();
			m_lloc.SetItem(&item);
			break;

		case 'f':

			d.w[0]=0;
		CHECK_PKO(Pko(RMEMP,
		OU,
		 mem[item.iItem].adr,
		4,	
		&d.ch[0]	
		), 4);
	mem[item.iItem].dat_new=d.w[0];
	s2.Format("%e",d.f);
	s3=" ";
	if(mem[item.iItem].dat_new!=mem[item.iItem].dat_old) s3="*";
	mem[item.iItem].dat_old=mem[item.iItem].dat_new;
				item.mask=LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
			item.iSubItem=0;
			item.pszText=s1.GetBuffer(100);
			s1.ReleaseBuffer();
			m_lloc.InsertItem(&item);
			item.mask=LVIF_TEXT;
			item.iSubItem=1;
			item.pszText=s2.GetBuffer(100);
			s2.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iSubItem=2;
			item.pszText=s3.GetBuffer(100);
			s3.ReleaseBuffer();
			m_lloc.SetItem(&item);
			break;

		case 'g':

			d.w[0]=0;
		CHECK_PKO(Pko(RMEMP,
		OU,
		 mem[item.iItem].adr,
		8,	
		&d.ch[0]	
		), 8);
	mem[item.iItem].dat_new=d.w[0];
	s2.Format("%.18g",d.g);
	s3=" ";
	if(mem[item.iItem].dat_new!=mem[item.iItem].dat_old) s3="*";
	mem[item.iItem].dat_old=mem[item.iItem].dat_new;
				item.mask=LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
			item.iSubItem=0;
			item.pszText=s1.GetBuffer(100);
			s1.ReleaseBuffer();
			m_lloc.InsertItem(&item);
			item.mask=LVIF_TEXT;
			item.iSubItem=1;
			item.pszText=s2.GetBuffer(100);
			s2.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iSubItem=2;
			item.pszText=s3.GetBuffer(100);
			s3.ReleaseBuffer();
			m_lloc.SetItem(&item);
			break;

			}
			}

			s1="";s2="";s3="";
	item.iSubItem=0;
			item.pszText=s1.GetBuffer(100);
			s1.ReleaseBuffer();
			m_lloc.InsertItem(&item);
			item.mask=LVIF_TEXT;
			item.iSubItem=1;
			item.pszText=s2.GetBuffer(100);
			s2.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iSubItem=2;
			item.pszText=s3.GetBuffer(100);
			s3.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iSubItem=3;
		m_lloc.EnsureVisible(top_ind,FALSE);



	return 0;
}
///////////////////////////////////
LRESULT CNewmem::OnDif(WPARAM ,LPARAM ) 
{
		union
	{
		UCHAR ch[8];
		double d;
		USHORT h;
		UINT w;
		float f;
		LONGLONG g;
	}d;
	int a;
	UINT adr;
	CString s;
		LV_ITEM item;
	item.iItem=0;item.iImage=0;


	if((NewCol==0)||(NewCol==3))
	{
	OnDis(0,0); return 0;
	}

	if(NewCol==1)
	{
				s=m_lloc.GetItemText(NewItem,1);
	a=NewItem;
	adr=mem[a].adr;
	if(mem[a].tip=='f')
	{
	d.f=(float)atof(s);
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adr,
		4,	
		&d.ch[0]	
		), 4);
	}

	if(mem[a].tip=='g')
	{
			d.d=dfpere(s);
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adr,
		8,	
		&d.ch[0]	
		), 8);
	}

	if((mem[a].tip!='g')&&(mem[a].tip!='f'))
	{
		d.w=fpere(s);
		if(mem[a].len=='c')
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adr,
		1,	
		&d.ch[0]	
		), 1);

		if(mem[a].len=='h')
		{
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adr,
		2,	
		&d.ch[0]	
		), 2);
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adr,
		2,	
		&d.ch[0]	
		), 2);
		}
		if(mem[a].len=='w')
		{
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adr,
		4,	
		&d.ch[0]	
		), 4);
		}
	}

	OnDisplay();
	return 0;

}

	return 0;
}

////////////////////////////////////////////////////
void CNewmem::OnDCopy() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Copy();
	
}

void CNewmem::OnDCut() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Cut();
	
}

void CNewmem::OnDPaste() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Paste();
	
}

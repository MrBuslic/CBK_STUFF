// Dr.cpp : implementation file
//

#include "stdafx.h"
#include "Ldbg.h"
#include "Dr.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define WM_MDI8                      WM_APP+8
#define WM_MDI80                      WM_APP+80

extern CDr* pDr;
extern void prmdi(CString);
typedef struct _disr{
	UCHAR format;///
	UINT data;
	UINT data1;
	int ind;	// индекс в таблице имен регистров
}DISR;
DISR reg_data[100]={0};
CString reg_name[100];
int max_ind_reg=0;

int formatr(CString st,int id);///
int vrdat(int &id,CString &st);///


HWND hDr;
extern UINT fpere(CString str);
extern int WdatAdr(UINT adr, UINT dat);
extern CString str_regs;
extern CString name_regs[];
extern CString name_fregs[];
extern CString name_regs_st[];
extern BOOL m_ActivDr;
extern UINT ReadWord(UINT adr);
extern UINT adr_mail;
extern UINT adr_regs;
extern UINT adr_pc;
extern UINT adr_cause;
extern UINT adr_fregs;
extern HANDLE eDisr ;
extern HANDLE eDifr ;
extern int NewItem;
extern int NewCol;
extern CString NewLabel;

extern void prmdier(CString str);
extern int ReadCom(int col,UCHAR* buf);
extern UCHAR bufpr[];
//extern int Zapros(void);
UINT OnWaitDisr=1;
UINT OnWaitDifr=1;
CWinThread *pDifr,*pDisr;
DWORD WINAPI ThreaDisr(LPVOID lpParam);
DWORD WINAPI ThreaDifr(LPVOID lpParam);
int TermR=0;

/////////////////////////////////////////////////////////////////////////////
// CDr dialog


CDr::CDr(CWnd* pParent /*=NULL*/)
	: CIMultiAccelDialog(CDr::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDr)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	
}


void CDr::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDr)
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDr, CDialog)
	//{{AFX_MSG_MAP(CDr)
	ON_WM_CLOSE()
	ON_MESSAGE(WM_MDI8, OnDisM)
	ON_MESSAGE(WM_MDI80, OnDifM)
	ON_WM_SIZE()
	ON_WM_SHOWWINDOW()
	ON_COMMAND(IDCANCEL, OnCancel)
	ON_WM_DESTROY()
	ON_COMMAND(ID_D_COPY, OnDCopy)
	ON_COMMAND(ID_D_CUT, OnDCut)
	ON_COMMAND(ID_D_PASTE, OnDPaste)

	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDr message handlers

void CDr::OnClose() 
{
		CString s;
	if((OnWaitDisr==0)||(OnWaitDifr==0)) return;
	pDisr->Delete();
	pDifr->Delete();

 m_ActivDr=1;
	str_regs="";
	int i;
	for(i=0;i<=max_ind_reg;i++)
	{
	if(	reg_data[i].ind==(-1)) continue;
	if((reg_data[i].format!='x')&&(reg_data[i].format!='X'))
	{
		s.Format("%c ",reg_data[i].format);
	str_regs+=s;
	}
	str_regs+=reg_name[i]+",";
	}
	i=str_regs.GetLength(); str_regs.SetAt(i-1,' ');

	pDr=NULL;
			TermR=1;
	SetEvent(eDisr);
	SetEvent(eDifr);

	CDialog::OnCancel();
	CDialog::OnClose();
}
void CDr::OnCancel() 
{
}

BOOL CDr::OnInitDialog() 
{
	CString s4,s1,s2,lo,s3;
	int i,j,k,in,in2,l;
	CRect rect;
	GetClientRect(rect);
	
	CDialog::OnInitDialog();
	hDr=m_hWnd;
	TermR=0;
	m_list.Create(LVS_REPORT|LVS_SINGLESEL|LVS_SHOWSELALWAYS|LVS_EDITLABELS|WS_VISIBLE, rect,this,1000);
	if (!m_font.CreatePointFont(110, "Courier"/*"System"*/))
		if(!m_font.CreateStockObject(DEFAULT_GUI_FONT)) return -1;

	m_list.SetFont(&m_font);
	m_list.InsertColumn(0,"name",LVCFMT_LEFT,rect.Width()/2-40);
	m_list.InsertColumn(1,"data",LVCFMT_LEFT,rect.Width()/2);
	m_list.InsertColumn(2,"*",LVCFMT_LEFT,20);
	m_list.InsertColumn(3,"tip",LVCFMT_LEFT,20);
	pDisr = AfxBeginThread((AFX_THREADPROC)ThreaDisr,this);
	pDifr = AfxBeginThread((AFX_THREADPROC)ThreaDifr,this);
	LV_ITEM item;

	item.iItem=0;item.iImage=0;

	max_ind_reg=0; j=0;
	s1=str_regs; s1.TrimLeft(); s1.TrimRight();s1.MakeLower();
	if(s1=="") return TRUE;
	for(;;)
	{
		in=s1.FindOneOf(",;");
		if((in==(-1))&&(s1==""))
		{
			max_ind_reg=j-1;
			break;
		}
		if((in==(-1))&&(s1!=""))
		{
			s2=s1; s1="";
		}

		if(in!=(-1))
		{
			s2=s1.Left(in);
			for(k=0;k<=in; k++)
			{
				s1.SetAt(k,' ');
			}
			s1.TrimLeft();
		
		}

			s2.TrimLeft();///
			in2=s2.Find(' ');///
			s3=s2.Left(in2);///

			for(l=0;l<=in2; l++)///
			{
				s2.SetAt(l,' ');///
			}
			s2.TrimLeft();///
		if(s2=="") continue;

			formatr(s3,j);///
		
			if (s2.GetAt(0)!='$')
			{
				s2="$"+s2;
			}
		
			for(i=0;i<38;i++)
			{
			lo=name_regs[i];
			lo.MakeLower();
			if(s2==lo)	//name_regs[i])
			break;
			}
			if(i!=38)
			{
			reg_name[j]=s2;
			reg_data[j].ind=i; j++;
			continue;
			}
			for(i=0;i<38;i++)
			{
			lo=name_regs_st[i];
			lo.MakeLower();
			if(s2==lo)	//name_regs_st[i])
			break;
			}
			if(i!=38)
			{
			reg_name[j]=s2; reg_data[j].ind=i;
			j++;
			continue;
			}
			for(i=0;i<33;i++)
			{
			if(s2==name_fregs[i])
				break;
			}
			if(i!=33)
			{
				reg_name[j]=s2; reg_data[j].ind=i;j++;
			continue;
			}

		}
	
	for(i=0;i<=max_ind_reg; i++) reg_data[i].data=0;

	//если машина отвечает, заполняем таблицу значениями
	SetEvent(eDisr);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
//////////////////////////////
LRESULT CDr::OnDifM(WPARAM ,LPARAM ) 
{
	SetEvent(eDifr);
	return 0;
}
LRESULT CDr::OnDisM(WPARAM ,LPARAM ) 
{
	SetEvent(eDisr);
	return 0;
}
///////////////////////////////////
LRESULT CDr::OnDif(WPARAM ,LPARAM ) 
{
	UINT adr;
	int i,j=0,in;
	CString lo,s3,s2,s1;
   union gg{
		UINT dati[2];
			 double datg;
	  } dg; 
    union gg1{
		float datf;
		UINT dati;
			 double datg;
	} d={0}; 
	LV_ITEM item;
	item.iItem=0;item.iImage=0;

	if(NewItem>max_ind_reg)
	{
		if(NewCol!=0) return 0;
//	здесь ввод новой строки
	in=	NewLabel.GetLength();
	if(in<=1){OnDis(0,0); return 0;}
		max_ind_reg++;
	reg_data[NewItem].ind=-1;
	reg_data[NewItem].format='x';
	reg_name[NewItem]=NewLabel;
		s2=NewLabel; s2.TrimLeft(); s2.TrimRight();s2.MakeLower();
			for(i=0;i<38;i++)
			{
			lo=name_regs[i];
			lo.MakeLower();
			if(s2==lo)	//name_regs[i])
			break;
			}
			if(i!=38)
			{
			reg_name[NewItem]=s2;
			reg_data[NewItem].ind=i; j++;
			}

			for(i=0;i<38;i++)
			{
			lo=name_regs_st[i];
			lo.MakeLower();
			if(s2==lo)	//name_regs_st[i])
				break;
			}
			if(i!=38)
			{
			reg_name[NewItem]=s2; reg_data[NewItem].ind=i;
			j++;
			}
			for(i=0;i<33;i++)
			{
			if(s2==name_fregs[i])
				break;
			}
			if(i!=33)
			{
				reg_name[NewItem]=s2; reg_data[NewItem].ind=i;j++;
			}

	OnDis(0,0);
		return 0;
	}
	if(NewCol==1)
	{
		if((reg_data[NewItem].format!='G')&&(reg_data[NewItem].format!='g'))
		{
		if(reg_data[NewItem].ind!=(-1))
		{
			if((reg_data[NewItem].format!='F')&&(reg_data[NewItem].format!='f')&&
				(reg_data[NewItem].format!='G')&&(reg_data[NewItem].format!='g'))

	d.dati=fpere(NewLabel);
	if((reg_data[NewItem].format=='F')||(reg_data[NewItem].format=='f'))
		d.datf=(float)atof(NewLabel);

	if(((reg_name[NewItem].GetAt(1)!='f')||(reg_name[NewItem]=="$fp"))&&(reg_name[NewItem]!="$csr"))
				{
				adr=(reg_data[NewItem].ind *4)+adr_mail+adr_regs;
	CHECK_MEMOP(WdatAdr(adr,d.dati));

				}
				else
				{
				adr=(reg_data[NewItem].ind *4)+adr_mail+adr_fregs;
	CHECK_MEMOP(WdatAdr(adr,d.dati));

				}
		}
		}
		else
		{
		if(reg_data[NewItem].ind!=(-1))
		{//2
		dg.datg=(double)atof(NewLabel);

	if(((reg_name[NewItem].GetAt(1)!='f')||(reg_name[NewItem]=="$fp"))&&(reg_name[NewItem]!="$csr"))
				{
				adr=(reg_data[NewItem].ind *4)+adr_mail+adr_regs;
	CHECK_MEMOP(WdatAdr(adr,dg.dati[0]));
	CHECK_MEMOP(WdatAdr(adr+4,dg.dati[1]));

				}
				else
				{
				adr=(reg_data[NewItem].ind *4)+adr_mail+adr_fregs;
	CHECK_MEMOP(WdatAdr(adr,dg.dati[0]));
	CHECK_MEMOP(WdatAdr(adr+4,dg.dati[1]));

				}
		}

		}
		OnDis(0,0);
	}

	if(NewCol==0)
	{
		if(NewLabel.GetLength()<=1) { OnDis(0,0);return 0;}
		reg_data[NewItem].ind=-1;
	reg_name[NewItem]=NewLabel;

		s2=NewLabel; s2.TrimLeft(); s2.TrimRight();s2.MakeLower();
			for(i=0;i<38;i++)
			{
			lo=name_regs[i];
			lo.MakeLower();
			if(s2==lo)	//name_regs[i])
			break;
			}

			if(i!=38)
			{
			reg_name[NewItem]=s2;
			reg_data[NewItem].ind=i; j++;
			}

			for(i=0;i<38;i++)
			{
			lo=name_regs_st[i];
			lo.MakeLower();
			if(s2==lo)	//name_regs_st[i])
				break;
			}

			if(i!=38)
			{
			reg_name[NewItem]=s2; reg_data[NewItem].ind=i;
			j++;
			}//2

			for(i=0;i<33;i++)
			{//2
			if(s2==name_fregs[i])
				break;
			}//2

			if(i!=33)
			{
				reg_name[NewItem]=s2; reg_data[NewItem].ind=i;j++;
			}
	OnDis(0,0);
		}

	if(NewCol==3)
	{
		reg_data[NewItem].format=NewLabel.GetAt(0);
	OnDis(0,0);
	}
	
	return 0;
}

LRESULT CDr::OnDis(WPARAM ,LPARAM ) 
{
	CString s,s1,s2,s3,s4;
	int in,flag,p=0;
	UINT adr,d;
    union gg{UINT dati[2];
			 double datg;
	  } dg,rg; 

	LV_ITEM item;
	item.iItem=0;item.iImage=0;
	int pos=(int)m_list.GetFirstSelectedItemPosition();
	if(pos) top_ind=pos;

	m_list.DeleteAllItems();

	int i;
	for(i=0;i<=max_ind_reg;i++)
	{
			if(((reg_name[i].GetAt(1)!='f')||(reg_name[i]=="$fp"))&&(reg_name[i]!="$csr"))
				{
				adr=(reg_data[i].ind *4)+adr_mail+adr_regs;
			d=ReadWord(adr);
				}
				else
				{
				adr=(reg_data[i].ind *4)+adr_mail+adr_fregs;
			d=ReadWord(adr);
				}
///////////////////
		if((reg_data[i].format=='G')||(reg_data[i].format=='g'))///
		{
			dg.dati[0]=d;///
			dg.dati[1]=ReadWord(adr+4);///
			rg.dati[0]=reg_data[i].data;///
			rg.dati[1]=reg_data[i].data1;///
			flag=1;///

			if(dg.datg==rg.datg)///
			{
				vrdat(i,s2);///
				for(;;)///
				{
					in=s2.Find('f'); if(in==(-1)) break;///
					s2.SetAt(in,'F');///
				}
				s1.Format("%s",reg_name[i]);
				s3="";
			item.mask=LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
			item.iSubItem=0;
			item.pszText=s1.GetBuffer(100);
			s1.ReleaseBuffer();
			
			m_list.InsertItem(&item);
			item.mask=LVIF_TEXT;
			item.iSubItem=1;
			item.pszText=s2.GetBuffer(100);
			s2.ReleaseBuffer();
			m_list.SetItem(&item);
			item.iSubItem=2;
			item.pszText=s3.GetBuffer(100);
			s3.ReleaseBuffer();
			m_list.SetItem(&item);
			s4.Format("%c",reg_data[i].format);
			item.iSubItem=3;
			item.pszText=(LPTSTR)s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_list.SetItem(&item);
			item.iItem++;
			}
			else///
			{
				reg_data[i].data=dg.dati[0];///
				reg_data[i].data1=dg.dati[1];///
				vrdat(p,s2);///
				for(;;)///
				{
					in=s2.Find('f'); if(in==(-1)) break;///
					s2.SetAt(in,'F');///
				}
				s1.Format("%s",reg_name[i]);
				s3="*";
				item.mask=LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
			item.iSubItem=0;
			item.pszText=s1.GetBuffer(100);
			s1.ReleaseBuffer();
			m_list.InsertItem(&item);
			item.mask=LVIF_TEXT;
			item.iSubItem=1;
			item.pszText=s2.GetBuffer(100);;
			s2.ReleaseBuffer();
			m_list.SetItem(&item);
			item.iSubItem=2;
			item.pszText=s3.GetBuffer(100);
			s3.ReleaseBuffer();
			m_list.SetItem(&item);
			s4.Format("%c",reg_data[i].format);
			item.iSubItem=3;
			item.pszText=(LPTSTR)s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_list.SetItem(&item);
			item.iItem++;
			}

		flag=0;///

		continue;///

		}
//////////////

		if(d==reg_data[i].data)
		{
			vrdat(i,s2);///

			for(;;)
			{
				in=s2.Find('f'); if(in==(-1)) break;
				s2.SetAt(in,'F');
			}
			s1.Format("%s",reg_name[i]);// s1=s1+s2;
		s3="";
			item.mask=LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
			item.iSubItem=0;
			item.pszText=s1.GetBuffer(100);
			s1.ReleaseBuffer();
			m_list.InsertItem(&item);
			item.mask=LVIF_TEXT;
			item.iSubItem=1;
			item.pszText=s2.GetBuffer(100);;
			s2.ReleaseBuffer();
			m_list.SetItem(&item);
			item.iSubItem=2;
			item.pszText=s3.GetBuffer(100);
			s3.ReleaseBuffer();
			m_list.SetItem(&item);
			s4.Format("%c",reg_data[i].format);
			item.iSubItem=3;
			item.pszText=(LPTSTR)s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_list.SetItem(&item);
			item.iItem++;
		}
		else
		{
			reg_data[i].data=d;
			vrdat(i,s2);
			for(;;)
			{
				in=s2.Find('f'); if(in==(-1)) break;
				s2.SetAt(in,'F');
			}
			s1.Format("%s",reg_name[i]);
			s3="*";
			item.mask=LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
			item.iSubItem=0;
			item.pszText=s1.GetBuffer(100);
			s1.ReleaseBuffer();
			m_list.InsertItem(&item);
			item.mask=LVIF_TEXT;
			item.iSubItem=1;
			item.pszText=s2.GetBuffer(100);;
			s2.ReleaseBuffer();
						m_list.SetItem(&item);
			item.iSubItem=2;
			item.pszText=s3.GetBuffer(100);
			s3.ReleaseBuffer();
			m_list.SetItem(&item);
			s4.Format("%c",reg_data[i].format);
			item.iSubItem=3;
			item.pszText=(LPTSTR)s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_list.SetItem(&item);
			item.iItem++;
		}
	}
	s4="??";
			item.iSubItem=0;
			item.pszText=s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_list.InsertItem(&item);
			item.mask=LVIF_TEXT;
			item.iSubItem=1;
			item.pszText=s4.GetBuffer(100);;
			s4.ReleaseBuffer();
						m_list.SetItem(&item);
	reg_data[i].format='X';
	reg_data[i].ind=(-1);

	//изменение размера
			item.iItem++;
			s1="";s2="";s3="";
	item.iSubItem=0;
			item.pszText=s1.GetBuffer(100);
			s1.ReleaseBuffer();
			m_list.InsertItem(&item);
			item.mask=LVIF_TEXT;
			item.iSubItem=1;
			item.pszText=s2.GetBuffer(100);
			s2.ReleaseBuffer();
			m_list.SetItem(&item);
			item.iSubItem=2;
			item.pszText=s3.GetBuffer(100);
			s3.ReleaseBuffer();
			m_list.SetItem(&item);
			item.iSubItem=3;
		m_list.EnsureVisible(top_ind,FALSE);
	
	return(0);
}


void CDr::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	if(m_list)
	{
		CRect rect(0,0,cx,cy);
		m_list.MoveWindow(&rect);
	}
}	

void CDr::Resize()
{
	#define COUNT 8
	CRect rr;
	int height,c;
	c = m_list.GetItemCount();
	height=200;	
	
	CRect r;
	GetWindowRect(&r);
	CSize size(r.Width(),height);
	CRect rect(r.TopLeft(),r.TopLeft() + size);
		
	MoveWindow(&rect);		
}

void CDr::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);
	Resize();	
}
////////////////////////////////////////////
int formatr(CString st,int id)
{
	reg_data[id].format='x';

			if((st.Find('x')!=(-1)) || (st.Find('X')!=(-1)))
				reg_data[id].format='x';
			if((st.Find('d')!=(-1)) || (st.Find('D')!=(-1)))
				reg_data[id].format='d';
			if((st.Find('u')!=(-1)) || (st.Find('U')!=(-1)))
				reg_data[id].format='u';
			if((st.Find('f')!=(-1)) || (st.Find('F')!=(-1)))
				reg_data[id].format='f';
			if((st.Find('g')!=(-1)) || (st.Find('G')!=(-1)))
				reg_data[id].format='g';
				
return 1;
}
///////////////////////////////////////
int vrdat(int &id,CString &st)
{

UCHAR FORMAT;


FORMAT=reg_data[id].format;
//////////////////////////////

   if ((FORMAT=='D')||(FORMAT=='d'))
		{

	st.Format("%d",reg_data[id].data);return 01;

	   }
////////////////////////////////////////////////////
  if ((FORMAT=='U')||(FORMAT=='u'))
       {

	st.Format("%u",reg_data[id].data);return 01;

	   }
////////////////////////////////////////////////////
  if ((FORMAT=='F')||(FORMAT=='f'))
       {
	  union k{float datf;
				UINT dati;
	  } q;

	q.dati=reg_data[id].data;
	double datd;
	datd=(double)q.datf;
    st.Format("%e",datd);return 1;

       }
  if ((FORMAT=='G')||(FORMAT=='g'))
       {
     ////////////////////////////
	  union tt{UINT dati[2];
				double datg;
	  } t; 
     ////////////////////////////
	t.dati[0]=reg_data[id].data;
	t.dati[1]=reg_data[id].data1;

	st.Format("%.18g",t.datg);return 1;

	   }

	st.Format("0x%08x",reg_data[id].data);


return 1;

}
/////////////////////////////////////////////
DWORD WINAPI ThreaDisr(LPVOID lpParam)
{
			CDr* pW = (CDr*)lpParam;

	for(;;)
	{
		OnWaitDisr=1;
					WaitForSingleObject(eDisr, INFINITE);
	  	 ResetEvent(eDisr);
		 if(TermR)
	{
	ExitThread(TRUE);
	}
		OnWaitDisr=0;

		pW->OnDis(0,0);
	}
}
//////////////////////////////////////////////////////////
DWORD WINAPI ThreaDifr(LPVOID lpParam)
{
			CDr* pW = (CDr*)lpParam;

	for(;;)
	{
		OnWaitDifr=1;
					WaitForSingleObject(eDifr, INFINITE);
	  	 ResetEvent(eDifr);
		 if(TermR)
{//TermLoc=0;
	ExitThread(TRUE);
}
		OnWaitDifr=0;

		pW->OnDif(0,0);
	}
}
//////////////////////////////////////////////////////////


void CDr::OnDestroy() 
{
		CString s;
	str_regs="";
	int i;
	for(i=0;i<=max_ind_reg;i++)
	{
	if(	reg_data[i].ind==(-1)) continue;
	if((reg_data[i].format!='x')&&(reg_data[i].format!='X'))
	{
		s.Format("%c ",reg_data[i].format);
	str_regs+=s;
	}
	str_regs+=reg_name[i]+",";
	}
	i=str_regs.GetLength(); str_regs.SetAt(i-1,' ');

	CDialog::OnDestroy();
	
	
}

////////////////////////////////////////////////////
void CDr::OnDCopy() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Copy();
	
}

void CDr::OnDCut() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Cut();
	
}

void CDr::OnDPaste() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Paste();
	
}

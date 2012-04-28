// DIAGLOB.cpp : implementation file
//

#include "stdafx.h"
#include "Ldbg.h"
#include "DIAGLOB.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDIAGLOB dialog
int pDglob;
CString name_glob[10000];
#define WM_MDI10                      WM_APP+10
#define WM_MDI80                      WM_APP+80
#define	RMEMP	5	//	чтение по программному адресу
#define	WMEMPSET	12	//	запись по программному адрес SET

extern BOOL m_ActivDm;
typedef struct
{
	UINT offset;
	UINT type;
	UINT shift;
	UINT len;
}About_t;
extern void	OnTypeSet(UINT adr,Srom* p1,char* p2,CString str,UINT air_tip);
About_t TabDatgl[10000];
CString TabNamegl[10000];
extern CString str_mem;
extern int FormType(UINT ,	//
				Srom *p1,
				UCHAR *p2,
				About_t *p3,
				CString *p4,UCHAR *p5);
extern int NewItem;
extern int NewCol;
extern HANDLE eDisglob ;
extern HANDLE eDifglob;
extern CString last_file, last_select;
extern int last_nom;
extern UCHAR	OU;
extern UINT mul_tip[];	//=1 global, =2 static
extern int AdrFromIdent(CString im, UINT &adr,CString& e_im);
extern int Pko(UINT rez,
		UCHAR ou,	//	номер ОУ
		UINT adr,	//	либо номер регистра,либо адрес в ЗУ
		int kol,	//	кол-во информационных байт, либо команда
		UCHAR *buf	//	указатель на буфер обмена
		);
extern CString NewLabel;
extern double dfpere(CString str);
extern CString Me_im;
extern UINT M_adr;
extern int WdatAdr(UINT adr, UINT dat);
extern UINT mul_ind[];
extern UINT SH[];
extern void prmdier(CString);
extern void prmdi(CString);
extern UINT fpere(CString str);
extern CString name_fregs[];
extern CString name_regs_st[];
extern Srom lrom[];
extern UINT ReadWord(UINT adr);
//extern UINT adr_fregs;
//extern UINT adr_mail;
//extern UINT adr_regs;
extern BOOL m_ActivDl;
extern int FunFromAdrRom(int ind, UINT adr,CString& str,int &ost,
				 Elf32_stab* &pstab,UCHAR* &pstabs );
extern int NomToAdr( CString str, UINT& adr);
extern UINT adr_pc;
extern CString name_regs[];
HWND hDg;
CString gl_name[1000];
UINT gl_adr[1000];
UINT gl_tip[1000];
Srom* gl_ind[1000];
CWinThread *pDifglob,*pDisglob;
DWORD WINAPI ThreaDisglob(LPVOID lpParam);
DWORD WINAPI ThreaDifglob(LPVOID lpParam);
UINT OnWaitDisglob=0,OnWaitDifglob=0;
int TermGlob=0;
int dx=0;


CDIAGLOB::CDIAGLOB(CWnd* pParent /*=NULL*/)
	: CIMultiAccelDialog(CDIAGLOB::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDIAGLOB)
	//}}AFX_DATA_INIT

}


void CDIAGLOB::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDIAGLOB)
	DDX_Control(pDX, IDC_NEWEDIT, m_new);
	DDX_Control(pDX, IDC_HEX, m_hex);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDIAGLOB, CDialog)
	//{{AFX_MSG_MAP(CDIAGLOB)
	ON_BN_CLICKED(IDOK, OnOKe)
	ON_MESSAGE(WM_MDI10, OnDisM)
	ON_MESSAGE(WM_MDI80, OnDifM)
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_BNEW, OnBnew)
	ON_BN_CLICKED(IDC_NEWLINE, OnNewline)
	ON_WM_CLOSE()
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_HEX, OnHex)
	ON_COMMAND(ID_D_COPY, OnDCopy)
	ON_COMMAND(ID_D_CUT, OnDCut)
	ON_COMMAND(ID_D_PASTE, OnDPaste)

	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDIAGLOB message handlers

void CDIAGLOB::OnOKe() 
{
	// TODO: Add your control notification handler code here
	
}
void CDIAGLOB::OnCancel() 
{
}
BOOL CDIAGLOB::OnInitDialog() 
{
	CRect rect;
	GetClientRect(rect);
		rect.top=rect.top+52;


	CString str,s1,s2,s;
	CString name,base_name,progr_name;
	CDialog::OnInitDialog();
	
	int poz,i,len;
	Srom *p1;
	hDg=m_hWnd;
	CWnd *pNewmem=GetDlgItem(IDC_NEWEDIT);
	pNewmem->SetWindowText(str_mem);
	TermGlob=0;

	m_lloc.Create(LVS_REPORT|LVS_SINGLESEL|LVS_SHOWSELALWAYS|LVS_EDITLABELS|WS_VISIBLE, rect,this,IDC_LGLOB);

	if (!m_font.CreatePointFont(110, "Courier"/*"System"*/))
		if(!m_font.CreateStockObject(DEFAULT_GUI_FONT)) return -1;

	m_lloc.SetFont(&m_font);
	m_lloc.InsertColumn(0,"name",LVCFMT_LEFT,rect.Width()/2);
	m_lloc.InsertColumn(1,"data",LVCFMT_LEFT,rect.Width()/2-140);
	m_lloc.InsertColumn(2,"*",LVCFMT_LEFT,20);
	m_lloc.InsertColumn(3,"adres",LVCFMT_LEFT,100);
		pDisglob = AfxBeginThread((AFX_THREADPROC)ThreaDisglob,this);
	pDifglob = AfxBeginThread((AFX_THREADPROC)ThreaDifglob,this);

	str=str_mem; str.Replace(";",",");str.Replace(" ","");
	gl_name[0]="";gl_name[1]="";s2="yu";
	for(i=0;i<999;i++)
	{
		if((s2=="")||(s2==",")) break;
	
		poz=str.Find(",");
	if(poz!=(-1))
	{
		s1=str.Left(poz);
		len=str.GetLength();s2=str.Right(len-poz-1);//остаток строки
		str=s2;
	}
	else
	{
		s1=str;s2="";
	}


			s=s1;
	int in=s.ReverseFind(':');
	if(in==(-1)) {name=s;base_name=s;progr_name="";}
	else 
	{
		progr_name=s.Left(in+1);
		base_name=s;
		for(int j=0;j<=in;j++)
		{
		base_name.SetAt(j,' ');
		}
	base_name.TrimRight(); base_name.TrimLeft();
	}
	name=base_name;
	in=base_name.FindOneOf(".[");
	if(in==(-1)) base_name=name;
	else  
	base_name=base_name.Left(in);
	progr_name=progr_name+base_name;
		if(progr_name.Find('/')==progr_name.Find('\\'))	//т.е. нет
		{
			if(AdrFromIdent( progr_name, M_adr, Me_im))
			{
				i--;continue;
			}
		}
		else
		{
	UCHAR ch=name.GetAt(0);
	if(isdigit(ch))

	{
	i--;continue;
	}



	if(NomToAdr( progr_name, M_adr)) 
	{
	i--;continue;
	}
		}
		p1=lrom;
		gl_name[i]=name;
		gl_name[i+1]="";
		p1=p1+mul_ind[0];
	gl_ind[i]=p1;
		gl_adr[i]=M_adr;
		gl_tip[i]=mul_tip[0];
	}
	SetEvent(eDisglob);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDIAGLOB::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
		if(m_lloc)
	{
		CRect r;
		CListEditView * ed= (CListEditView *)GetDlgItem(IDC_LGLOB);
		ed->GetWindowRect(&r); 
		ScreenToClient(&r);
		CRect rect(r.left,r.top,cx,cy);

		m_lloc.MoveWindow(&rect);
	}
	if(m_new)
	{
		CRect r;
		CEdit * ed= (CEdit *)GetDlgItem(IDC_NEWEDIT);
		ed->GetWindowRect(&r); ScreenToClient(&r);
		
		CRect rect(r.left,r.top,cx,r.bottom);
		
		m_new.MoveWindow(&rect);
	}
	if(m_hex)
	{
		CRect r;
		CButton * ed= (CButton *)GetDlgItem(IDC_HEX);
		ed->GetWindowRect(&r); ScreenToClient(&r);
		
		CRect rect(r.left,r.top,cx,r.bottom);
		
		m_hex.MoveWindow(&rect);
	}

}
LRESULT CDIAGLOB::OnDisM(WPARAM ,LPARAM ) 
{
	SetEvent(eDisglob);
	return 0;


}
/////////////////////////////////
LRESULT CDIAGLOB::OnDifM(WPARAM ,LPARAM ) 
{
	SetEvent(eDifglob);
	return 0;


}
///////////////////////////////
/////////////////////////////////
LRESULT CDIAGLOB::OnDis(WPARAM ,LPARAM ) 
{
	CString nam_per, nam_reg,strt,line,str,pr,str_pr,name_type,otl,s,s1,s2,s3,s4;
	int pp;
	char *p2;
	Srom *p1;
	LV_ITEM item;
	item.iItem=0;item.iImage=0;
	int pos=(int)m_lloc.GetFirstSelectedItemPosition();
	if(pos) top_ind=pos;
	m_lloc.DeleteAllItems( );



		ind_loc=0;
	pp=0;
		for(int i=0;gl_name[i]!="";i++)
		{
				p1=gl_ind[i];
	p2=(char*)gl_name[i].GetBuffer(250);gl_name[i].ReleaseBuffer(-1);
	 pp=OnTypeCtrb(gl_adr[i],p1,p2,pp,gl_tip[i]);
		}
		m_lloc.EnsureVisible(top_ind,FALSE);
	return 0;
		
}
//////////////////////////////////////////////
int	CDIAGLOB::OnTypeCtrb(UINT adr,Srom* p1,char* p2,int nom,UINT tip)
{
			CString sl="",sh="";

	CString otl,nn(p2),*p4,res,s1,s2,s3,s4;
	int otv,it;
	About_t *p3;
	UCHAR* p5,mp5[2]={0};
	UINT dat,datt,adrtype;
	union
	{
		UCHAR ch[8];
		double d;
		USHORT h;
		UINT w[2];
		float f;
		LONGLONG g;
	}d;
	LV_ITEM item;
	item.iImage=0;
	item.iItem=nom;

	otl=otl+nn;
	p3=TabDatgl;
	p4=TabNamegl;
	p5=mp5;
	adrtype=adr;
	if(tip==1) adrtype=0;
	otv=FormType( adrtype,	//
				p1,
				(UCHAR*)p2,
				p3,
				p4,
				(UCHAR*)p5);
	if(otv)
	{
	if((nn.Find(".")==(-1))&&(nn.Find("[")==(-1)))
	{
		TabDatgl[0].offset=0; TabDatgl[0].type=4;TabNamegl[1]="";
		TabNamegl[0]=nn;
	}
	else
	{
		s1.Format("# Не определен тип переменной %s",otl);

		prmdier(s1);
		return 1;
	}

	}


	UINT adrt=adr;

	for(it=0;it<10000;it++)
	{
		if(TabNamegl[it]=="") break;
		switch (TabDatgl[it].type)
		{
		case 0:adrt=adr+TabDatgl[it].offset;
			s4.Format("%08X",adrt);
			dat=ReadWord(adrt); 
			dat=dat>>TabDatgl[it].shift;
			dat=dat&SH[TabDatgl[it].len];
		otl.Format("%s",TabNamegl[it]);
					datt=dat;

	s1=otl;
	if(dx==0)
	otl.Format("%u",dat);else otl.Format("0x%X",dat) ;
	s2=otl;s3=" ";
					datt=(UINT)dat;
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].tip=tip;ind_loc++;
					
					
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
			item.iSubItem=3;
			item.pszText=s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iItem++;
				break;

		case 1:
		case 3:
			adrt=adr+TabDatgl[it].offset;
			s4.Format("%08X",adrt);
		 CHECK_PKO(Pko(RMEMP,
		OU,
		 adrt,
		4,	
		&d.ch[0]
		), 4);

		otl.Format("%s",TabNamegl[it]);
		s1=otl;
		if(dx==0)
	otl.Format("%d",d.w[0]); else otl.Format("0x%08X",d.w[0]);
	s2=otl;s3=" ";
					datt=d.w[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].tip=tip;ind_loc++;
			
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
			item.iSubItem=3;
			item.pszText=s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iItem++;
	break;
		case 2:
		case 11:
			adrt=adr+TabDatgl[it].offset;
			s4.Format("%08X",adrt);
		 CHECK_PKO(Pko(RMEMP,
		OU,	
		 adrt,
		1,
		&d.ch[0]
		), 1);
	otl.Format("%s",TabNamegl[it]); s1=otl;
	if(dx==0) otl.Format("%u",d.ch[0]);else otl.Format("0x%02X",d.ch[0]);
	s2=otl; s3=" ";
					datt=d.w[0]&(0xFF);
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].tip=tip;ind_loc++;
			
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
			item.iSubItem=3;
			item.pszText=s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iItem++;
	break;
		case 4:
		case 5:
			adrt=adr+TabDatgl[it].offset;
			s4.Format("%08X",adrt);
		 CHECK_PKO(Pko(RMEMP,
		OU,	
		 adrt,
		4,	
		&d.ch[0]
		), 4);

	otl.Format("%s",TabNamegl[it]); s1=otl;
	if(TabDatgl[it].shift) 	s2.Format("0x%08X",d.w[0]);
	else { if(dx==0) s2.Format("%u",d.w[0]);else s2.Format("0x%08X",d.w[0]);};
	s3=" ";
					datt=d.w[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].tip=tip;ind_loc++;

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
			item.iSubItem=3;
			item.pszText=s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iItem++;
	break;
		case 6:
			adrt=adr+TabDatgl[it].offset;
			s4.Format("%08X",adrt);
		 CHECK_PKO(Pko(RMEMP,
		OU,
		 adrt,	
		8,	
		&d.ch[0]
		), 8);
	sprintf(otl.GetBuffer(512),"%s"
		,TabNamegl[it]);otl.ReleaseBuffer(-1);s1=otl;
	if(dx==0){sprintf(otl.GetBuffer(512),"%I64d"
		,d.g); otl.ReleaseBuffer(-1);}
	else {sl.Format("%08X",d.w[0]);sh.Format("0x%08X",d.w[1]); otl=sh+sl;}
	
	s2=otl;s3=" ";
					datt=d.w[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].tip=tip;ind_loc++;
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
			item.iSubItem=3;
			item.pszText=s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iItem++;

	break;
		
		case 7:
			adrt=adr+TabDatgl[it].offset;
			s4.Format("%08X",adrt);
		 CHECK_PKO(Pko(RMEMP,
		OU,
		 adrt,
		8,	
		&d.ch[0]
		), 8);

			sprintf(s1.GetBuffer(512),"%s"
		,TabNamegl[it]);
			s1.ReleaseBuffer(-1);
			if(dx==0){sprintf(s2.GetBuffer(512),"%I64u"
		,d.g);
			s2.ReleaseBuffer(-1);}
			else
			{
				sl.Format("%08X",d.w[0]);sh.Format("0x%08X",d.w[1]); s2=sh+sl;
			}
			
			
			s3=" ";
					datt=d.w[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}	
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].tip=tip;ind_loc++;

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
			item.iSubItem=3;
			item.pszText=s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iItem++;
	break;		
		case 8:
			adrt=adr+TabDatgl[it].offset;
			s4.Format("%08X",adrt);
		 CHECK_PKO(Pko(RMEMP,
		OU,
		 adrt,	
		2,	
		&d.ch[0]
		), 2);

			s1.Format("%s"
		,TabNamegl[it]);
	if(dx==0)s2.Format("%d"
		,(SHORT)d.h);
		else  s2.Format("0x%04X"
		,(SHORT)d.h);

	
	s3=" ";
					datt=d.w[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].tip=tip;ind_loc++;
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
			item.iSubItem=3;
			item.pszText=s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iItem++;
					break;
		case 9:
			adrt=adr+TabDatgl[it].offset;
			s4.Format("%08X",adrt);
		 CHECK_PKO(Pko(RMEMP,
		OU,	
		 adrt,
		2,	
		&d.ch[0]
		), 2);

			s1.Format("%s",TabNamegl[it]);
			if(dx==0) s2.Format("%u",d.h);
			else s2.Format("0x%04X",d.h);
			s3=" ";
					datt=d.h;
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3=="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].tip=tip;ind_loc++;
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
			item.iSubItem=3;
			item.pszText=s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iItem++;
	break;
		case 10:
			adrt=adr+TabDatgl[it].offset;
			s4.Format("%08X",adrt);
		 CHECK_PKO(Pko(RMEMP,
		OU,
		 adrt,
		1,	
		&d.ch[0]	
		), 1);
	s1.Format("%s",(char)d.ch[0]);
	if (dx==0) s2.Format("%d",(char)d.ch[0]);
	else  s2.Format("0x%02X",(char)d.ch[0]);
	s3=" ";
					datt=d.w[0]&0xFF;
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].tip=tip;ind_loc++;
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
			item.iSubItem=3;
			item.pszText=s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iItem++;
	break;
		case 12:
		case 16:
			adrt=adr+TabDatgl[it].offset;
			s4.Format("%08X",adrt);
		 CHECK_PKO(Pko(RMEMP,
		OU,	
		 adrt,
		4,	
		&d.ch[0]
		),4);

			s1.Format("%s",TabNamegl[it]);
	s2.Format("%e",d.f);s3=" ";
					datt=(UINT)d.f;
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].tip=tip;ind_loc++;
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
			item.iSubItem=3;
			item.pszText=s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iItem++;
	break;	
		case 13:
		case 14:
		case 17:
		case 18:
			adrt=adr+TabDatgl[it].offset;
			s4.Format("%08X",adrt);
		 CHECK_PKO(Pko(RMEMP,
		OU,
		 adrt,
		8,	
		&d.ch[0]
		), 8);

			s1.Format("%s"
				,TabNamegl[it]);
			s2.Format("%.18g"
				,d.g);s3=" ";
					datt=d.w[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].tip=tip;ind_loc++;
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
			item.iSubItem=3;
			item.pszText=s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iItem++;
		 break;
		case 19:
			adrt=adr+TabDatgl[it].offset;
			s4.Format("%08X",adrt);
		 CHECK_PKO(Pko(RMEMP,
		OU,
		 adrt,
		4,	
		&d.ch[0]
		), 4);

			s1.Format("%s",TabNamegl[it]);
			s2.Format("%08X",d.w);s3=" ";
					datt=d.w[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].tip=tip;ind_loc++;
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
			item.iSubItem=3;
			item.pszText=s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iItem++;
	break;
		case 15:
			int dat19;
			adrt=adr+TabDatgl[it].offset;
			s4.Format("%08X",adrt);
		 CHECK_PKO(Pko(RMEMP,
		OU,
		 adrt,
		4,	
		&d.ch[0]
		), 4);
			dat19=d.w[0];
			adrt=adrt+4;
		 CHECK_PKO(Pko(RMEMP,
		OU,	
		 adrt,
		4,	
		&d.ch[0]	
		), 4);
			s1.Format("%s"
				,TabNamegl[it]);
			s2.Format("%d	%d"
				,dat19,d.w[0]); s3=" ";
					datt=d.w[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].tip=tip;ind_loc++;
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
			item.iSubItem=3;
			item.pszText=s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_lloc.SetItem(&item);
			item.iItem++;
			break;

		default:
	otl.Format("# Неизвестный тип переменной, тип=%d",TabDatgl[it].type);
		prmdier(otl);break;	
		}
	}
		s1="";s2="";s3="";s4="";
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
			item.pszText=s4.GetBuffer(100);
			s4.ReleaseBuffer();
			m_lloc.SetItem(&item);

	return item.iItem;
}
///////////////////////////////////////////////////////////
LRESULT CDIAGLOB::OnDif(WPARAM ,LPARAM ) 
{
	UINT adr;
	CString lo,s3,s2,s1;
	char *p2;
	Srom *p1;
	LV_ITEM item;
	item.iItem=0;item.iImage=0;


	if((NewCol==0)||(NewCol==3))
	{
	OnDis(0,0); return 0;
	}

	if(NewCol==1)
	{
		p1=lrom;
				s1=m_lloc.GetItemText(NewItem,0);
	p2=(char*)s1.GetBuffer(250);s1.ReleaseBuffer(-1);
	p1=p1+mul_ind[0];
	adr=dat_loc[NewItem].adr;
	OnTypeSetCtrb(adr,p1,p2,NewLabel,4,dat_loc[NewItem].tip);
	OnDis(0,0);
	return 0;
	}

	return 0;
}
//////////////////////////////////
void CDIAGLOB::Resize()
{
	#define COUNT 50
	CRect rr;
	int height,c;
	c =m_lloc.GetItemCount();
	height=200;	
	CRect r;
	GetWindowRect(&r);
	CSize size(r.Width(),height);
	CRect rect(r.TopLeft(),r.TopLeft() + size);
		
	MoveWindow(&rect);		
}
/////////////////////////////////////////////
void CDIAGLOB::OnBnew() 
{
	CString s,str,s1,s2,name,base_name,progr_name; 
	int i,poz,len;
	Srom *p1;

	UpdateData(TRUE);
		CWnd *pNewmem=GetDlgItem(IDC_NEWEDIT);
	pNewmem->GetWindowText(str);
str_mem=str;
	str.Replace(";",",");str.Replace(" ","");
	gl_name[0]="";gl_name[1]="";s2="yu";
	for(i=0;i<999;i++)
	{
		if((s2=="")||(s2==",")) break;
	
		poz=str.Find(",");
	if(poz!=(-1))
	{
		s1=str.Left(poz);
		len=str.GetLength();s2=str.Right(len-poz-1);//остаток строки
		str=s2;
	}
	else
	{
		s1=str;s2="";
	}


			s=s1;
	int in=s.ReverseFind(':');
	if(in==(-1)) {name=s;base_name=s;progr_name="";}
	else 
	{
		progr_name=s.Left(in+1);
		base_name=s;
		for(int j=0;j<=in;j++)
		{
		base_name.SetAt(j,' ');
		}
	base_name.TrimRight(); base_name.TrimLeft();
	}
	name=base_name;
	in=base_name.FindOneOf(".[");
	if(in==(-1)) base_name=name;
	else  
	base_name=base_name.Left(in);
	progr_name=progr_name+base_name;
		if(progr_name.Find('/')==progr_name.Find('\\'))	//т.е. нет
		{
			if(AdrFromIdent( progr_name, M_adr, Me_im))
			{
				i--;continue;
			}
		}
		else
		{
	UCHAR ch=name.GetAt(0);
	if(isdigit(ch))

	{
	i--;continue;
	}



	if(NomToAdr( progr_name, M_adr)) 
	{
	i--;continue;
	}
		}
		p1=lrom;
		gl_name[i]=name;
		gl_name[i+1]="";
		p1=p1+mul_ind[0];
	gl_ind[i]=p1;
		gl_adr[i]=M_adr;
		gl_tip[i]=mul_tip[0];
	}
	SetEvent(eDisglob);
}

void CDIAGLOB::OnNewline() 
{
	UINT adr;

	CString s,st,st1,sym,symb;
	UpdateData(TRUE);
//	s=m_new;	
	CWnd *pNewmem=GetDlgItem(IDC_NEWEDIT);
pNewmem->GetWindowText(s);
	

	s.TrimLeft(); s.TrimRight(); s.MakeUpper(); 
	if((last_select=="")&&(last_file=="")) 
		{
			//Beep(200,200); 
			return;
		}
	if(last_select=="")
	{
		st1.Format("%d",last_nom+1); st=last_file+":"+st1;
		if (NomToAdr( st,  adr))
		{
			//Beep(200,200); 
			return;
		}
//	m_new=m_new+ " " +st; 
//	UpdateData(FALSE);
	CWnd *pNewmem=GetDlgItem(IDC_NEWEDIT);
pNewmem->GetWindowText(symb);
symb=symb+ " "+st;
pNewmem->SetWindowText(symb);

		return;
	}
	else	// on line

	{
			sym=last_select;

	for(;;)
	{
		if(sym=="")
		{
			//Beep(200,200); 
			return;
		}
		char ch=sym.GetAt(0);
		if((ch=='$') ||(ch=='%')||(ch=='^')||(ch=='&')||(ch=='*')
			||(ch=='(') ||(ch==')') ||(ch=='-') ||(ch=='=')
			||(ch=='+') ||(ch=='|')||(ch=='\\') ||(ch=='[')
			||(isdigit(ch))||(ch==' ')
			||(ch==']') ||(ch=='{')||(ch=='}') ||(ch==';')
			||(ch=='"') ||(ch==':')||(ch=='\'') ||(ch==',')
			||(ch=='.') ||(ch=='/')||(ch=='<') ||(ch=='>')||(ch=='~'))
		{
			sym.SetAt(0,' '); sym.TrimLeft();
			continue;
		}
		break;
	}
	for(;;)
	{
		if(sym=="")
		{
			//Beep(200,200); 
			return;
		}
		int dd=sym.GetLength(); dd--;
		char ch=sym.GetAt(dd);
		if((ch=='$') ||(ch=='%')||(ch=='^')||(ch=='&')||(ch=='*')
			||(ch==' ')||(ch=='(') ||(ch==')') ||(ch=='-') ||(ch=='=')
			||(ch=='+') ||(ch=='|')||(ch=='\\') ||(ch=='[')
			||(ch==']') ||(ch=='{')||(ch=='}') ||(ch==';')
			||(ch=='"') ||(ch==':')||(ch=='\'') ||(ch==',')
			||(ch=='.') ||(ch=='/')||(ch=='<') ||(ch=='>')||(ch=='~'))
		{
			sym.SetAt(dd,' '); sym.TrimRight();
			continue;
		}
		break;
	}
			 st=last_file+":"+sym;
		if (NomToAdr( st,  adr))
		{
			//Beep(200,200); 
			return;
		}
			CWnd *pNewmem=GetDlgItem(IDC_NEWEDIT);
	pNewmem->GetWindowText(symb);
	symb=symb+ " "+st;
	pNewmem->SetWindowText(symb);
	return;
	
}
}
/////////////////////////////
void	CDIAGLOB::OnTypeSetCtrb(UINT adr,Srom* p1,char* p2,CString str,UINT air_tip,UINT tip)
{
	CString otl,nn(p2),*p4,res;
	int otv,it;
	About_t *p3;
	UINT dat2,dat,dat1,adrtype;
	UCHAR* p5;
	UCHAR mp5[2]={0};
	union
	{
		UCHAR ch[8];
		double d;
		USHORT h;
		UINT w;
		float f;
		LONGLONG g;
	}d;

	otl=otl+nn;
	p3=TabDatgl;
	p4=TabNamegl;
	p5=mp5;
	adrtype=adr;
	if(tip==1) adrtype=0;

	otv=FormType( adrtype,	//
				p1,
				(UCHAR*)p2,
				p3,
				p4,
			(UCHAR*)	p5);
	if(otv)
	{
	if((nn.Find(".")==(-1))&&(nn.Find("[")==(-1)))
	{
		TabDatgl[0].offset=0; TabDatgl[0].type=air_tip;TabNamegl[1]="";
		TabNamegl[0]=nn;
	}
	else
	{
		prmdi("# Не определен тип переменной");
		return;
	}

	}


	if(TabNamegl[1]!="")
	{
		prmdier("#Ошибка, у этого символа нет значения");return;
	}
	UINT adrt=adr;

	if((str.GetAt(0)=='f')||(str.GetAt(0)=='g'))
	{
		str.SetAt(0,' '); str.TrimLeft();
	}
	for(it=0;it<10000;it++)
	{
		if(TabNamegl[it]=="") break;
		switch (TabDatgl[it].type)
		{
		case 0:adrt=adr+TabDatgl[it].offset;
			dat1=fpere(str);
		dat1=dat1&SH[TabDatgl[it].len];
			dat1=dat1<<TabDatgl[it].shift;
			 dat2=SH[TabDatgl[it].len]<<TabDatgl[it].shift;
			dat2=dat2^0xFFFFFFFF;
			dat=ReadWord(adrt); 
			dat=dat&dat2;dat=dat|dat1;
				CHECK_MEMOP(WdatAdr(adrt,dat));

			break;

		case 1:
		case 3:
			adrt=adr+TabDatgl[it].offset;
			dat=(int)fpere(str);
			CHECK_MEMOP(WdatAdr(adrt,dat));
			break;

		case 2:
		case 11:
			adrt=adr+TabDatgl[it].offset;
			d.ch[0]=(UCHAR)fpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adrt,	
		1,
		&d.ch[0]
		), 1);
			break;

		case 4:
		case 5:
			adrt=adr+TabDatgl[it].offset;
			dat=(UINT)fpere(str);
			CHECK_MEMOP(WdatAdr(adrt,dat));
			break;

			
		case 6:
			adrt=adr+TabDatgl[it].offset;
			d.g=(LONGLONG)dfpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,	
		 adrt,
		8,	
		&d.ch[0]
		), 8);
			break;
		
		case 7:
			adrt=adr+TabDatgl[it].offset;
			d.g=(LONGLONG)dfpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adrt,
		8,	
		&d.ch[0]	
		), 8);
			break;
		
		case 8:
			adrt=adr+TabDatgl[it].offset;
			d.h=(short)fpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adrt,
		2,	
		&d.ch[0]	
		), 2);
			break;
		case 9:
			adrt=adr+TabDatgl[it].offset;
			d.h=(USHORT)fpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adrt,
		2,	
		&d.ch[0]
		), 2);
			break;
		case 10:
			adrt=adr+TabDatgl[it].offset;
			d.ch[0]=(char)fpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adrt,
		1,	
		&d.ch[0]
		), 1);

			break;

		case 12:
		case 16:
			adrt=adr+TabDatgl[it].offset;
			d.f=(float)atof(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adrt,
		4,	
		&d.ch[0]	
		), 4);
			break;
		
		case 13:
		case 14:
		case 17:
		case 18:
			adrt=adr+TabDatgl[it].offset;
			d.d=dfpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adrt,
		8,	
		&d.ch[0]
		), 8);
			break;
		
		case 19:
			adrt=adr+TabDatgl[it].offset;
			d.w=fpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,	
		 adrt,
		4,	
		&d.ch[0]
		), 4);
			break;

		default:
	otl.Format("# Неизвестный тип переменной, тип=%d",TabDatgl[it].type);
		prmdier(otl);break;	
		}
	}
}
///////////////////////////////////////////////////////////////////
///////////////////////////////////
DWORD WINAPI ThreaDisglob(LPVOID lpParam)
{
			CDIAGLOB* pW = (CDIAGLOB*)lpParam;

	for(;;)
	{
		OnWaitDisglob=1;
					WaitForSingleObject(eDisglob, INFINITE);
	  	 ResetEvent(eDisglob);
	if(TermGlob)
	{
	ExitThread(TRUE);
	}
		OnWaitDisglob=0;

		pW->OnDis(0,0);
	}
}
//////////////////////////////////////////////////////////
DWORD WINAPI ThreaDifglob(LPVOID lpParam)
{
			CDIAGLOB* pW = (CDIAGLOB*)lpParam;

	for(;;)
	{
		OnWaitDifglob=1;
					WaitForSingleObject(eDifglob, INFINITE);
	  	 ResetEvent(eDifglob);
if(TermGlob)
{
	ExitThread(TRUE);
}
		OnWaitDifglob=0;

		pW->OnDif(0,0);
	}
}
//////////////////////////////////////////////////////////

void CDIAGLOB::OnClose() 
{
	if((OnWaitDisglob==0)||(OnWaitDifglob==0)) return;
	pDisglob->Delete();
	pDifglob->Delete();
	 m_ActivDm=1;
	 	CWnd *pNewmem=GetDlgItem(IDC_NEWEDIT);
	pNewmem->GetWindowText(str_mem);
	pDglob=0;	
		TermGlob=1;
	SetEvent(eDisglob);
	SetEvent(eDifglob);

	CDialog::OnCancel();
	
	CDialog::OnClose();
}


void CDIAGLOB::OnHex() 
{	if(m_hex.GetCheck()) dx=1;
	else dx=0;
	SetEvent(eDisglob);
	
}

////////////////////////////////////////////////////
void CDIAGLOB::OnDCopy() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Copy();
	
}

void CDIAGLOB::OnDCut() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Cut();
	
}

void CDIAGLOB::OnDPaste() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Paste();
	
}

// disloc.cpp : implementation file
//

#include "stdafx.h"
#include "Ldbg.h"
#include "disloc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Cdisloc dialog
#define WM_MDI18                      WM_APP+18
#define WM_MDI80                      WM_APP+80
#define	RMEMP	5	//	чтение по программному адресу
#define	WMEMPSET	12	//	запись по программному адрес SET

CString name_loc[10000];
struct _dat_loc
{
	UINT adr;
	UINT dat;
	UINT format;
	UINT adr_func;

	UINT adr_perem;	// базовый адрес переменной
	UINT tip;		// 1-глобальная
					// 2 статическая
					// 3 стековая
}dat_loc[10000];

int ind_loc;
typedef struct
{
	UINT offset;
	UINT type;
	UINT shift;
	UINT len;
}About_t;
extern void	OnTypeSet(UINT adr,Srom* p1,char* p2,CString str,UINT air_tip);
About_t TabDatloc[10000];
extern HANDLE eDisloc ;
extern HANDLE eDifloc ;
extern int NewItem;
extern int NewCol;
CString TabNameloc[10000];
extern int FormType(UINT ,	//
				Srom *p1,
				UCHAR *p2,
				About_t *p3,
				CString *p4,
				UCHAR* p5);
extern int AdrFromIdent(CString im, UINT &adr,CString& e_im);
extern CString NewLabel;
extern double dfpere(CString str);
extern int WdatAdr(UINT adr, UINT dat);
extern UINT mul_ind[];
//extern short readb(UINT adr, UCHAR &b);
extern int Pko(UINT rez,
		UCHAR ou,	//	номер ОУ
		UINT adr,	//	либо номер регистра,либо адрес в ЗУ
		int kol,	//	кол-во информационных байт, либо команда
		UCHAR *buf	//	указатель на буфер обмена
		);
//extern      UINT      gruppa[];   //Для чтения группы чисел.
extern UCHAR	OU;
extern UINT SH[];
extern void prmdier(CString);
extern void prmdi(CString);
extern UINT fpere(CString str);
extern void prmdi(CString);
extern UINT fpere(CString str);
extern CString name_fregs[];
extern CString name_regs_st[];
extern Srom lrom[];
extern UINT ReadWord(UINT adr);
extern UINT adr_fregs;
extern UINT adr_mail;
extern UINT adr_regs;
extern BOOL m_ActivDl;
extern int FunFromAdrRom(int ind, UINT adr,CString& str,int &ost,
				 Elf32_stab* &pstab,UCHAR* &pstabs );
extern UINT adr_pc;
extern CString name_regs[];
HWND hDl;
Cdisloc* pDl;
UINT OnWaitDisloc=1;
UINT OnWaitDifloc=1;
DWORD WINAPI ThreaDifloc(LPVOID lpParam);
DWORD WINAPI ThreaDisloc(LPVOID lpParam);
CWinThread *pDifloc,*pDisloc;
UINT Tadrloc=0;
int TermLoc=0;


Cdisloc::Cdisloc(CWnd* pParent /*=NULL*/)
	: CIMultiAccelDialog(Cdisloc::IDD, pParent)
{
	//{{AFX_DATA_INIT(Cdisloc)
	//}}AFX_DATA_INIT
	
}


void Cdisloc::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Cdisloc)
	DDX_Control(pDX, IDC_EFAIL, m_efail);
	DDX_Control(pDX, IDC_EFUN, m_efun);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(Cdisloc, CDialog)
	//{{AFX_MSG_MAP(Cdisloc)
	ON_WM_CLOSE()
	ON_MESSAGE(WM_MDI18, OnDisM)
	ON_MESSAGE(WM_MDI80, OnDifM)
	ON_WM_SHOWWINDOW()
	ON_COMMAND(IDCANCEL, OnCancel)
	ON_WM_SIZE()
	ON_COMMAND(ID_D_COPY, OnDCopy)
	ON_COMMAND(ID_D_CUT, OnDCut)
	ON_COMMAND(ID_D_PASTE, OnDPaste)

	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Cdisloc message handlers

BOOL Cdisloc::OnInitDialog() 
{
	CRect rect;
	GetClientRect(rect);
	CDialog::OnInitDialog();
	name_loc[0]="";
	ind_loc=0;	

	
	hDl=m_hWnd;
	TermLoc=0;
	m_lloc.Create(LVS_REPORT|LVS_SINGLESEL|LVS_SHOWSELALWAYS|LVS_EDITLABELS|WS_VISIBLE, rect,this,1000);

	if (!m_font.CreatePointFont(110, "Courier"/*"System"*/))
		if(!m_font.CreateStockObject(DEFAULT_GUI_FONT)) return -1;

	m_lloc.SetFont(&m_font);
	m_lloc.InsertColumn(0,"name",LVCFMT_LEFT,rect.Width()/2+20);
	m_lloc.InsertColumn(1,"data",LVCFMT_LEFT,rect.Width()/2-60);
	m_lloc.InsertColumn(2,"*",LVCFMT_LEFT,20);

	pDisloc = AfxBeginThread((AFX_THREADPROC)ThreaDisloc,this);
	pDifloc = AfxBeginThread((AFX_THREADPROC)ThreaDifloc,this);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void Cdisloc::OnClose() 
{
		if((OnWaitDisloc==0)||(OnWaitDifloc==0)) return;
	pDisloc->Delete();
	pDifloc->Delete();

 m_ActivDl=1;

	pDl=NULL;	
	ind_loc=0;
	TermLoc=1;
	pDl=NULL;	
	SetEvent(eDisloc);
	SetEvent(eDifloc);
	
	CDialog::OnCancel();
	CDialog::OnClose();
}
void Cdisloc::OnCancel() 
{
}
///////////////////////////////////////////////
LRESULT Cdisloc::OnDisM(WPARAM adr,LPARAM)
{
		CString nam_per, nam_reg,strt,line,str,pr,str_pr,name_type,otl,s,s1,s2,s3,s4;
	int ost,in;
	Elf32_stab* pstab;
	UCHAR* pstabs,*ptc;
	USHORT adrs,adrf;

	int i;
	for(i=0;lrom[i].rom!=0;i++)
	{
		if((adr<lrom[i].ftext) || (adr>lrom[i].etext)) continue;
	if(lrom[i].pstab==0)
		{
//	m_efail="нет отладочной информации";
//	m_efun=""; UpdateData(FALSE);
	m_efail.SetWindowText("нет отладочной информации");//="нет отладочной информации";
	m_efun.SetWindowText("");//=""; UpdateData(FALSE);
		m_lloc.DeleteAllItems( );ind_loc=0;
		return(1);	// нет отладочной информации
		}
	int	k=FunFromAdrRom(i,  adr, str, ost,
				  pstab, pstabs );
		if(k)
			{
		m_lloc.DeleteAllItems( );ind_loc=0;
//	m_efail="нет отладочной информации";
//	m_efun=""; UpdateData(FALSE);
	m_efail.SetWindowText("нет отладочной информации");//="нет отладочной информации";
	m_efun.SetWindowText("");//=""; UpdateData(FALSE);
		return(1);	// нет отладочной информации
			}
///////////////////
//		m_efail=str; UpdateData(FALSE);
		m_efail.SetWindowText(str);//=str; UpdateData(FALSE);
	adrf=(pstab-1)->n_desc;adrs=(pstab)->n_desc;
	adr_fun=pstab->n_value;
		ptc=pstabs+(pstab)->n_strx;
	strt=(const unsigned  char*)ptc;
		in=strt.Find(':');
		if(in==(-1))
		{
//			 m_efail="ошибка при выборе имени функции";
//	m_efun=""; UpdateData(FALSE);
			 m_efail.SetWindowText("ошибка при выборе имени функции");
	m_efun.SetWindowText("");// UpdateData(FALSE);
				return(1);
		}
//		m_efun=strt.Left(in);
		m_efun.SetWindowText(strt.Left(in));
	}	
	UpdateData(FALSE);

	iForStek=i;
	Tadrloc=adr;
	SetEvent(eDisloc);
	return 0;
}
///////////////////////////////////
LRESULT Cdisloc::OnDifM(WPARAM ,LPARAM)
{

	SetEvent(eDifloc);
	return 0;
}
///////////////////////////////////

LRESULT Cdisloc::OnDis(WPARAM adr,LPARAM ) 
{
	CString nam_per, nam_reg,strt,line,str,pr,str_pr,name_type,otl,s,s1,s2,s3,s4;
	int ost,in,flo=0,value;
	Elf32_stab* pstab;
	UCHAR* pstabs,*ptc,type,ch,cht;
	UINT dat,adrt,ft, fp,strx;
	USHORT adrs,adrf,desc;
	union {
		UINT hl[2];
		double dou;
		}fd;
	union {
		UINT dat;
		float datf;
		}fd1;
	double datd;
	char *p2;
	Srom *p1;
	LV_ITEM item;
	item.iItem=0;item.iImage=0;
	int pos=(int)m_lloc.GetFirstSelectedItemPosition();
	if(pos) top_ind=pos;
		m_lloc.DeleteAllItems( );	ind_loc=0;

	for(int i=0;lrom[i].rom!=0;i++)
	{
		if((adr<lrom[i].ftext) || (adr>lrom[i].etext)) continue;
	if(lrom[i].pstab==0)
	{
		m_lloc.DeleteAllItems( );ind_loc=0;
		return(1);	// нет отладочной информации
	}
	int	k=FunFromAdrRom(i,  adr, str, ost,
				  pstab, pstabs );

		if(k)
	{
		m_lloc.DeleteAllItems( );ind_loc=0;
		return(1);	// нет отладочной информации
		}

	adrf=(pstab-1)->n_desc;adrs=(pstab)->n_desc;
	adr_fun=pstab->n_value;
		ptc=pstabs+(pstab)->n_strx;
	strt=(const unsigned  char*)ptc;
		in=strt.Find(':'); if(in==(-1))
		{
				return(1);
		}
	iForStek=i;
	UINT adr_addiu=(pstab)->n_value;
	fp=ReadWord(adr_addiu);
	short int offset_add1=(short int)(fp&0xFFFF);
	int offset_addiu=(int) offset_add1;
		
		CString lo;
	UINT datt;

	int i1;
	for(i1=0;i1<38;i1++)
	{
		lo=name_regs[i1];
		lo.MakeLower();
		if("$sp"==lo)	//name_regs[i])
			break;
	}
	if(i1!=38)
	{
		adrt=(i1*4)+adr_mail+adr_regs;
		fp=ReadWord(adrt);
	}
	///////////////////////////////////////////

		for(int j=1;j<=ost;j++)
		{
			type=	(pstab+j)->n_type;
			desc=(pstab+j)->n_desc;
			strx=(pstab+j)->n_strx;
			int offset_alf=(int)((pstab+j)->n_value);
			value=offset_alf-offset_addiu;
			
			if((type==0x44)||(type==0x84)||(type==0x00)) return(0);
		if(type==0x40)
		{
		nam_per=(const unsigned  char*)(pstabs+strx);
			in=nam_per.Find(':');if(in==(-1)) return(1);
			value=((pstab+j)->n_value);
	if(value==0x1d)	//стековая переменная  
	{
					adrt=(value-1)*4+adr_regs+adr_mail;
									adrt=ReadWord(adrt);

			nam_per=(const unsigned  char*)(pstabs+strx);name_type=nam_per;
			in=nam_per.Find(':');if(in==(-1)) return(1);
			for(int i1=0; i1<=in;i1++) name_type.SetAt(i1,' ');
			name_type.TrimLeft(); name_type.MakeLower();
			if(name_type.GetAt(0)=='s') return 1;
			nam_per=nam_per.Left(in);
				p1=&lrom[iForStek];
		p2=(char*)nam_per.GetBuffer(250);nam_per.ReleaseBuffer(-1);
	CString stnew,*pnew;
	pnew=&stnew;m_efun.GetWindowText(*pnew);
	item.iItem=	OnTypeCtrl(adrt,p1,p2,item.iItem,stnew,adr_fun);
	ind_loc=item.iItem;
			continue;
	}

			if(value>37)
			flo=1; else flo=0;name_type=nam_per;
			for(int i1=0; i1<=in;i1++) name_type.SetAt(i1,' ');
			name_type.TrimLeft(); name_type.MakeLower();
			nam_per=nam_per.Left(in);
				 cht=name_type.GetAt(0);
				 if(isdigit(cht))
				 {
					 cht='t'; name_type="t"+name_type;
				 }
				name_type.SetAt(0,' '); name_type.TrimLeft();
			
			str_pr=nam_per+" ";
			if(flo)
			{
				nam_reg.Format("%s",name_fregs[value-38]);
				str_pr+="("+nam_reg+")"+" ";
			}
			else
			{
				nam_reg=name_regs_st[value-1];
				str_pr+="("+nam_reg;
			}
			ch=nam_reg.GetAt(1);
			if(!flo)
			{
				if(isdigit(ch))
				{
					nam_reg=name_regs[value-1];
					str_pr+=","+nam_reg+") ";
				}
				else
				{
					str_pr+=") ";
				}
			}
	name_loc[ind_loc]=str_pr;name_loc[ind_loc+1]="";
			
			// read register
				if(flo)
				{
			if((cht=='p')||(cht=='r')||(cht=='t'))
			{
		
				 ft=fpere(name_type);
	dat_loc[ind_loc].format=ft;
				if (ft==12)
				{
				adrt=(value-38)*4+adr_fregs+adr_mail;
					fd1.dat=ReadWord(adrt);
			datd=(double )fd1.datf;
	s2=nam_reg;
			datt=(UINT)datd;

	s3="";
			nam_reg.Format("%e",datd);
					str_pr+=nam_reg;
					continue;
				}
				if ((ft==13)||(ft==14))
				{
				adrt=(value-38)*4+adr_fregs+adr_mail;
					fd.hl[0]=ReadWord(adrt);
				adrt=(value-37)*4+adr_fregs+adr_mail;
					fd.hl[1]=ReadWord(adrt);
					nam_reg.Format("%.18g",fd.dou);
	s2=nam_reg;s3=" ";
					str_pr+=nam_reg;
			datt=(UINT)fd.hl[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adrt;ind_loc++;
				s1=name_loc[ind_loc-1];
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
			item.iItem++;
					continue;
				}
				if ((ft==13)||(ft==14))
				{
				adrt=(value-38)*4+adr_fregs+adr_mail;
					fd.hl[0]=ReadWord(adrt);
				adrt=(value-37)*4+adr_fregs+adr_mail;
					fd.hl[1]=ReadWord(adrt);
					nam_reg.Format("%.18g",fd.dou);
	s2=nam_reg;s3=" ";
					str_pr+=nam_reg;
			datt=(UINT)fd.hl[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adrt;ind_loc++;
					
				s1=name_loc[ind_loc-1];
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
			item.iItem++;
					continue;
				}


			}
			adrt=(value-38)*4+adr_fregs+adr_mail;
					dat=ReadWord(adrt);
					nam_reg.Format("0x%X",dat);
	s2=nam_reg;s3=" ";					str_pr+=nam_reg;
					datt=dat;
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adrt;ind_loc++;
				s1=name_loc[ind_loc-1];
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
			item.iItem++;
					continue;
				}
				else
				{

					adrt=(value-1)*4+adr_regs+adr_mail;

					dat=ReadWord(adrt);
					nam_reg.Format("0x%X",dat);
	s2=nam_reg;s3=" ";					str_pr+=nam_reg; 
					datt=dat;
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adrt;ind_loc++;
				s1=name_loc[ind_loc-1];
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
			item.iItem++;
					continue;
				}
			}
/////////////////////////////////////////////////////////////

		if(type==0xa0)
		{
			adrt=fp+value;
			nam_per=(const unsigned  char*)(pstabs+strx);
			name_type=nam_per;
			in=nam_per.Find(':');if(in==(-1)) return(1);
			for(int i1=0; i1<=in;i1++) name_type.SetAt(i1,' ');
			name_type.TrimLeft(); name_type.MakeLower();
			nam_per=nam_per.Left(in);
			 cht=name_type.GetAt(0);
				 if(isdigit(cht))
				 {
					 cht='t'; name_type="t"+name_type;
				 }
				name_type.SetAt(0,' '); name_type.TrimLeft();
			str_pr=nam_per+"(<$sp>+";
			dat=ReadWord(adrt);
					fd1.dat=ReadWord(adrt);
			datd=(double )fd1.datf;
			strt.Format("0x%X",value);
			str_pr+=strt+")= ";s1=str_pr;
			if((cht=='p')||(cht=='r')||(cht=='t'))
			{
		
				 ft=fpere(name_type);
				if (ft==12)
				{
					nam_reg.Format("%e",datd);
					str_pr+=nam_reg;

	s2=nam_reg;s3=" ";
					datt=(UINT)datd;
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adrt;ind_loc++;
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
			item.iItem++;
					continue;
				}
				if ((ft==13)||(ft==14))
				{
					fd.hl[0]=dat;
					fd.hl[1]=ReadWord(adrt+4);
					nam_reg.Format("= %.18g",fd.dou);
	s2=nam_reg;s3=" ";
					datt=(UINT)datd;
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adrt;ind_loc++;
					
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
			item.iItem++;
					continue;
				}
				if ((ft==13)||(ft==14))
				{
					fd.hl[0]=dat;
					fd.hl[1]=ReadWord(adrt+4);
					nam_reg.Format("%.18g",fd.dou);
					str_pr+=nam_reg;
	s2=nam_reg;s3=" ";
					datt=(UINT)fd.dou;
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adrt;ind_loc++;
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
			item.iItem++;
					continue;
				}
			
			}			
			strt.Format("0x%08X",dat);
			str_pr+=strt;
	s2=nam_reg;s3=" ";
					datt=dat;
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adrt;ind_loc++;
					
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
			item.iItem++;
			continue;
		}
		/////////////////////////////////////////////////статическая
		if(type==0x26)
		{
			if((desc>adrf)) return(0);
			adrt=((pstab+j)->n_value);;
			nam_per=(const unsigned  char*)(pstabs+strx);name_type=nam_per;
			in=nam_per.Find(':');if(in==(-1)) return(1);
			for(int i1=0; i1<=in;i1++) name_type.SetAt(i1,' ');
			name_type.TrimLeft(); name_type.MakeLower();
			if(name_type.GetAt(0)=='s') return 1;
			nam_per=nam_per.Left(in);
				p1=lrom;
	p2=(char*)nam_per.GetBuffer(250);nam_per.ReleaseBuffer(-1);
	p1=p1+mul_ind[0];
	item.iItem=OnTypeCtrl(adrt,p1,p2,item.iItem,"",0);
	ind_loc=item.iItem;
			continue;
		}
		////////////////////////////////////////////////статическая
		if(type==0x28)
		{
			if((desc>adrf)) return(0);
			adrt=((pstab+j)->n_value);;
			nam_per=(const unsigned  char*)(pstabs+strx);
			name_type=nam_per;
			in=nam_per.Find(':');if(in==(-1)) return(1);
			for(int i1=0; i1<=in;i1++) name_type.SetAt(i1,' ');
			name_type.TrimLeft(); name_type.MakeLower();
			if(name_type.GetAt(0)=='s') return 1;
			nam_per=nam_per.Left(in);
				p1=lrom;
	p2=(char*)nam_per.GetBuffer(250);nam_per.ReleaseBuffer(-1);
	p1=p1+mul_ind[0];
	item.iItem=OnTypeCtrl(adrt,p1,p2,item.iItem,"",0);
ind_loc=item.iItem;
			continue;
		}
		////////////////////////////////////////////////
/////
		if(type==0x80)
		{
			if((desc>adrf)) return(0);
			adrt=fp+value;
			nam_per=(const unsigned  char*)(pstabs+strx);
			name_type=nam_per;
			in=nam_per.Find(':');if(in==(-1)) return(1);
			nam_per=nam_per.Left(in);
			for(int i1=0; i1<=in;i1++) name_type.SetAt(i1,' ');
			name_type.TrimLeft(); name_type.MakeLower();
			if(name_type.GetAt(0)=='s') return 1;
			nam_per=nam_per.Left(in);
				p1=&lrom[iForStek];
	p2=(char*)nam_per.GetBuffer(250);nam_per.ReleaseBuffer(-1);
//	item.iItem=	OnTypeCtrl(adrt,p1,p2,item.iItem,m_efun,adr_fun);
	CString stnew,*pnew;
	pnew=&stnew;m_efun.GetWindowText(*pnew);
	item.iItem=	OnTypeCtrl(adrt,p1,p2,item.iItem,stnew,adr_fun);
	ind_loc=item.iItem;
			continue;
		}
				m_lloc.EnsureVisible(top_ind,FALSE);

		}
	return(0);
	}
	return(1);
}

void Cdisloc::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
/*	if(m_lloc)
	{
		CRect r;
	CListEditView * ed= (CListEditView *)GetDlgItem(IDC_LLOC);
		ed->GetWindowRect(&r);
		CRect rect(6,56,cx,cy);
		m_lloc.MoveWindow(&rect);

  }
*/
				if(m_lloc)
	{
		CRect r;
		CListEditView * ed= (CListEditView *)GetDlgItem(IDC_LLOC);
		ed->GetWindowRect(&r); ScreenToClient(&r);
		
//		CRect rect(1,46,cx,cy);
		CRect rect(r.left,r.top,cx,cy);

		m_lloc.MoveWindow(&rect);
	}
	if(m_efun)
	{
		CRect r;
		CEdit * ed= (CEdit *)GetDlgItem(IDC_EFUN);
		ed->GetWindowRect(&r); ScreenToClient(&r);
		
		CRect rect(r.left,r.top,cx/3,r.bottom);
		
		m_efun.MoveWindow(&rect);
	}
	if(m_efail)
	{
		CRect r;
		CEdit * ed= (CEdit *)GetDlgItem(IDC_EFAIL);
		ed->GetWindowRect(&r); ScreenToClient(&r);
		
		CRect rect((cx/3)/*r.left*/,r.top,cx,r.bottom);
		
		m_efail.MoveWindow(&rect);
	}

}
/////////////////////////////////////////////
int	Cdisloc::OnTypeCtrl(UINT adr,Srom* p1,char* p2,int nom,CString FuncName,UINT FuncAdr)
{

	CString otl,nn(p2),*p4,res,s1,s2,s3;
	int otv,it,i;
	About_t *p3;
	UINT dat,datt,adrtype, tip;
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
	item.iImage=0;
	item.iItem=nom;

	otl=otl+nn;
	p3=TabDatloc;
	p4=TabNameloc;
	adrtype=adr; otl="";tip=2;
	if(FuncAdr!=0)
	{
	otl=FuncName; adrtype=FuncAdr;tip=3;
	}
	otv=FormType( adrtype,	//
				p1,
				(UCHAR*)p2,
				p3,
				p4,
				(UCHAR*)LPCSTR(otl)
				);
	if(otv)
	{
	if((nn.Find(".")==(-1))&&(nn.Find("[")==(-1)))
	{
		TabDatloc[0].offset=0; TabDatloc[0].type=4;TabNameloc[1]="";
		TabNameloc[0]=nn;
	}
	else
	{
		prmdier("# Не определен тип переменной");
		return item.iItem;
	}

	}


	UINT adrt=adr;

	for(it=0;it<10000;it++)
	{
		if(TabNameloc[it]=="") break;
		switch (TabDatloc[it].type)
		{
		case 0:adrt=adr+TabDatloc[it].offset;
			dat=ReadWord(adrt); 
			dat=dat>>TabDatloc[it].shift;
			dat=dat&SH[TabDatloc[it].len];
		otl.Format("%s",TabNameloc[it]);
					datt=dat;

	s1=otl;
	otl.Format("%u",dat);
	s2=otl;s3=" ";
					datt=(UINT)dat;
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].adr_func=FuncAdr;ind_loc++;
					
					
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
			item.iItem++;
				break;

		case 1:
		case 3:
			adrt=adr+TabDatloc[it].offset;
		 Pko(RMEMP,
		OU,
		 adrt,
		4,	
		&d.ch[0]
		);
		otl.Format("%s",TabNameloc[it]);
		s1=otl;
	otl.Format("%d",d.w[0]);
	s2=otl;
					datt=d.w[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].adr_func=FuncAdr;ind_loc++;
			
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
			item.iItem++;
	break;
		case 2:
		case 11:
			adrt=adr+TabDatloc[it].offset;
		 Pko(RMEMP,
		OU,	
		 adrt,
		1,
		&d.ch[0]
		);
	otl.Format("%s",TabNameloc[it]); s1=otl;
	otl.Format("%u",d.ch[0]); s2=otl; s3=" ";
					datt=d.w[0]&(0xFF);
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].adr_func=FuncAdr;ind_loc++;
			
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
			item.iItem++;
	break;
		case 4:
		case 5:
			adrt=adr+TabDatloc[it].offset;
		 Pko(RMEMP,
		OU,	
		 adrt,
		4,	
		&d.ch[0]
		);
	otl.Format("%s",TabNameloc[it]); s1=otl;
	if(TabDatloc[it].shift) 	s2.Format("0x%08X",d.w[0]);
	else s2.Format("%u",d.w[0]);
	s3=" ";
				datt=d.w[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].adr_func=FuncAdr;ind_loc++;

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
			item.iItem++;
	break;
		case 6:
			adrt=adr+TabDatloc[it].offset;
		 Pko(RMEMP,
		OU,
		 adrt,	
		8,	
		&d.ch[0]
		);
	sprintf(otl.GetBuffer(512),"%s"
		,TabNameloc[it]);otl.ReleaseBuffer(-1);s1=otl;
	sprintf(otl.GetBuffer(512),"%I64d"
		,d.g); otl.ReleaseBuffer(-1);s2=otl;s3=" ";
					datt=d.w[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].adr_func=FuncAdr;ind_loc++;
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
			item.iItem++;

	break;
		
		case 7:
			adrt=adr+TabDatloc[it].offset;
		 Pko(RMEMP,
		OU,
		 adrt,
		8,	
		&d.ch[0]
		);
	sprintf(s1.GetBuffer(512),"%s"
		,TabNameloc[it]);
			s1.ReleaseBuffer(-1);
	sprintf(s2.GetBuffer(512),"%I64u"
		,d.g);
			s2.ReleaseBuffer(-1);s3=" ";
					datt=d.w[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}	
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].adr_func=FuncAdr;ind_loc++;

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
			item.iItem++;
	break;		
		case 8:
			adrt=adr+TabDatloc[it].offset;
		 Pko(RMEMP,
		OU,
		 adrt,	
		2,	
		&d.ch[0]
		);
	s1.Format("%s"
		,TabNameloc[it]);
	s2.Format("%d"
		,(SHORT)d.h);s3=" ";
					datt=d.w[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].adr_func=FuncAdr;ind_loc++;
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
			item.iItem++;
//
					break;
		case 9:
			adrt=adr+TabDatloc[it].offset;
		 Pko(RMEMP,
		OU,	
		 adrt,
		2,	
		&d.ch[0]
		);
			s1.Format("%s",TabNameloc[it]);
			s2.Format("%u",d.h);s3=" ";
					datt=d.h;
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].adr_func=FuncAdr;ind_loc++;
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
			item.iItem++;
	break;
		case 10:
			adrt=adr+TabDatloc[it].offset;
		 Pko(RMEMP,
		OU,
		 adrt,
		1,	
		&d.ch[0]	
		);
	s1.Format("%s",(char)d.ch[0]);
	s2.Format("%d",(char)d.ch[0]); s3=" ";
					datt=d.w[0]&0xFF;
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].adr_func=FuncAdr;ind_loc++;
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
			item.iItem++;
	break;
		case 12:
		case 16:
			adrt=adr+TabDatloc[it].offset;
		 Pko(RMEMP,
		OU,	
		 adrt,
		4,	
		&d.ch[0]
		);
	s1.Format("%s",TabNameloc[it]);
	s2.Format("%e",d.f);s3=" ";
					datt=(UINT)d.f;
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].adr_func=FuncAdr;ind_loc++;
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
			item.iItem++;
	break;	
		case 13:
		case 14:
		case 17:
		case 18:
			adrt=adr+TabDatloc[it].offset;
		 Pko(RMEMP,
		OU,
		 adrt,
		8,	
		&d.ch[0]
		);
			s1.Format("%s"
				,TabNameloc[it]);
			s2.Format("%.18g"
				,d.g);s3=" ";
					datt=d.w[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].adr_func=FuncAdr;ind_loc++;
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
			item.iItem++;
		 break;
		case 19:
			adrt=adr+TabDatloc[it].offset;
			for (i=0;i<4;i++)
		 Pko(RMEMP,
		OU,
		 adrt,
		4,	
		&d.ch[0]
		);
			s1.Format("%s",TabNameloc[it]);
			s2.Format("%08X",d.w);s3=" ";
					datt=d.w[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].adr_func=FuncAdr;ind_loc++;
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
			item.iItem++;
	break;
		case 15:
			int dat19;
			adrt=adr+TabDatloc[it].offset;
		 Pko(RMEMP,
		OU,
		 adrt,
		4,	
		&d.ch[0]
		);
			dat19=d.w[0];
			adrt=adrt+4;
		 Pko(RMEMP,
		OU,	
		 adrt,
		4,	
		&d.ch[0]	
		);
			s1.Format("%s"
				,TabNameloc[it]);
			s2.Format("%d	%d"
				,dat19,d.w[0]); s3=" ";
					datt=d.w[0];
	if(datt!=dat_loc[ind_loc].dat)
	{
	s3="*";
	}
	dat_loc[ind_loc].dat=datt;dat_loc[ind_loc].adr=adr;dat_loc[ind_loc].adr_func=FuncAdr;ind_loc++;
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
			item.iItem++;
			break;

		default:
	otl.Format("# Неизвестный тип переменной, тип=%d",TabDatloc[it].type);
		prmdier(otl);break;	
		}
	}
}
///////////////////////////////////////////////////////////
LRESULT Cdisloc::OnDif(WPARAM ,LPARAM ) 
{
	UINT adr,adrtype,p5;
	CString lo,s3,s2,s1;
   union gg{
		UINT dati[2];
			 double datg;
	  } dg; 
    union gg1{
		float datf;
		UINT dati;
			 double datg;
	  } d; 
	char *p2;
	Srom *p1;
	LV_ITEM item;
	item.iItem=0;item.iImage=0;


	if(NewCol==0)
	{
	 adr=ReadWord(adr_mail + adr_pc);
	OnDis(adr,0); return 0;
	}

	if(NewCol==1)
	{
	if(dat_loc[NewItem].adr!=1)
	{
	if(dat_loc[NewItem].format==12)
	
		{
		d.datf=(float)dfpere(NewLabel);
		CHECK_MEMOP(WdatAdr(dat_loc[NewItem].adr,d.dati));
	}
	if(dat_loc[NewItem].format==13)
	
		{
		dg.datg=dfpere(NewLabel);
		CHECK_MEMOP(WdatAdr(dat_loc[NewItem].adr-4,dg.dati[0]));
		CHECK_MEMOP(WdatAdr(dat_loc[NewItem].adr,dg.dati[1]));
	}
	if((dat_loc[NewItem].format!=12)&&(dat_loc[NewItem].format!=13))
	{
		d.dati=fpere(NewLabel);
		CHECK_MEMOP(WdatAdr(dat_loc[NewItem].adr,d.dati));
	}
		adr=ReadWord(adr_mail + adr_pc);
		OnDis(adr,0); return 0;
	}
	else
	{
				s1=m_lloc.GetItemText(NewItem,0);
				p1=lrom;
	p2=(char*)s1.GetBuffer(250);s1.ReleaseBuffer(-1);
	if(dat_loc[NewItem].tip==2)	//static
	{
	s2="";adrtype=dat_loc[NewItem].adr_perem;
	OnTypeSetCtrl(adrtype,p1,p2,NewLabel,4,(UCHAR*)LPCSTR(s2) ,0);
	}
	else //stek
	{
	CString *pnew;
	pnew=&s2;m_efun.GetWindowText(*pnew);
	p5=adr_fun;
	OnTypeSetCtrl(adrtype,p1,p2,NewLabel,4,(UCHAR*)LPCSTR(s2) ,p5);
	}
	 adr=ReadWord(adr_mail + adr_pc);
	OnDis(adr,0);
	return 0;
	}
	/////////////////////

}


	return 0;
}
//////////////////////////////////
void Cdisloc::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);
	Resize();	
}
////////////////
void Cdisloc::Resize()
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
///////////////////////////////////////
void	Cdisloc::OnTypeSetCtrl(UINT adr,Srom* p1,char* p2,CString str,UINT air_tip,CString FuncName,UINT FuncAdr )
{
	CString otl,nn(p2),*p4,res;
	int otv,it;
	About_t *p3;
	UINT dat2,dat,dat1,adrtype;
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
	p3=TabDatloc;
	p4=TabNameloc;
	adrtype=adr;
	if(FuncAdr!=0)	//стековая переменная
	{
	adrtype=FuncAdr;
	}
	otv=FormType( adrtype,	//
				p1,
				(UCHAR*)p2,
				p3,
				p4,
				(UCHAR*)LPCSTR(FuncName)
				);
	if(otv)
	{
	if((nn.Find(".")==(-1))&&(nn.Find("[")==(-1)))
	{
		TabDatloc[0].offset=0; TabDatloc[0].type=air_tip;TabNameloc[1]="";
		TabNameloc[0]=nn;
	}
	else
	{
		prmdi("# Не определен тип переменной");
		return;
	}

	}


	if(TabNameloc[1]!="")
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
		if(TabNameloc[it]=="") break;
		switch (TabDatloc[it].type)
		{
		case 0:adrt=adr+TabDatloc[it].offset;
			dat1=fpere(str);
		dat1=dat1&SH[TabDatloc[it].len];
			dat1=dat1<<TabDatloc[it].shift;
			 dat2=SH[TabDatloc[it].len]<<TabDatloc[it].shift;
			dat2=dat2^0xFFFFFFFF;
			dat=ReadWord(adrt); 
			dat=dat&dat2;dat=dat|dat1;
				CHECK_MEMOP(WdatAdr(adrt,dat));

			break;

		case 1:
		case 3:
			adrt=adr+TabDatloc[it].offset;
			dat=(int)fpere(str);
			CHECK_MEMOP(WdatAdr(adrt,dat));
			break;

		case 2:
		case 11:
			adrt=adr+TabDatloc[it].offset;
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
			adrt=adr+TabDatloc[it].offset;
			dat=(UINT)fpere(str);
			CHECK_MEMOP(WdatAdr(adrt,dat));
			break;

			
		case 6:
			adrt=adr+TabDatloc[it].offset;
			d.g=(LONGLONG)dfpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,	
		 adrt,
		8,	
		&d.ch[0]
		), 8);
			break;
		
		case 7:
			adrt=adr+TabDatloc[it].offset;
			d.g=(LONGLONG)dfpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adrt,
		8,	
		&d.ch[0]	
		), 8);
			break;
		
		case 8:
			adrt=adr+TabDatloc[it].offset;
			d.h=(short)fpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adrt,
		2,	
		&d.ch[0]	
		), 2);
			break;
		case 9:
			adrt=adr+TabDatloc[it].offset;
			d.h=(USHORT)fpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adrt,
		2,	
		&d.ch[0]
		), 2);
			break;
		case 10:
			adrt=adr+TabDatloc[it].offset;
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
			adrt=adr+TabDatloc[it].offset;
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
			adrt=adr+TabDatloc[it].offset;
			d.d=dfpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,
		 adrt,
		8,	
		&d.ch[0]
		), 8);

			break;
		
		case 19:
			adrt=adr+TabDatloc[it].offset;
			d.w=fpere(str);
		CHECK_PKO(Pko(WMEMPSET,
		OU,	
		 adrt,
		4,	
		&d.ch[0]
		), 4);
			break;

		default:
	otl.Format("# Неизвестный тип переменной, тип=%d",TabDatloc[it].type);
		prmdier(otl);break;	
		}
	}
}
///////////////////////////////////
DWORD WINAPI ThreaDisloc(LPVOID lpParam)
{
			Cdisloc* pW = (Cdisloc*)lpParam;

	for(;;)
	{
		OnWaitDisloc=1;
					WaitForSingleObject(eDisloc, INFINITE);
	  	 ResetEvent(eDisloc);
	if(TermLoc)
	{
	ExitThread(TRUE);
}
		OnWaitDisloc=0;

		pW->OnDis(Tadrloc,0);
	}
}
//////////////////////////////////////////////////////////
DWORD WINAPI ThreaDifloc(LPVOID lpParam)
{
			Cdisloc* pW = (Cdisloc*)lpParam;

	for(;;)
	{
		OnWaitDifloc=1;
					WaitForSingleObject(eDifloc, INFINITE);
	  	 ResetEvent(eDifloc);
if(TermLoc)
{//TermLoc=0;
	ExitThread(TRUE);
}
		OnWaitDifloc=0;

		pW->OnDif(0,0);
	}
}
//////////////////////////////////////////////////////////

////////////////////////////////////////////////////
void Cdisloc::OnDCopy() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Copy();	
}

void Cdisloc::OnDCut() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Cut();
	
}

void Cdisloc::OnDPaste() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Paste();
	
}

// Diadma.cpp : implementation file
//

#include "stdafx.h"
#include "Ldbg.h"
#include "Diadma.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDiadma dialog
#define WM_MDI192                      WM_APP+192
extern HANDLE eDma ;
extern int WriteDMA(UINT adrp, UINT dat);
extern UINT ReadDMA(UINT adrp);
extern UINT PtoF(UINT adr);
extern UINT fpere(CString str);
UINT stopTH;
DWORD WINAPI ThreaDma(LPVOID lpParam);
HWND hDma;
CString fDma;
HANDLE Globdma;
DWORD  Treaddma;
HANDLE hTrDma;
CWinThread *pDma;
CDiadma::CDiadma(CWnd* pParent /*=NULL*/)
	: CIMultiAccelDialog(CDiadma::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDiadma)
	m_edita = _T("");
	m_editd = _T("");
	//}}AFX_DATA_INIT
}


void CDiadma::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDiadma)
	DDX_Text(pDX, IDC_EDITA, m_edita);
	DDV_MaxChars(pDX, m_edita, 8);
	DDX_Text(pDX, IDC_EDITD, m_editd);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDiadma, CDialog)
	//{{AFX_MSG_MAP(CDiadma)
	ON_WM_CLOSE()
	ON_MESSAGE(WM_MDI192, OnM)
	ON_BN_CLICKED(IDC_R, OnRN)
	ON_BN_CLICKED(IDC_PR, OnPrN)
	ON_BN_CLICKED(IDC_W, OnWN)
	ON_BN_CLICKED(IDC_PW, OnPwN)
	ON_COMMAND(ID_D_COPY, OnDCopy)
	ON_COMMAND(ID_D_CUT, OnDCut)
	ON_COMMAND(ID_D_PASTE, OnDPaste)

	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDiadma message handlers

void CDiadma::OnR() 
{
	CString s;
	UINT adr,dat;

	m_edita.TrimLeft();
	s="0x"+m_edita;
	adr=fpere(s);
	dat=ReadDMA(adr); m_editd.Format("0x%08X",dat);
	::SendMessage(hDma,WM_MDI192,0,0);
	
}


void CDiadma::OnPr() 
{
	CString s;
	UINT adr,dat;

	m_edita.TrimLeft();
	s="0X"+m_edita;
	adr=fpere(s);adr+=4;m_edita.Format("%08X",adr);
	dat=ReadDMA(adr);
	
	m_editd.Format("0x%08X",dat);
	::SendMessage(hDma,WM_MDI192,0,0);

	
}

void CDiadma::OnW() 
{
	CString s;
	UINT adr,dat;

	m_edita.TrimLeft();
	s="0X"+m_edita;
	adr=fpere(s); m_editd.TrimLeft();
	dat=fpere(m_editd);
	WriteDMA(adr,dat);
	
}

void CDiadma::OnPwN()
{
	UpdateData(TRUE);
	fDma="+W";
	SetEvent(eDma);

}
void CDiadma::OnPrN()
{
	UpdateData(TRUE);
	fDma="+R";
	SetEvent(eDma);
}
void CDiadma::OnWN()
{
	UpdateData(TRUE);
	fDma="W";
	SetEvent(eDma);
}
void CDiadma::OnRN()
{
	UpdateData(TRUE);
	fDma="R";
	SetEvent(eDma);
}
	
void CDiadma::OnPw() 
{
	CString s;
	UINT adr,dat;
	m_edita.TrimLeft();
	s="0X"+m_edita;m_editd.TrimLeft();
	adr=fpere(s);adr+=4;
	m_edita.Format("%08X",adr);dat=fpere(m_editd);
	WriteDMA(adr,dat);
	
	::SendMessage(hDma,WM_MDI192,0,0);
	
}

BOOL CDiadma::OnInitDialog() 
{
	CDialog::OnInitDialog();
		hDma=m_hWnd;

	
	m_edita="";m_editd=""; UpdateData(FALSE);	
	///////////////указатели функций
stopTH=0;

	pDma = AfxBeginThread((AFX_THREADPROC)ThreaDma,this);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
////////////////////////////////////////////////////////////////////////
DWORD WINAPI ThreaDma(LPVOID lpParam)
{
		CDiadma* pW = (CDiadma*)lpParam;


	for(;;)
	{
				WaitForSingleObject(eDma, INFINITE);
	  	 ResetEvent(eDma);
	 if(stopTH!=0) 
		 ExitThread(0);


		 if(fDma=="R")

		 {
			 pW->OnR();
			 continue;
		 }
		 if(fDma=="W")

		 {
			 pW->OnW();continue;
		 }
		 if(fDma=="+R")

		 {
			 pW->OnPr();continue;
		 }
		 if(fDma=="+W")

		 {
			 pW->OnPw();continue;
		 }


	 if(stopTH==0) continue;
		 ExitThread(0);
	}
}
//////////////////////////////////////////
LRESULT CDiadma::OnM(WPARAM ,LPARAM ) 
{

UpdateData(FALSE);
return 0;
}
void CDiadma::OnClose() 
{
pDma->Delete();
	stopTH=1;
	fDma="R";
	SetEvent(eDma);
	
	CDialog::OnClose();
}

////////////////////////////////////////////////////
void CDiadma::OnDCopy() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Copy();
	
}

void CDiadma::OnDCut() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Cut();
	
}

void CDiadma::OnDPaste() 
{
	CEdit*	Focused	=	(CEdit*)GetFocus();
	Focused->Paste();
	
}



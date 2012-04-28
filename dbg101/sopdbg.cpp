// Ldbg.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"

#include "Ldbg.h"

#include "MainFrm.h"
#include "ChildFrm.h"
#include "sopdbgDoc.h"
#include "sopdbgView.h"
#include "newmem.h"
#include "ComandBar.h"

#include "Rf.h"
#include "Dr.h"
#include "Dm.h"
#include "DismBar.h"

#include "Diadma.h"
#include "Disloc.h"
#include "editcmd.h"

#include "visawrap.h"
#include "sharedmem.h"
#include "AppLock.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CEditView* ev,*evdoc;
extern int	open_write;
#define WM_MDI19                      WM_APP+19
#define WM_MDI20                      WM_APP+20
#define	COM	1		//	команда
#define	WREG	2	//	запись на регистр
#define	RREG	3	//	чтение с регистра
#define	WMEMP	4	//	запись по программному адресу
#define	RMEMP	5	//	чтение по программному адресу
#define	WMEMF	6	//	запись по физическому адресу
#define	WMEMF26	26	//	запись по физическому адресу
#define	RMEMF	7	//	чтение по физическому адресу
#define	RESPKO	8	//	сброс ПКО
#define	WMEMPS	9	//	запись слова по программному адресу
					//	без инвалидизации
#define	RESET	10	//	
#define	INTER	11	//	
#define RTmrD	0xC
#define RRecD	0xD
#define RRec2	0xE
#define RAcR2	0x12
#define RAcW2	0x13
#define RAcRD	0X14
#define RAcWD	0x15
#define RAcTD	0x1A
#define RD	0
#define RA	1
#define RRate	2
#define REvnt	3
#define RReset	5
#define RRec	0xF
#define RAcR	0X10
#define RAcW	0x11
#define RAcCh	0x1B
#define	DIMA_PKO	0xFF //	

void ThreadStop(void);
CString OnGlob(CString name);

int NewRegs(void);

void ThreadReset(void);
void ThreadGo(void);
void ThreadInter(void);

CString StrAdr;//="192.168.5.65";
CString SOPNAME;//="raadog";
//UINT PORTSOP=700;
UINT PORTSOPZ=750;
UINT nPORT=800;
int FLAG=0,temp_ex=0;
int crc=0;
int WBufComFa26(UINT adr, int len, UCHAR *buf);

//int ZAPRET=0;

//int Priem(void* lpBuf, int nBufLen, int nFlags );

void FromIni(void);
void InIni(void);

CString Probel(CString in);

int estdos=0;

union
{
	int i;
	UCHAR b[4];
}un;
//extern int PkoWr(UCHAR ou,UINT nom,int kol,UCHAR *per);

///////////////////////////////////////////////////////////////////
int OnLoadMro(CString name);
int OnLoadRom(void);
void OnStartCom(void);
int WBufComFa(UINT adr, int len, UCHAR *buf);
int InitCom(void);
void OnNastr(void);
void OnTa(void) ; 

HANDLE hCom2=NULL;
UINT baut=9600;
//CString a="COM1";
CString a="COM2";
extern DCB dcb;
extern BOOL fSuccess;
COMMTIMEOUTS tout;


extern int Pko(UINT rez,
		UCHAR ou,
		UINT adr,
		int kol,
		UCHAR *buf	
		);
 BOOL m_Activmem=TRUE;
extern CNewmem* pMem;
extern UINT AdrForLov;
extern UINT PtoF(UINT adr);
extern UCHAR	OU;
extern CString str_regs;
extern CString str_mem;
extern CString str_new_mem;
extern int WdatAdr(UINT adr, UINT dat);
extern BOOL dirVis;
extern BOOL lineVis;
extern BOOL stopVis;
extern UINT adr_regs;
extern UINT adr_pc;
extern UINT adr_cause;
extern UINT adr_fregs;
extern int last_nom;
extern CString last_file, last_select;
extern HWND m_W;
extern HWND hCom;
extern CDr* pDr;
extern Cdisloc* pDl;
extern int WriteDMA(UINT adrp, UINT dat);
//extern void PuskCPU(void);
extern int InitKernel();
extern CDm* pDm;
extern CDismBar* pDism;
typedef struct _m_bp{
	UINT pr;	//признаки
	UINT adr;
	UINT save;
	UINT count;
}M_BP;
extern M_BP m_bp[];
HANDLE eDirective ;
HANDLE eDma ;
HANDLE eDisloc ;
HANDLE eDifloc ;
HANDLE eDisr ;
HANDLE eDifr ;
HANDLE eDisglob ;
HANDLE eDifglob;
HANDLE eDismem ;
HANDLE eDifmem;

extern HANDLE kDirective ;

CComandBar *pCom = 0;

extern int NomToAdr( CString str, UINT& adr);
extern void prmdier(CString str);
extern CLdbgDoc* doc;
extern CString direct,Errs,strmdi;
extern CString ms_bp[];
extern int on_byte;
extern int on_model;
extern UINT paus;
HWND m_W;
HWND m_W2;
HWND m_WApp;
CWnd wn;
extern int WriteCom(int col,UCHAR* buf);
extern void prmdi(CString str);
extern CString out,out1;
extern CString direct;
extern CString fName;
extern UCHAR bufpr[], bufper[];
extern int ReadCom(int col,UCHAR* buf);
extern int LoadRom(CString name);
extern int InitCom();
//extern int InitComDMA();
extern int Zapros(void);
extern void prsoob(CString b);
extern void prmdi(CString b);
HANDLE Globkolp;
DWORD  Treadidp;
HANDLE hTrModel;
extern void ThreaDeb(LPDWORD lpdwParam);
CRf Rf;
CDm Dm;
BOOL m_ActivAc=FALSE;
BOOL m_ActivDr=TRUE;
BOOL m_ActivDm=TRUE;
BOOL m_ActivDl=TRUE;
BOOL m_ActivDMA=TRUE;
BOOL m_ActivRESET=TRUE;
BOOL m_ActivINTER=TRUE;
CMultiDocTemplate* pDocT;
char bufp[1000];
CString DefaultDir,SystemDir,StartBin="", StartTimestamp;
union
{
	UINT w[3210];
UCHAR c[12840];
}buf_Top;

/////////////////////////////////////////////////////////////////////////////
// CLdbgApp
BEGIN_MESSAGE_MAP(CLdbgApp, CWinApp)
	//{{AFX_MSG_MAP(CLdbgApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
	ON_COMMAND(ID_TARGET, OnTarget)
	ON_COMMAND(ID_CRMOD, OnCrmod)
	ON_COMMAND(ID_STD, OnStd)
	ON_COMMAND(ID_CMD, OnCmd)
	ON_COMMAND(ID_DR, OnDr)
	ON_UPDATE_COMMAND_UI(ID_DR, OnUpdateDr)
	ON_COMMAND(ID_DM, OnDm)
	ON_UPDATE_COMMAND_UI(ID_DM, OnUpdateDm)
	ON_COMMAND(IDD_DMA, OnDma)
	ON_COMMAND(IDD_RESET, OnReset)
	ON_COMMAND(ID_DL, OnDl)
	ON_UPDATE_COMMAND_UI(ID_DL, OnUpdateDl)
	ON_UPDATE_COMMAND_UI(IDD_DMA, OnUpdateDma)
	ON_UPDATE_COMMAND_UI(IDD_RESET, OnUpdateReset)
	ON_COMMAND(ID_FILE_NEW, OnFileNew)
	ON_COMMAND(ID_OPEN_WRITE, OnOpenWrite)
	ON_COMMAND(ID_STEP, OnStep)
	ON_UPDATE_COMMAND_UI(ID_STEP, OnUpdateStep)
	ON_UPDATE_COMMAND_UI(ID_NEXT, OnUpdateNext)
	ON_COMMAND(ID_NEXT, OnNext)
	ON_UPDATE_COMMAND_UI(ID_GOCUR, OnUpdateGocur)
	ON_COMMAND(ID_GOCUR, OnGocur)
	ON_COMMAND(ID_INTER, OnInter)
	ON_UPDATE_COMMAND_UI(IDD_INTER, OnUpdateInter)
	ON_COMMAND(ID_STOP, OnStop)
	ON_COMMAND(ID_GO, OnGo)
	ON_COMMAND(ID_FILE_OPEN, OnFileOpen)
	ON_COMMAND(ID_CONTIN, OnContin)
	ON_UPDATE_COMMAND_UI(ID_CONTIN, OnUpdateContin)
	ON_COMMAND(ID_MEM, OnMem)
	ON_COMMAND(IDD_INTER, OnInter)
	ON_UPDATE_COMMAND_UI(ID_MEM, OnUpdateMem)
	//}}AFX_MSG_MAP
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
	// Standard print setup command
	ON_COMMAND(ID_FILE_PRINT_SETUP, CWinApp::OnFilePrintSetup)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLdbgApp construction

CLdbgApp::CLdbgApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CLdbgApp object

CLdbgApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CLdbgApp initialization
#include "Dima_Files/Dima_Func.h"

extern int Stend_Type;
BOOL flag_Kreit = TRUE;
//BOOL flag_TNA_CBK = FALSE;
//BOOL flag_KIA_CBK = FALSE;
extern CString st_param;
void OnStartCom1(CString St_F_Name);
///

BOOL CLdbgApp::InitInstance()
{
	// Added to allow only 1 instance of application in the system
	if (!InstanceExists())
		LockInit();
	else
	{
		MessageBox(NULL, TEXT("Already running!"), TEXT("Error"), 16);
		return FALSE;
	};
	StartTimestamp = CTime::GetCurrentTime().Format(TEXT("%d.%m.%y (%a) %H.%M.log"));

	CString csCaption;
	csCaption.LoadString(IDR_MAINFRAME);
	CWnd *pWnd=CWnd::FindWindow(NULL,csCaption);
	if(pWnd!=NULL)
	{
		if(pWnd->IsIconic())
		{
			pWnd->ShowWindow(SW_RESTORE);
		}
		pWnd->SetForegroundWindow();
		return FALSE;
	}

	AfxEnableControlContainer();
	if (!AfxOleInit())
	{
		AfxMessageBox(IDS_OLE_INIT_FAILED);
		return FALSE;
	}
#ifdef _DEBUG
	//MessageBox(0, "Attach debugger...", "Hey!", 32);
#endif

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	// Change the registry key under which our settings are stored.
	// You should modify this string to be something appropriate
	// such as the name of your company or organization.
	SetRegistryKey(_T("SopDBG for MKPA"));

	LoadStdProfileSettings(9);  // Load standard INI file options (including MRU)

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(
		IDR_LDBGTYPE,
		RUNTIME_CLASS(CLdbgDoc),
		RUNTIME_CLASS(CChildFrame), // custom MDI child frame
		RUNTIME_CLASS(CLdbgView));
	AddDocTemplate(pDocTemplate);
	pDocT=pDocTemplate;
	// create main MDI Frame window
	CMainFrame* pMainFrame = new CMainFrame;
	if (!pMainFrame->LoadFrame(IDR_MAINFRAME))
		return FALSE;
	m_pMainWnd = pMainFrame;

	// Parse command line for standard shell commands, DDE, file open
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);
	m_W=pMainFrame->m_hWnd;
	m_W2=pMainFrame->m_hWnd;
	eDma = CreateEvent( NULL, TRUE, FALSE, NULL);
	eDirective = CreateEvent( NULL, TRUE, FALSE, NULL);
	kDirective = CreateEvent( NULL, TRUE, FALSE, NULL);
	eDisloc = CreateEvent( NULL, TRUE, FALSE, NULL);
	eDifloc = CreateEvent( NULL, TRUE, FALSE, NULL);
	eDisr = CreateEvent( NULL, TRUE, FALSE, NULL);
	eDifr = CreateEvent( NULL, TRUE, FALSE, NULL);

	eDisglob = CreateEvent( NULL, TRUE, FALSE, NULL);
	eDifglob= CreateEvent( NULL, TRUE, FALSE, NULL);
	eDismem = CreateEvent( NULL, TRUE, FALSE, NULL);
	eDifmem= CreateEvent( NULL, TRUE, FALSE, NULL);


	GetCurrentDirectory(1000, &bufp[0]);  // найти текущую директорию
	////////////////////////
	////////////////////////
	fName=(char*)bufp; 
	DefaultDir=fName;
	SystemDir=theApp.m_pszHelpFilePath;
	int i=SystemDir.ReverseFind('\\');   
	SystemDir=SystemDir.Left(i+1);           //Это путь.
	fName+="\\Results.txt"; // добавили к пути имя 
	CStdioFile myFile;
	myFile.Open(fName,CFile::modeCreate|CFile::modeReadWrite,NULL);
	myFile.WriteString("# Протокол отладки ");
	myFile.Close();

	MemInit();

	// Dispatch commands specified on the command line
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;
	// The main window has been initialized, so show and update it.
	m_nCmdShow=SW_SHOWMAXIMIZED;
	pMainFrame->ShowWindow(m_nCmdShow);
	pMainFrame->UpdateWindow();

	CloseAllDocuments(TRUE);
	FromIni();

///	InitCom();
//////////////////////////////////////////////
//////////////////////////////////////////////
//// Добавление инициализации для КИА ЦВМ101
//////////////////////////////////////////////
#include "Dima_Files\Type_Stend.h"
	CString tmp_st = "KIACBK" ; ///getenv("SM_TypSC"); // FIXME
	CString tmp_st_mod = getenv("SM_Mod");
	/////////////////
//	tmp_st = "KIABVMm"; // For test
//	tmp_st = "KIAV4U"; // For test
//	tmp_st = "NOK1VM"; // For test
//	tmp_st = "KIACBKr"; // For test
	/////////////////
	if(tmp_st == "KIA101") {Stend_Type = KIA101; flag_Kreit = TRUE;}
	if(tmp_st == "TNAR3k") {Stend_Type = TNAR3K; flag_Kreit = TRUE;}
	if(tmp_st == "NK1101") {Stend_Type = NK1101; flag_Kreit = FALSE;}
	//if(tmp_st == "NK2101") {Stend_Type = NK2101; flag_Kreit = FALSE;}
	if(tmp_st == "KIACBK") {Stend_Type = KIACBK; flag_Kreit = TRUE;}
	//if(tmp_st == "TNAVM") {Stend_Type = TNAVM; flag_Kreit = TRUE;}
	if(tmp_st == "TNACBK") {Stend_Type = TNACBK; flag_Kreit = TRUE;}
	//if(tmp_st == "NK2CBK") {Stend_Type = NK2CBK; flag_Kreit = TRUE;}
	if(tmp_st == "SCMVS") {Stend_Type = SCMVS; flag_Kreit = FALSE;}
	if(tmp_st == "MODEL") {Stend_Type = MODEL; flag_Kreit = FALSE;}
	if(tmp_st == "ETTCBK") {Stend_Type = ETTCBK; flag_Kreit = FALSE;}
	if(tmp_st == "NK1BCVMC") {Stend_Type = NK1BCVMC; flag_Kreit = FALSE;}
	if(tmp_st == "NK1SVM") {Stend_Type = NK1SVM; flag_Kreit = FALSE;}
	if(tmp_st == "NK1BVM") {Stend_Type = NK1BVM; flag_Kreit = FALSE;}

	if(tmp_st == "KIAV4U") {Stend_Type = KIAV4U; flag_Kreit = FALSE;}
//	if(tmp_st == "NOKV4U") {Stend_Type = NOKV4U; flag_Kreit = FALSE;}

	if(tmp_st == "TNAV4U") {Stend_Type = TNAV4U; flag_Kreit = FALSE;}
	if(tmp_st == "KIABVM")
	{	
		if(tmp_st_mod == "BVMm") {Stend_Type = KIABVMm; /*MessageBox(NULL,"","",MB_OK);*/}
		else { Stend_Type = KIABVM;}

		flag_Kreit = TRUE;
	}
	if(tmp_st == "KIABVMm") {Stend_Type = KIABVMm; flag_Kreit = TRUE;}
	if(tmp_st == "NOK1VM") {Stend_Type = NOK1VM; flag_Kreit = FALSE;}

	if(tmp_st == "KIABCVMc")   {Stend_Type = KIABCVMS; flag_Kreit = TRUE;}
	if(tmp_st == "KIABCVMc01") {Stend_Type = KIABCVMS01; flag_Kreit = TRUE;}
	if(tmp_st == "KIACBKr") {Stend_Type = KIACBKR; flag_Kreit = TRUE;}

	//tmp
	//Stend_Type = KIABVMm;

	if(Stend_Type == 0xFFFF) {MessageBox(NULL, "Не определен тип стенда контроля!", "Ошибка инициализации", MB_ICONERROR); return FALSE;}

	
	/////////////////
	Init_All();
///////////////////////////////////////////////

	///!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!11111
/////////////////////////////
	if (mclient->IsValid())
	{
		//MessageBox(0, mclient->RxMsg()->data, "File", 16);
		//OnStartCom1(CString(mclient->RxMsg()->data));
	}
	//else
		OnStartCom1(m_lpCmdLine);
	//MessageBox(NULL, m_lpCmdLine, "", MB_OK);
	estdos=1;
//////////////////

 return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
		// No message handlers
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// App command to run the dialog
void CLdbgApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// CLdbgApp commands

void CLdbgApp::OnTarget() 
{
//!!!!!!!!!!!!!!//WdatAdr(0xA0000250,0x1234);	//	для ТНА ЦВМ101
	for(int i=0; i<10; i++)
	{
		int a=ReadCom(1,bufpr);
		if(!a) continue;
		// здесь выполнить необходимые действия по настройке 
		// целевой машины
		CStdioFile myFile;
		myFile.Open(fName,CFile::modeCreate|CFile::modeWrite,NULL);
			
			myFile.WriteString("# Сеанс отладки  ");
			
		myFile.Close();
	CTime	 t=CTime::GetCurrentTime();
	int	d=t.GetDay();
	int	m=t.GetMonth();
	int	y=t.GetYear();
	int	h=t.GetHour();
	int	min=t.GetMinute();
	int	s=t.GetSecond();
	out.Format("#   %02d.%02d.%4d    %02d:%02d:%02d   ",d,m,y,h,min,s);
	prmdi(out);
		return;
	}
		::MessageBox(NULL,"Не установлена связь с целевой машиной",NULL , 
				MB_OK|MB_ICONINFORMATION);
	
}
////////////////////////////////////////////////////////
void CLdbgApp::OnCrmod() 
{
	
}

void CLdbgApp::OnStd() 
{
	
	m_ActivAc=TRUE;
	direct="";
	if(!pCom)
	{

	hTrModel=::CreateThread(NULL,
		0,(LPTHREAD_START_ROUTINE)ThreaDeb,&Globkolp,0,&Treadidp);
	

//---------------------------------------------------		
	CComandBar *p= new CComandBar();
			pCom=p;
	CMainFrame* pFrame = (CMainFrame*)GetMainWnd();
	p->Create(pFrame);
	p->OnInitBar();
	p->EnableDocking(CBRS_ALIGN_BOTTOM | CBRS_ALIGN_TOP);
	pFrame->DockControlBar(p);
//---------------------------------------------------	
	
	}
	Sleep(1);
	CStdioFile myFile;
	myFile.Open(fName,CFile::modeCreate|CFile::modeReadWrite,NULL);
			
			myFile.WriteString("# Протокол отладки ");
			
		myFile.Close();
	CTime	 t=CTime::GetCurrentTime();
int	d=t.GetDay();
int	m=t.GetMonth();
int	y=t.GetYear();
int	h=t.GetHour();
int	min=t.GetMinute();
int	s=t.GetSecond();
	out.Format("  %02d.%02d.%4d    %02d:%02d:%02d   ",d,m,y,h,min,s);
	out="# Сеанс отладки  "+out;
	prmdi(out);

//WdatAdr(0xA0000250,0x1234);	для варианта ТНА ЦВМ101
	//////////////////////////////////////////////////////////
	// обнуление массива точек останова
	for (int j=0; j<1000;j++) m_bp[j].pr=0;
	//снять маску внешнего прерывания RQM
//	WdatAdr(0xA8000040,0x00AA02AA);
////	WdatAdr(0xA8000048,0x0);

	for(int i=0; i<1000; i++)
	{
		CWaitCursor jj;
		
		// здесь выполнить необходимые действия по настройке 
		// целевой машины
//		prmdi("# Cвязь с целевой машиной установлена !!");
		//Beep(3000,200); 
		//Sleep(10);Beep(2000,200);Sleep(18);Beep(3000,200);
		return;
	}
//		prmdier("# Не установлена связь с целевой машиной"); 
				
}


void CLdbgApp::OnCmd() 
{

//---------------------------------------------------		
	CComandBar *p= new CComandBar();
			pCom=p;
	CMainFrame* pFrame = (CMainFrame*)GetMainWnd();
	p->Create(pFrame);
	p->OnInitBar();
	p->EnableDocking(CBRS_ALIGN_BOTTOM | CBRS_ALIGN_TOP);
	pFrame->DockControlBar(p);
//---------------------------------------------------	
	
}

void CLdbgApp::OnNostd() 
{
}


void CLdbgApp::OnDr() 
{
	if(pDr==NULL)
	{
	Rf.DoModal();
	}

	else
	{
			wn.MessageBox("Закройте существующее окно \"Displey registers\" ",
				"",MB_OK|MB_ICONQUESTION);
	}
}

void CLdbgApp::OnUpdateDr(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ActivDr);

	
}


void CLdbgApp::OnDm() 
{
		if(pDism==NULL)
	{
			CDm *p= new CDm();
			pDm=p;
	p->Create(IDD_MF,NULL);

	}

	else
	{
			wn.MessageBox("Закройте существующее окно \"Displey memory\" ",
				"",MB_OK|MB_ICONQUESTION);
	}

}

void CLdbgApp::OnUpdateDm(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ActivDm);
	
}

void CLdbgApp::OnDma() 
{
			CDiadma *p= new CDiadma();
	p->Create(IDD_DIADMA,NULL);
	
}

void CLdbgApp::OnDl() 
{
			Cdisloc *p= new Cdisloc();
			pDl=p;
	p->Create(IDD_DISLOC,NULL);
	m_ActivDl=FALSE;
	
}

void CLdbgApp::OnUpdateDl(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ActivDl);
	
}

void CLdbgApp::OnUpdateDma(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ActivDMA);
	
}

void CLdbgApp::OnUpdateReset(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ActivRESET);
}


void CLdbgApp::OnFileNew() 
{
	open_write=1;
CWinApp::OnFileNew ();//open_write=0;	
}

void CLdbgApp::OnOpenWrite() 
{
	open_write=1;
CWinApp::OnFileOpen ();//open_write=0;	
		SetCurrentDirectory( LPCTSTR (DefaultDir ));
	
}

void CLdbgApp::OnStep() 
{

	direct="step";
	::SendMessage(hCom,WM_MDI19,0,0);
}

void CLdbgApp::OnUpdateStep(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ActivAc);
	
}

void CLdbgApp::OnUpdateNext(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ActivAc);
	
}

void CLdbgApp::OnNext() 
{
	direct="next";
	::SendMessage(hCom,WM_MDI19,0,0);
	
}

void CLdbgApp::OnUpdateGocur(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ActivAc);
	
}

void CLdbgApp::OnGocur() 
{

	CString s,st1,st;
	UINT adr;
	if(last_file=="") return;
	doc=(CLdbgDoc*)theApp.OpenDocumentFile(last_file);
	POSITION pos=doc->GetFirstViewPosition();
	ev=(CEditView*)doc->GetNextView(pos);
	CEdit &a=ev->GetEditCtrl();//last_file=s1;
	last_nom=a.LineFromChar();
	if((last_select=="")&&(last_file==""))
		{
			//Beep(200,200); return;
		}
		st1.Format("%d",last_nom+1); st=last_file+":"+st1;
		if (NomToAdr( st,  adr))
		{
			//Beep(200,200); return;
		}
		direct="tbreak";
	direct=direct+ " " +st;//+" continue"; 
	direct=direct+"; continue";


	

	::SendMessage(hCom,WM_MDI19,0,0);
}

BOOL CLdbgApp::OnIdle(LONG lCount) 
{
	return CWinApp::OnIdle(lCount);
}


int CLdbgApp::ExitInstance() 
{
		UCHAR buf[5];
	temp_ex=1;
		buf[0]=0;
		buf[1]=0;
		buf[2]=0x70;
		buf[3]=0x02;
	InIni();
	if (VisaWrapper::Instance().GetPko())
		VisaWrapper::Instance().GetPko()->PkoWr(RRate,4,&buf[0]);
	Sleep(9);

	 if (IsLocked())
		 LockDeinit();

		//baut=9600; OnNastr();
		//////////////////////
		putenv("SubMicStartCom=");
		Exit_All();
		//////////////////////
		return CWinApp::ExitInstance();
}
////////////////////////////////////////////////////////
int InitCom()
{
//	int i,j;
	CString hh;
	const char* lpm;
	LPVOID lp;

	if(hCom2==NULL)
	{
		hCom2=CreateFile(a, GENERIC_READ|GENERIC_WRITE, 0,
			NULL, OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL , NULL);

		if (hCom2==INVALID_HANDLE_VALUE)
		{
			FormatMessage(
			FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
			NULL,
			GetLastError(),
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
			(LPTSTR)&lp, 0, NULL);
			lpm=(const char*)lp;
			::MessageBox(NULL, lpm,NULL , 
				MB_OK|MB_ICONINFORMATION);
			LocalFree(lp);
			hCom2=NULL;
			return(1);
		}

		OnNastr(); OnTa();
	}
//		UCHAR bufper[10],bufpr[10];
//	int rez;
//	CString otl;
//	bufper[0]=(UCHAR)(((UINT)0xA0));
//	rez=WriteCom(1,&bufper[0]);
//	if(rez!=1)
//	{
//		prmdier("#Команда КПc");
//	otl.Format("#Ошибка при передаче одного байта, передано %d байт",rez);
//	prmdier(otl); 
//	}
//	rez=ReadCom(1,&bufpr[0]);	//read OS
//	if(rez==0)
//	{
//		prmdier("#Команда КПc, нет ОС");
//	return(1);
//	}
//	if(bufpr[0]&0xf)
//	{
//		otl.Format("# Команда КПc=%02X",bufper[0]);
//	prmdier(otl);
//	otl.Format("#Ошибка, OC= %02X ",bufpr[0]);
//	prmdier(otl);return(2);
//	}
	//read bufer
	
//	for(i=0;i<1000;i++)
//	{
//		j=ReadCom(200,&bufper[0]); if(j==0) break;
//	}
	return(0);
}
////////////////////////////////////////////////////////////////////////
void OnNastr(void) 
{

	CString a;
	const char* lpm;
	LPVOID lp;
	fSuccess=GetCommState(hCom2,&dcb);
	if(!fSuccess)
	{
			FormatMessage(
			FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
			NULL,
			GetLastError(),
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
			(LPTSTR)&lp, 0, NULL);
			lpm=(const char*)lp;
			::MessageBox(NULL, lpm,"Настройка RS(Get...)" , 
				MB_OK|MB_ICONINFORMATION);
			LocalFree(lp);
	}
	dcb.BaudRate=baut;
 
	dcb.ByteSize=8;

	dcb.Parity=ODDPARITY;	//ODDPARITY
	dcb.StopBits=2;
	dcb.fBinary=1;
	dcb.fDtrControl=DTR_CONTROL_DISABLE;
	dcb.fRtsControl=RTS_CONTROL_DISABLE;

	fSuccess=SetCommState(hCom2,&dcb);
	if(!fSuccess)
	{
			FormatMessage(
			FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
			NULL,
			GetLastError(),
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
			(LPTSTR)&lp, 0, NULL);
			lpm=(const char*)lp;
			::MessageBox(NULL, lpm,"Настройка RS(Set...)" , 
				MB_OK|MB_ICONINFORMATION);
			LocalFree(lp);
	}

}

///////////////////////////////////////////
void OnTa(void) 
{
	const char* lpm;
	LPVOID lp;
	int i,j;

	fSuccess=GetCommTimeouts(hCom2,&tout);
	if(!fSuccess)
	{
			FormatMessage(
			FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
			NULL,
			GetLastError(),
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
			(LPTSTR)&lp, 0, NULL);
			lpm=(const char*)lp;
			::MessageBox(NULL, lpm,"Настройка (Get...)" , 
				MB_OK|MB_ICONINFORMATION);
			LocalFree(lp); return;
	}
	
	
	tout.ReadIntervalTimeout=10;
	tout.ReadTotalTimeoutMultiplier=10;
	tout.ReadTotalTimeoutConstant=50;
	tout.WriteTotalTimeoutMultiplier=0;
	tout.WriteTotalTimeoutConstant=0;
	fSuccess=SetCommTimeouts(hCom2,&tout);
	if(!fSuccess)
	{
			FormatMessage(
			FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
			NULL,
			GetLastError(),
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
			(LPTSTR)&lp, 0, NULL);
			lpm=(const char*)lp;
			::MessageBox(NULL, lpm,"Настройка (Set...)" , 
				MB_OK|MB_ICONINFORMATION);
			LocalFree(lp); return;
	}
//	for(i=0;i<1000;i++)
//	{
//		j=ReadCom(200,&bufper[0]); if(j==0) break;
//	}

	// здесь сделать увеличение скорости обмена
	//REset PKO
/*	UCHAR buf[5];
	//изменение скорости
		buf[0]=0;	//	для ЦВМ101	
		buf[1]=0;	//	для ЦВМ101	
		buf[2]=0x33;	//	для ЦВМ101	
		buf[3]=0;	//	для ЦВМ101	

	 Pko(WREG,
		OU,
		RRate,
		4,	
		&buf[0]	
		);
*/	Sleep(29);


//	baut=9600;	//	для ЦВМ101	
//	baut=115200;	//	для ЦВМ101	
//	OnNastr();


}
///////////////////////////////////////////////

void CLdbgApp::OnUpdateInter(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_ActivINTER);
	
}
////////////////////////////////////////////////////////////////////////
//Загрузка ПЗУ
///////////
int OnLoadRom1(CString fName)
{
	int pr,prf,otv;
	CString otl,name,out,nOsTpo,sitstr;
	/////////
	/*if(fName.IsEmpty())
	{
		CFileDialog dlg(TRUE,"txt",fName, OFN_OVERWRITEPROMPT,
		"Text Files(*.txt)|*.txt|All Files (*.*)|*.*||");
		if(dlg.DoModal()==IDOK)	fName=dlg.GetPathName();
		
	}
*/
//	nOsTpo=fName;  //А это путь с именем файла.
	
	/////////
	UCHAR buf[4];
	CStdioFile myf;
		union {
			UINT w;
		UCHAR ch[4];
		}bufu;

//	pr=0;prf=0;
//			bufu.w=0x800044;
//	otv=Pko(WREG,
//		OU,
//		RAcCh,
//		3,	
//		&bufu.ch[0]
//		);
//	if(otv)
//	{
//		prmdier("# Ошибки обмена по ПКО при записи на RAcCh");
//		return(1);
//	}
//	//=======================================
//	//RESET----------------------------------
//	bufu.w=0x025;
//	otv=Pko(WREG,
//		OU,	
//		RReset,
//		1,	
//		&bufu.ch[0]
//		);
//	if(otv)
//	{
//		prmdier("# Ошибки обмена по ПКО при записи на RReset");
//		return(1);
//	}
//Sleep(2);	//===============================================
//	bufu.w=0x020;
//	otv=Pko(WREG,
//		OU,	
//		RReset,
//		1,	
//		&bufu.ch[0]	
//		);
//	if(otv)
//	{
//		prmdier("# Ошибки обмена по ПКО при записи на RReset");
//		return(1);
//	}
	//===============================================
	  //---------------------------------------
	  //nOsTpo=DefaultDir+"/LoadRom.ini";  //А это путь с именем файла.                
	buf[0]=0;buf[1]=0;buf[2]=0;buf[3]=0;
//		 if(!myf.Open(nOsTpo,CFile::modeRead,NULL))	//файла нет
//		 {//1
	 //nOsTpo=SystemDir+"LoadRom.ini";         //А это путь с именем файла.                
//	if(!myf.Open(nOsTpo,CFile::modeRead,NULL))	//файла нет
		 
//			 return(1);
//		 }
//	int pralfa=0;
		 // Чтение файла
//		 for(;;)
//		 {
//		 	   if((pralfa)||(myf.ReadString(sitstr)==FALSE)) //Не конец ли файла ?
//				{
//				   myf.Close( );        //Закрываем  файл.
//			   if(prf==0)	return(1);
			   // строк не было
//	 ReadCom(1000,bufpr);
///////////////////////////////////////////////+++++++++++++++++++++++
//
//	bufu.w=0;
//	bufu.w=0x80;	//go time
//	otv=Pko(WREG,
//		OU,
//		RAcR,
//		1,
//		&bufu.ch[0]
//		);
//	if(otv)
//	{
//		prmdier("# Ошибки обмена по ПКО при записи на RAcR");
//		return(1);
//	}
//
//
//			bufu.w=0x84;	// stop tyme
//	otv=Pko(WREG,
//		OU,	
//		RAcW,
//		1,	
//		&bufu.ch[0]	
//		);
//	if(otv)
//	{
//		prmdier("# Ошибки обмена по ПКО при записи на RAcW");
//		return(1);
//	}
//
//
//			bufu.w=(AdrForLov|3);	// включение ловушки
//	otv=Pko(WREG,
//		OU,	
//		RRec,
//		4,	
//		&bufu.ch[0]
//		);
//	if(otv)
//	{
//		prmdier("# Ошибки обмена по ПКО при записи на RRec");
//		return(1);
//	}
//
//		NewRegs();	// начальная установка новых регистров
//
//	bufu.w=0x800000;
//	 otv=Pko(WREG,
//		OU,
//		RAcCh,
//		4,	
//		&bufu.ch[0]	
//		);
//	if(otv)
//	{
//		prmdier("# Ошибки обмена по ПКО при записи на RAcCh");
//		return(1);
//	}
///////////////////////////////////////////////////////++++++++++++++++++++++++++++++
//			   return(0);
//			   }
	fName.TrimLeft();
	fName.TrimRight();
//	if(fName=="") continue;
//	if(sitstr.GetAt(0)=='#') continue;
//	if(sitstr.GetAt(0)=='@')
//	{
//		sitstr.SetAt(0,' ');
//
//		sitstr.TrimLeft();
//	StartBin=sitstr;
//		StartBin=OnGlob(StartBin);
//	prf=0;pralfa=1;
//	continue;
//	}

	if(!OnLoadMro(fName)) {prf=1; return 0;}
	else return 1;

//	 }
 		 return(0);
}  
//////////////////////////////////////////
///////////
int OnLoadRom(void)
{
	int pr,prf,otv;
	CString otl,name,out,nOsTpo,sitstr;
	UCHAR buf[4];
	CStdioFile myf;
		union {
			UINT w;
		UCHAR ch[4];
		}bufu;

	pr=0;prf=0;
			bufu.w=0x800044;
	otv=Pko(WREG,
		OU,
		RAcCh,
		3,	
		&bufu.ch[0]
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcCh");
		return(1);
	}
	//=======================================
	//RESET----------------------------------
	bufu.w=0x025;
	otv=Pko(WREG,
		OU,	
		RReset,
		1,	
		&bufu.ch[0]
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RReset");
		return(1);
	}
	Sleep(2);	//===============================================
	bufu.w=0x020;
	otv=Pko(WREG,
		OU,	
		RReset,
		1,	
		&bufu.ch[0]	
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RReset");
		return(1);
	}
	//===============================================
	  //---------------------------------------
	  nOsTpo=DefaultDir+"/LoadRom.ini";  //А это путь с именем файла.                
	buf[0]=0;buf[1]=0;buf[2]=0;buf[3]=0;
		 if(!myf.Open(nOsTpo,CFile::modeRead,NULL))	//файла нет
		 {//1
	 nOsTpo=SystemDir+"LoadRom.ini";         //А это путь с именем файла.                
	if(!myf.Open(nOsTpo,CFile::modeRead,NULL))	//файла нет
		 
			 return(1);
		 }
	int pralfa=0;
		 // Чтение файла
		 for(;;)
		 {
		 	   if((pralfa)||(myf.ReadString(sitstr)==FALSE)) //Не конец ли файла ?
				{
				   myf.Close( );        //Закрываем  файл.
			   if(prf==0)	return(1);
			   // строк не было
			 ReadCom(1000,bufpr);
///////////////////////////////////////////////+++++++++++++++++++++++
			bufu.w=0;
			bufu.w=0x80;	//go time
	otv=Pko(WREG,
		OU,
		RAcR,
		1,
		&bufu.ch[0]
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcR");
		return(1);
	}


			bufu.w=0x84;	// stop tyme
	otv=Pko(WREG,
		OU,	
		RAcW,
		1,	
		&bufu.ch[0]	
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcW");
		return(1);
	}


			bufu.w=(AdrForLov|3);	// включение ловушки
	otv=Pko(WREG,
		OU,	
		RRec,
		4,	
		&bufu.ch[0]
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RRec");
		return(1);
	}

		NewRegs();	// начальная установка новых регистров

	bufu.w=0x800000;
	int otv=Pko(WREG,
		OU,
		RAcCh,
		4,	
		&bufu.ch[0]	
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcCh");
		return(1);
	}
///////////////////////////////////////////////////////++++++++++++++++++++++++++++++
			   return(0);
			   }
	sitstr.TrimLeft();sitstr.TrimRight();
	if(sitstr=="") continue;
	if(sitstr.GetAt(0)=='#') continue;
	if(sitstr.GetAt(0)=='@')
	{
		sitstr.SetAt(0,' ');
	
		sitstr.TrimLeft();
	StartBin=sitstr;
		StartBin=OnGlob(StartBin);
	prf=0;pralfa=1;
	continue;
	}
	if(!OnLoadMro(sitstr)) prf=1; continue;
		 }
		 return(0);
		 }
//////////////////////////////////////////
int PreLoad()
{
		union 
		{
		UINT w;
		UCHAR ch[4];
		}bufu;
		int otv = 0;
///////////////////////////////////////////////+++++++++++++++++++++++
			bufu.w=0;
			bufu.w=0x80;	//go time
	otv=Pko(WREG,
		OU,
		RAcR,
		1,
		&bufu.ch[0]
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcR");
		return(1);
	}


			bufu.w=0x84;	// stop tyme
	otv=Pko(WREG,
		OU,	
		RAcW,
		1,	
		&bufu.ch[0]	
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcW");
		return(1);
	}


			bufu.w=(AdrForLov|3);	// включение ловушки
	otv=Pko(WREG,
		OU,	
		RRec,
		4,	
		&bufu.ch[0]
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RRec");
		return(1);
	}

		NewRegs();	// начальная установка новых регистров

	bufu.w=0x800000;
	 otv=Pko(WREG,
		OU,
		RAcCh,
		4,	
		&bufu.ch[0]	
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcCh");
		return(1);
	}
///////////////////////////////////////////////////////++++++++++++++++++++++++++++++
	return(0);

}
//////////////////////////////////////////
int OnLoadMro(CString name)
{
	CString name1,name2;
	int i;
	static UCHAR buf_pere[40];
	CFile file;
			CString out1,otl;
			UINT adr_top,*top,adrd,adrde,adrt,adrte,adrtes,adrt_f;
			int a,b,top_len,top_lent,const_seek=0x31210;
			int progr_seek,progr_len,top_seek;
	union 
	{
			UCHAR c[20];
			UINT w[5];
	}buf;


		CWaitCursor tt;
	int pr=0;
	name2=name;
	name2=OnGlob(name);
				if(name2.Find(":")!=(-1))
				{

		if(file.Open(name2,
		CFile::modeRead|CFile::typeBinary, NULL))
		pr=1;

				}

				if((name2.Find(":")==(-1))&&(pr==0))
				{
						name1=DefaultDir+name2;
		if(file.Open(name1,
			CFile::modeRead|CFile::typeBinary, NULL))
		pr=1;
				}
				if((name2.Find(":")==(-1))&&(pr==0))
				{
						name1=SystemDir+name2;
		if(file.Open(name1,
			CFile::modeRead|CFile::typeBinary, NULL))
		pr=1;
				}

				if(pr==0)
				{
		out1.Format("# Ошибка открытия файла %s",name2);
		prmdier(out1);
		  return(1);
		}


  
	file.Read(&buf.c[0],16);
				adr_top=buf.w[1];a=buf.w[2];b=buf.w[3]; 
	UINT adr_top_f=PtoF(adr_top);
				top_len=64*(b+1);	// размер ТОПСЕГ

	if(Stend_Type==NK1BCVMC) top_seek=const_seek+(PtoF(adr_top)-0x1F000000);
		else				 top_seek=const_seek+((PtoF(adr_top)&0x3FFFFFFF)-0x1FC00000);

//	top_seek=const_seek+((PtoF(adr_top)&0x3FFFFFFF)-0x1FC00000);	// смещение ТОПСЕГ в .mro

	file.Seek(top_seek, CFile::begin);
			file.Read(&buf_Top.c[0],top_len);

	top_lent=top_len;
	for(i=0;top_lent!=0;i+=32)
	{
		if(top_lent>32)
		{
		WBufComFa26(adr_top_f+i,32,&buf_Top.c[i]);
		top_lent-=32;continue;
		}
	WBufComFa26(adr_top_f+i,top_lent,&buf_Top.c[i]);
		top_lent=0;
	}
		
	/////////////
	//CString out_st;
	//////////////
	
	top=(UINT*)&buf_Top.w[0];
	for(;;)
	{
		if(*(top+1)==(0)) break;
		if(*(top+1)==0xFFFFFFFF){top+=16; continue;}
		adrt=*(top+1);
	 adrt_f=PtoF(adrt);

		if(Stend_Type==NK1BCVMC) progr_seek=const_seek+(PtoF(adrt)-0x1F000000);
			else				 progr_seek=const_seek+((PtoF(adrt)&0x3FFFFFFF)-0x1FC00000);

//		progr_seek=const_seek+((PtoF(adrt)&0x3FFFFFFF)-0x1FC00000);

		adrt=*(top+1);adrte=*(top+3);adrtes=*(top+2);
		adrd=*(top+4);adrde=*(top+5);
		progr_len=(PtoF(adrte)-PtoF(adrtes))+(PtoF(adrde)-PtoF(adrd));
		file.Seek(progr_seek, CFile::begin);
	for(i=0;progr_len!=0;i+=32)
	{
		if(progr_len>32)
		{
			file.Read(&buf_pere[0],32);
			//out_st.Format("0x%X, progr_len = %d", adrt_f+(UINT)i, progr_len);
			//prmdier(out_st);
	WBufComFa26(adrt_f+(UINT)i,32,&buf_pere[0]);
		progr_len-=32;continue;
		}
			file.Read(&buf_pere[0],progr_len);
	WBufComFa26(adrt_f+(UINT)i,progr_len,&buf_pere[0]);
		progr_len=0;
	}
		
	top=top+16;
	}
	file.Close();return(0);
}
///////////////////////////////////////////////
int WBufComFa26(UINT adr, int len, UCHAR *buf)
{

	int i;
	CWaitCursor a;
	CString otl;
	i= Pko(WMEMF26,
		OU,	
		 adr,
		len,
		&buf[0]
		);
	if(i)
	{
		prmdier("# Команда не выполнена 23"); return(1);
	}


	Sleep(11);return(0);
	}
///////////////////////////////////////////////////////////
/////////////
void OnStartCom1(CString St_F_Name)
{
	int i,pr,prf;
	CString otl,name,out,nOsTpo,sitstr;
	CString env = "";
	CStdioFile myf;

	pr=0;prf=0;

/////
	nOsTpo = St_F_Name;
	if(nOsTpo.IsEmpty())
	{
		nOsTpo = getenv("SubMicStartCom");

		if(nOsTpo.IsEmpty())
		{
		/////////////
		//---------------------------------------
			  nOsTpo=DefaultDir+"/StartCom.txt";
		//--------------------------------------------------------------
				 if(!myf.Open(nOsTpo,CFile::modeRead,NULL))
				 {
						nOsTpo=SystemDir+"StartCom.txt";  
						if(!myf.Open(nOsTpo,CFile::modeRead,NULL))
						{	 //файла нет
						return;
						}
				 } 
				 myf.Close();
		//////////////
		}
	}
	
	
	
///////
	direct="Command "+ nOsTpo;//формирование директивы

	hTrModel=::CreateThread(NULL,
		0,(LPTHREAD_START_ROUTINE)ThreaDeb,&Globkolp,0,&Treadidp);

//---------------------------------------------------		
	CComandBar *p= new CComandBar();
			pCom=p;
	CMainFrame* pFrame = (CMainFrame*)theApp.GetMainWnd();
	p->Create(pFrame);
	p->OnInitBar();
	p->EnableDocking(CBRS_ALIGN_BOTTOM | CBRS_ALIGN_TOP);
	pFrame->DockControlBar(p);
//---------------------------------------------------		
	Sleep(1);
	CStdioFile myFile;
		myFile.Open(fName,CFile::modeCreate|CFile::modeWrite,NULL);
			
			myFile.WriteString("# Протокол отладки ");
			
		myFile.Close();
	CTime	 t=CTime::GetCurrentTime();
int	d=t.GetDay();
int	m=t.GetMonth();
int	y=t.GetYear();
int	h=t.GetHour();
int	min=t.GetMinute();
int	s=t.GetSecond();
	out.Format("  %02d.%02d.%4d    %02d:%02d:%02d   ",d,m,y,h,min,s);
	out="# Сеанс отладки  "+out;
	prmdi(out);

	//////////////////////////////////////////////////////////
	// обнуление массива точек останова
	for (int j=0; j<1000;j++) m_bp[j].pr=0;
//	WdatAdr(0xA8000040,0x00AA02AA);
//	WdatAdr(0xA8000048,0x0);

//!!!!!!!!!!!!!!!!!!!!!!//WdatAdr(0xA0000250,0x1234);
	for( i=0; i<10000; i++)
	{

	//	prmdi("# Cвязь с целевой машиной установлена !!");
		//Beep(3000,200); 
		//Sleep(10);Beep(2000,200);Sleep(18);Beep(3000,200);
	m_ActivAc=FALSE;
	
	dirVis = FALSE;
	lineVis = FALSE;
	stopVis = TRUE;
	SetEvent(eDirective);return;

		return;
	}
//		prmdier("# Не установлена связь с целевой машиной"); 
				
}

/////////////////////////////
void OnStartCom(void)
{
	int i,pr,prf;
	CString otl,name,out,nOsTpo,sitstr;
	CStdioFile myf;

	pr=0;prf=0;
	  //---------------------------------------
	  nOsTpo=DefaultDir+"/StartCom.txt";

//--------------------------------------------------------------
		 if(!myf.Open(nOsTpo,CFile::modeRead,NULL))
		 {
nOsTpo=SystemDir+"StartCom.txt";  
		if(!myf.Open(nOsTpo,CFile::modeRead,NULL))
		 {	 //файла нет
	return;
		}
		 }
		 myf.Close();
	direct="Command "+ nOsTpo;//формирование директивы

	hTrModel=::CreateThread(NULL,
		0,(LPTHREAD_START_ROUTINE)ThreaDeb,&Globkolp,0,&Treadidp);

//---------------------------------------------------		
	CComandBar *p= new CComandBar();
			pCom=p;
	CMainFrame* pFrame = (CMainFrame*)theApp.GetMainWnd();
	p->Create(pFrame);
	p->OnInitBar();
	p->EnableDocking(CBRS_ALIGN_BOTTOM | CBRS_ALIGN_TOP);
	pFrame->DockControlBar(p);
//---------------------------------------------------		
	Sleep(1);
	CStdioFile myFile;
		myFile.Open(fName,CFile::modeCreate|CFile::modeWrite,NULL);
			
			myFile.WriteString("# Протокол отладки ");
			
		myFile.Close();
	CTime	 t=CTime::GetCurrentTime();
	int	d=t.GetDay();
	int	m=t.GetMonth();
	int	y=t.GetYear();
	int	h=t.GetHour();
	int	min=t.GetMinute();
	int	s=t.GetSecond();
	out.Format("  %02d.%02d.%4d    %02d:%02d:%02d   ",d,m,y,h,min,s);
	out="# Сеанс отладки  "+out;
	prmdi(out);

	//////////////////////////////////////////////////////////
	// обнуление массива точек останова
	for (int j=0; j<1000;j++) m_bp[j].pr=0;
//	WdatAdr(0xA8000040,0x00AA02AA);
//	WdatAdr(0xA8000048,0x0);

//!!!!!!!!!!!!!!!!!!!!!!//WdatAdr(0xA0000250,0x1234);
	for( i=0; i<10000; i++)
	{

	//	prmdi("# Cвязь с целевой машиной установлена !!");
		//Beep(3000,200); 
		//Sleep(10);Beep(2000,200);Sleep(18);Beep(3000,200);
	m_ActivAc=FALSE;
	
	dirVis = FALSE;
	lineVis = FALSE;
	stopVis = TRUE;
	SetEvent(eDirective);return;

		return;
	}
//		prmdier("# Не установлена связь с целевой машиной"); 
				
}

/////////////////////////////
int WBufComFa(UINT adr, int len, UCHAR *buf)
{

	int i;
	CWaitCursor a;

	i= Pko(WMEMF,
		OU,
		 adr,	
		len,	
		&buf[0]	
		);
	if(i)
	{
		prmdier("# Команда не выполнена 24"); return(1);
	}


	Sleep(11);return(0);
	}

///////////////////////////////////////////
//////////////////////////////////////////////////////
CString Probel(CString in)//Уничтожение пробелов в строке
{
	CString l,r;

	in.TrimLeft();
	in.TrimRight();
	
	int d=in.GetLength();

	for(int k=0;k<d;k++)
	{
		if((in[k]==' ')||(in[k]=='\t'))
		{
			l=in.Left(k);
			r=in.Right(d-k-1);
			d=d-1;
			in=l+r;
			k=-1;
		}

	}

return in;
}

//////////////////////////////

void CLdbgApp::OnFileOpen() 
{
	CWinApp::OnFileOpen ();
		SetCurrentDirectory( LPCTSTR (DefaultDir ));
	
}
///////////////////////////////////////////////////////
int NewRegs(void)
{
		union {
		UINT w;
		UCHAR c[4];
	}d;
		int i;

		d.w=0;
			i=Pko(WREG,
		OU,	
		REvnt,
		4,	
		&d.c[0]
		);
	if(i)
	{
		prmdier("# Ошибки обмена по ПКО при записи на REvnt");
		return(1);
	}
		d.w=0x88;
			i=Pko(WREG,
		OU,	
		RAcR2,
		4,	
		&d.c[0]	
		);
	if(i)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcR2");
		return(1);
	}
		d.w=0x88;
			i=Pko(WREG,
		OU,	
		RAcW2,
		4,	
		&d.c[0]
		);
	if(i)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcW2");
		return(1);
	}
		d.w=0;
			i=Pko(WREG,
		OU,
		RRec2,
		4,	
		&d.c[0]
		);
	if(i)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RRec2");
		return(1);
	}
////////////////////////////////

		d.w=0x88;
			i=Pko(WREG,
		OU,	
		RAcWD,	
		4,	
		&d.c[0]
		);
	if(i)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcWD");
		return(1);
	}
		d.w=0x88;
			i=Pko(WREG,
		OU,	
		RAcRD,
		4,	
		&d.c[0]	
		);
	if(i)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcRD");
		return(1);
	}
//////////////////////////
		d.w=0x88;
			i=Pko(WREG,
		OU,	
		RAcTD,
		4,	
		&d.c[0]	
		);
	if(i)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcTD");
		return(1);
	}
		d.w=0x0;
			i=Pko(WREG,
		OU,	
		RRecD,
		4,	
		&d.c[0]	
		);
	if(i)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RRecD");
		return(1);
	}

	return (0);
}
/////////////////////////////

void CLdbgApp::OnStop() 
{
	::CreateThread(NULL,
		0,(LPTHREAD_START_ROUTINE)ThreadStop,&Globkolp,0,&Treadidp);
	
}
void ThreadStop(void) 
{
				union {
			UINT w;
		UCHAR ch[4];
		}buf;

	buf.w=0x800044;
	int otv=Pko(WREG,
		OU,	
		RAcCh,
		4,	
		&buf.ch[0]	
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcCh");
		return;
	}
	prmdi("# Останов процессора и таймеров");
		ExitThread(TRUE);

}

void CLdbgApp::OnGo() 
{
	::CreateThread(NULL,
		0,(LPTHREAD_START_ROUTINE)ThreadGo,&Globkolp,0,&Treadidp);
	
}
///////////////////////////////////////////////////////////
void ThreadGo(void) 
{
				union {
			UINT w;
		UCHAR ch[4];
		}buf;

	buf.w=0x800000;
	int otv=Pko(WREG,
		OU,	
		RAcCh,
		4,	
		&buf.ch[0]
		);
	if(otv)
	{
		prmdier("# Ошибки обмена по ПКО при записи на RAcCh");
		return;
	}

	prmdi("# Пуск процессора и таймеров");
	ExitThread(TRUE);
	
}
///////////////////////////////////////////////////////////
///////////////////
void CLdbgApp::OnInter() 
{

	::CreateThread(NULL,
		0,(LPTHREAD_START_ROUTINE)ThreadInter,&Globkolp,0,&Treadidp);
	Sleep(6);
	prmdi("# Interrupt выполнен");
	return;

}
////////////////////////////////////////////
void ThreadInter(void)
{
			union {
			UINT w;
		UCHAR ch[4];
		}buf;
		CHECK_MEMOP(WdatAdr(0xA8000048,0x0));

			buf.w=0x400088;
			CHECK_PKO(Pko(INTER,
		OU,	
		RAcCh,
		4,	
		&buf.ch[0]	
		), 4);
	Sleep(10);
			buf.w=0x00088;
			 CHECK_PKO(Pko(INTER,
		OU,	
		RAcCh,
		4,	
		&buf.ch[0]
		), 4);

	ExitThread(TRUE);
}
/////////////////////////////////
void CLdbgApp::OnReset() 
{
	
	::CreateThread(NULL,
		0,(LPTHREAD_START_ROUTINE)ThreadReset,&Globkolp,0,&Treadidp);
	Sleep(8);
	prmdi("# Reset выполнен");

}
////////////////////////////////////////////
void ThreadReset(void)
{
	try
	{
		union {
			UINT w;
		UCHAR ch[4];
		}buf;


	buf.w=0x025;
	CHECK_PKO(Pko(RESET,
		OU,
		RReset,
		1,	
		&buf.ch[0]
		), 1);
	}
	catch(const SerialError& err)
	{
		prmdier("Ошибка сброса ЦБК");
	};
	ExitThread(TRUE);

}
////////////////////////////////
CString OnGlob(CString name)
{
	CString new_name,name1,right,left,glob;
	int r,l,len;
	char* b;
	l=name.Find("$");
	if(l==(-1)) return name;
	r=name.Find(")");
	if(r==(-1)) return(name);
	len=name.GetLength();
	name1=name;
	right=name1.Right(len-r-1);
	left=name1.Left(l);

	glob=name1.Mid(l,r-l+1);
	len=glob.GetLength();
	glob.SetAt(0,' ');
	glob.SetAt(1,' ');
	glob.SetAt(len-1,' ');
	glob.TrimRight();
	glob.TrimLeft();

	b=getenv(glob);
	if(b==NULL)
	{
		return(name);
	}
	glob=(char*)b;
	new_name=left+glob+right;
	return(new_name);
}
/////////////////////////////////
void CLdbgApp::OnContin() 
{
	direct="continue";
	::SendMessage(hCom,WM_MDI19,0,0);
	
}
////////////////////////////////////
void CLdbgApp::OnUpdateContin(CCmdUI* pCmdUI) 
{
		pCmdUI->Enable(m_ActivAc);
	
}
////////////////////////////////////////////////
void CLdbgApp::OnMem() 
{
		if(pMem==NULL)
	{
			CNewmem *p= new CNewmem();
			pMem=p;
	p->Create(IDD_DIAMEM,NULL);

	}

	else
	{
			wn.MessageBox("Закройте существующее окно \"Display memory\" ",
				"",MB_OK|MB_ICONQUESTION);
	}
	
}

void CLdbgApp::OnUpdateMem(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_Activmem);
	
}
/////////////////////////////////////////////
void InIni(void)
{
	CStdioFile myf;
		 if(!myf.Open("dbg101.ini",CFile::modeCreate|CFile::modeWrite,NULL))	//файла нет
		 {
//	 nOsTpo=SystemDir+"LoadRom.ini";         //А это путь с именем файла.                
//	if(!myf.Open(nOsTpo,CFile::modeRead,NULL))	//файла нет
//		 prRom=1;
			 return;
		 }
			myf.WriteString(str_mem+"\r\n");
			myf.WriteString(str_regs+"\r\n");
			myf.WriteString(str_new_mem+"\r\n");
			
		myf.Close();


}
/////////////////////////////
void FromIni(void)
{
	CStdioFile myf;
		 if(!myf.Open("dbg101.ini",CFile::modeRead,NULL))	//файла нет
		 {
//	 nOsTpo=SystemDir+"LoadRom.ini";         //А это путь с именем файла.                
//	if(!myf.Open(nOsTpo,CFile::modeRead,NULL))	//файла нет
//		 prRom=1;
			 return;
		 }
	   if(myf.ReadString(str_mem)==FALSE)   return;//Не конец ли файла ?
	   str_mem.Replace("\r","");str_mem.Replace("\n","");
	   if(myf.ReadString(str_regs)==FALSE)   return;
	   str_regs.Replace("\r","");str_regs.Replace("\n","");
	   	   if(myf.ReadString(str_new_mem)==FALSE)   return;
	   str_new_mem.Replace("\r","");str_new_mem.Replace("\n","");
}
///////////////////////////

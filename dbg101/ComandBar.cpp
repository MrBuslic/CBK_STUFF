// ComandBar.cpp : implementation file
//

#include "stdafx.h"
#include "shlobj.h "

#include "Ldbg.h"
#include "ComandBar.h"
#include "Bp.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

BOOL dirVis;
BOOL lineVis;
BOOL stopVis;
BOOL taVis;

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
#define WM_MDI19                     WM_APP+19
#define WM_MDI191                     WM_APP+191
extern BOOL m_ActivAc;
extern CString fName;
extern int NomToAdr( CString str, UINT& adr);
extern CString last_file, last_select;
extern int last_nom;
extern HWND hBp;
extern CString out, out1;
extern int NoWait;
extern UCHAR bufpr[], bufper[];
extern int ReadCom(int col,UCHAR* buf);
extern CComandBar *pCom;
extern UINT    prkom;
extern     UINT      snat;
extern void prmdi(CString str);
extern HANDLE hTrModel;
extern HANDLE eDirective ;
HWND hCom;
CBp *pBp=0;
CString command[]={
	"attach",
	"Load",
	"Kill",
	"Kill all",
		"set *",
		"shell",
		"x /",
		"write /",
		"break *",
		"break ",
		"tbreak *",
		"tbreak ",
		"set $",
		"continue",
		"jump *",
		"jump ",
		"delete ",
		"stepi",
		"nexti",
		"step",
		"next",
		"info registers",
		"info all registers",
		"info registers $",
		"command",
		"Dump /",
		"print ",
		"PCD",
		"GetAdr ",
		"Pause",
///////////////////////////////////////
/// Добавление комманд для КИА ЦВМ101
///////////////////////////////////////
		"pwU ",
		"pwPut_27",
		"pwPut_27_0",
		"pwPut_27_1",
		"pwPut_27_2",
		"scReset",
		"pwPut_Ctr ",
		"ptPut_U ",
		"ptPut_on ",
		"ptPut_off",
		"ptGet_i0 ",
		"ptGet_u1 ",
		"ptGet_flg",
		"imPut_on ",
		"imPut_off",
		"imGet_on ",
		"imGet_off",
		"pko ",
		"pkoGet ",
		"pkoPut ",
		"mkslinInit ",
		"LoadRom",
		"pwGet_U",
		"pwGet_I",
		"pwGet_P",
		"hold",
		"Mjr_ON",
		"Mjr_OFF",
		"StartRom",
		"StartRam",
		"Catch ",
		"PCT  dd.mm.yyyy    hh:mn:ss",
		"Beep ",
		"pkoSwitch ",
		"CSum ",
		"Type ",
		"mcSwitch ",
		"mcbcSend ",
		"mcrtPut ",
		"mcrtGet ",
		"pwPut_Ctr0 ",
		"pwPut_Ctr1 ",
		"pwPut_Ctr2 ",
		"MV_Enable",
		///////////////////////////////////KIAV4U
		"tmGet_HW ",
		"spko ",
		"spkoPut ",
		"spkoGet ",

		"sken0Put ",
		"sken0Clk ",
		"sken0Get ",
		"sken1Put ",
		"sken1Clk ",
		"sken1Get ",

		///////////////////////////////////////
		""};
	int maxcom=83;
extern	CString direct;


/////////////////////////////////////////////////////////////////////////////
// CComandBar

CComandBar::CComandBar()
	: CMRCSizeDialogBar(/*SZBARF_STDMOUSECLICKS | */SZBARF_DLGAUTOSIZE | SZBARF_DESTROY_ON_CLOSE)
{
}

CComandBar::~CComandBar()
{
}


BEGIN_MESSAGE_MAP(CComandBar, CMRCSizeDialogBar)
	//{{AFX_MSG_MAP(CComandBar)
	ON_WM_DESTROY()
	ON_MESSAGE(WM_MDI19, OnAccMen)
	ON_MESSAGE(WM_MDI191, OnAccMenInt)

	ON_COMMAND(IDC_DIR,OnDir)
	ON_COMMAND(IDC_LINE,OnLine)
	ON_COMMAND(IDC_STOP,OnStop)
	ON_COMMAND(IDC_TA,OnTa)
	ON_COMMAND(IDCANCEL,OnCancel)

	ON_UPDATE_COMMAND_UI(IDC_DIR, OnUpdateDir)
	ON_UPDATE_COMMAND_UI(IDC_LINE, OnUpdateLine)
	ON_UPDATE_COMMAND_UI(IDC_STOP, OnUpdateStop)
	ON_UPDATE_COMMAND_UI(IDC_TA, OnUpdateTa)
	ON_COMMAND(ID_D_COPY, OnEditCopy)
	ON_COMMAND(ID_D_CUT, OnEditCut)
	ON_COMMAND(ID_D_PASTE, OnEditPaste)


	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CComandBar message handlers

BOOL CComandBar::Create(CWnd * pParentWnd)
{
	if(!CMRCSizeDialogBar::Create(pParentWnd,IDD_COMMAND,CBRS_BOTTOM,IDD_COMMAND))	
		return FALSE;
	
//HOTKEY
	m_hAccel = ::LoadAccelerators(AfxGetResourceHandle(), MAKEINTRESOURCE(IDR_DIALOG_ACCEL));
	m_hGlobalAccel = ::LoadAccelerators(AfxGetResourceHandle(), MAKEINTRESOURCE(IDR_MAINFRAME));
//HOTKEY

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
BOOL CComandBar::OnInitBar()
{
	dirVis = TRUE;
	lineVis = TRUE;
	stopVis = FALSE;
	taVis = TRUE;

	m_combo = (CComboBox*)GetDlgItem(IDC_COMBO);
	
	hCom=m_hWnd;
	m_combo->ResetContent();
	for(int i=0; i<=maxcom;i++)	m_combo->AddString(command[i]);
	
	return TRUE;
}


////////////////////////////////////////////////////////////////////
void CComandBar::OnSizedOrDocked(int cx, int cy, BOOL , int )
{
	CRect rect(0,0,cx,cy+200);		// rectangle for client area
		
	if (IsProbablyFloating())
		rect.InflateRect(-8,-10);		// shrink for border when floating
	else
		rect.InflateRect(-10,-10);
	
	m_combo = (CComboBox*)GetDlgItem(IDC_COMBO);
	if(m_combo)	m_combo->MoveWindow(&rect);
}


////////////////////////////////////////////////////////////////////
	BROWSEINFO binfo;
////////////////////////////////////////////////////
void CComandBar::OnDir() 
{	
	
	UINT adr,kol;
	int in,ini;
	CString s,st,st1,sym, kolt;
	char p[500];
	CString Path;
	
	m_combo = (CComboBox*)GetDlgItem(IDC_COMBO);
	m_dir = (CButton*)GetDlgItem(IDC_DIR);
	m_line = (CButton*)GetDlgItem(IDC_LINE);
	m_stop = (CButton*)GetDlgItem(IDC_STOP);
	
	m_combo->GetWindowText(s);
	
	
	if(s.IsEmpty()) return;
	if(m_combo->FindStringExact(-1,s)==CB_ERR)
	m_combo->AddString(s);
	direct=s;
	s.TrimLeft(); s.TrimRight(); s.MakeUpper(); 
	int len=s.GetLength();
	kolt=s;kol=1;
	for(;;)
	{
		in=kolt.FindOneOf(" \t");
		if(in==(-1)) break;
		kol++;
		for(ini=0;ini<=in;ini++)
		{
			kolt.SetAt(ini,' ');
		}
		kolt.TrimLeft();
	}
	if(s=="SSD")
	{
	out="SSD"; 
	m_combo->SetWindowText(out);Sleep(4);
	m_ActivAc=FALSE;
	
	dirVis = FALSE;
	lineVis = FALSE;
	stopVis = TRUE;
	SetEvent(eDirective);//PulseEvent(eDirective);
	return;
}	


	if(s=="SCD")
{
	LPITEMIDLIST item = SHBrowseForFolder(&binfo);
	SHGetPathFromIDList(item,p); Path = p;
	if(Path=="") return;
	out="SCD  "+Path; 
	m_combo->SetWindowText(out);Sleep(4);
	OnDir();
	return;
}	
	if(s=="ATTACH")
	{
		CString fNameat="";
	CString fstrokat;
	CFileDialog filrezat(TRUE);
	TCHAR titleat[]="     Выбор  файла ";
	filrezat.m_ofn.lpstrTitle=titleat;
	fstrokat="Все файлы (*.*)";
	fstrokat+=(TCHAR)NULL;fstrokat+=(TCHAR)NULL;
	filrezat.m_ofn.lpstrFilter=fstrokat;
	filrezat.m_ofn.Flags|=OFN_NOCHANGEDIR;

	if(filrezat.DoModal()!=IDOK) return;
	else
	{
		fNameat=filrezat.m_ofn.lpstrFile;
	out="Attach  "+fNameat; 
	m_combo->SetWindowText(out);Sleep(4);
	OnDir();
	return;
	}
	}
/////////////////////////////
    if(s=="LOADROM")
	{
		CString fName="";
	CString fstrok;
	CFileDialog filrez(TRUE);
	TCHAR title[]="     Выбор  файла ";
	filrez.m_ofn.lpstrTitle=title;
	fstrok="Все файлы (*.*)";
	fstrok+=(TCHAR)NULL;fstrok+=(TCHAR)NULL;
	filrez.m_ofn.lpstrFilter=fstrok;
	filrez.m_ofn.Flags|=OFN_NOCHANGEDIR;

	if(filrez.DoModal()!=IDOK) return;
	else
	{
		fName=filrez.m_ofn.lpstrFile;
	out="LoadRom  "+fName; 
	m_combo->SetWindowText(out);Sleep(4);
	OnDir();
	return;
	}
	}

////////////////////////////
	if(s=="LOAD")
	{
		CString fName="";
	CString fstrok;
	CFileDialog filrez(TRUE);
	TCHAR title[]="     Выбор  файла ";
	filrez.m_ofn.lpstrTitle=title;
	fstrok="Все файлы (*.*)";
	fstrok+=(TCHAR)NULL;fstrok+=(TCHAR)NULL;
	filrez.m_ofn.lpstrFilter=fstrok;
	filrez.m_ofn.Flags|=OFN_NOCHANGEDIR;

	if(filrez.DoModal()!=IDOK) return;
	else
	{
		fName=filrez.m_ofn.lpstrFile;
	out="Load  "+fName; 
	m_combo->SetWindowText(out);Sleep(4);
	OnDir();
	return;
	}
	}

	if(s=="KILL")
	{
		CString fNameKill="";
	CString fstrok_Kill;
	CFileDialog filrezKill(TRUE);
	TCHAR titleKill[]="     Выбор  файла ";
	filrezKill.m_ofn.lpstrTitle=titleKill;
	fstrok_Kill="Все файлы (*.*)";
	fstrok_Kill+=(TCHAR)NULL;fstrok_Kill+=(TCHAR)NULL;
	filrezKill.m_ofn.lpstrFilter=fstrok_Kill;
	filrezKill.m_ofn.Flags|=OFN_NOCHANGEDIR;

	if(filrezKill.DoModal()!=IDOK) return;
	else
	{
		fNameKill=filrezKill.m_ofn.lpstrFile;
	out="Kill  "+fNameKill; 
	m_combo->SetWindowText(out);Sleep(4);
	OnDir();
	return;
	}
	}

	if(len>=3)
	{
	if(( ((s.GetAt(0)=='C')&&(s.GetAt(1)=='O')&&(s.GetAt(2)=='M')
		&&((s.Find(':')==(-1))))))
	{
		CString fNamek="";
	CString fstrokk;
	CFileDialog filrezk(TRUE);
	TCHAR titlek[]="     Выбор  файла ";
	filrezk.m_ofn.lpstrTitle=titlek;
	fstrokk="Все файлы (*.*)";
	fstrokk+=(TCHAR)NULL;fstrokk+=(TCHAR)NULL;
	filrezk.m_ofn.lpstrFilter=fstrokk;
	filrezk.m_ofn.Flags|=OFN_NOCHANGEDIR;
		if(filrezk.DoModal()!=IDOK) return;
	else
	{
		fNamek=filrezk.m_ofn.lpstrFile;
	out="Command  "+fNamek; 
	m_combo->SetWindowText(out);Sleep(4);
	OnDir();
	return;
	}
	}
	}

	if(len>=3)
	{
	if(( ((s.GetAt(0)=='D')&&(s.GetAt(1)=='U')&&(s.GetAt(2)=='M')
		&&((s.Find(':')==(-1))))))
	{
		CString fNamek="";
	CString fstrokk;
	CFileDialog filrezk(FALSE);
	TCHAR titlek[]="     Выбор  файла для сохранения ";
	filrezk.m_ofn.lpstrTitle=titlek;
	fstrokk="Все файлы (*.*)";
	fstrokk+=(TCHAR)NULL;fstrokk+=(TCHAR)NULL;
	filrezk.m_ofn.lpstrFilter=fstrokk;
	filrezk.m_ofn.Flags|=OFN_NOCHANGEDIR;
		if(filrezk.DoModal()!=IDOK) return;
	else
	{
		fNamek=filrezk.m_ofn.lpstrFile;
	out=s+" "+fNamek; 
	m_combo->SetWindowText(out);Sleep(4);
	OnDir();
	return;
	}
	}
	}

	if(len>=3)
	{
	if(( ((s.GetAt(0)=='W')&&(s.GetAt(1)=='R')&&(s.GetAt(2)=='I')
		&&((s.Find(':')==(-1))))))
	{
		CString fNamew="";
	CString fstrokw;
	CFileDialog filrezw(TRUE);
	TCHAR titlew[]="     Выбор  файла ";
	filrezw.m_ofn.lpstrTitle=titlew;
	fstrokw="Все файлы (*.*)";
	fstrokw+=(TCHAR)NULL;fstrokw+=(TCHAR)NULL;
	filrezw.m_ofn.lpstrFilter=fstrokw;
	filrezw.m_ofn.Flags|=OFN_NOCHANGEDIR;

		if(filrezw.DoModal()!=IDOK) return;
	else
	{
		fNamew=filrezw.m_ofn.lpstrFile;
	out=s+" "+fNamew; 
	m_combo->SetWindowText(out);Sleep(4);
	OnDir();
	return;
	}
	}
	}
	if(len>=3)
	{
	if(last_select=="")
	{
	if((s=="BREAK")||(s=="PRINT")||(s=="TBREAK") ||(s=="GETADR") || (s=="JUMP") || (s=="TYPE"))
	{
	if((last_select=="")&&(last_file==""))
		{
			//Beep(200,200); 
			return;
		}
		st1.Format("%d",last_nom+1); st=last_file+":"+st1;
		if (NomToAdr( st,  adr))
		{
			//Beep(200,200); 
			return;
		}
	out=s+ " " +st; 
	m_combo->SetWindowText(out);Sleep(4);
	OnDir();
	return;
	}
	}
	else	// on line

	{
		if((s=="BREAK")||(s=="PRINT")||(s=="TBREAK") ||(s=="GETADR") || (s=="JUMP") || (s=="TYPE")
	)
	{
	if((last_select=="")&&(last_file==""))
		{
			//Beep(200,200); 
			return;
		}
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
			||(isdigit(ch))|| (ch==' ')
			||(ch=='+') ||(ch=='|')||(ch=='\\') ||(ch=='[')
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
			||(ch=='(') ||(ch==')') ||(ch=='-') ||(ch=='=')
			||(ch=='+') ||(ch=='|')||(ch=='\\') ||(ch=='[')
			||(ch=='{')||(ch=='}') ||(ch==';')||(ch==' ')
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
	out=s+ " " +st; 
	m_combo->SetWindowText(out);Sleep(4);
	OnDir();
	return;
	}
	}
	}
	
	m_ActivAc=FALSE;
	
	dirVis = FALSE;
	lineVis = FALSE;
	stopVis = TRUE;
	SetEvent(eDirective);//PulseEvent(eDirective);
}
/////////////////////////////////////////////////////
void CComandBar::OnDestroy() 
{
	m_ActivAc=FALSE;

	::DestroyWindow(hBp); pBp=0;
			TerminateThread(hTrModel,0);
	pCom=0; 

	
	CMRCSizeDialogBar::OnDestroy();
}

//////////////////////////////////////
void CComandBar::OnStop() 
{
	if(prkom) snat=7;
}

////////////////////////////////////////////////////
void CComandBar::OnLine() 
{
	m_combo = (CComboBox*)GetDlgItem(IDC_COMBO);
	m_dir = (CButton*)GetDlgItem(IDC_DIR);
	m_line = (CButton*)GetDlgItem(IDC_LINE);
	m_stop = (CButton*)GetDlgItem(IDC_STOP);
	
	UINT adr;

	CString s,st,st1,ss,sym;

	m_combo->GetWindowText(s);
	
	

	s.TrimLeft(); s.TrimRight();ss=s; s.MakeUpper(); 
	if(s.IsEmpty()) return;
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
	out=ss+ " " +st; 
	m_combo->SetWindowText(out);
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
	out=ss+ " " +st; 
	m_combo->SetWindowText(out);
	return;
	}
	
}

////////////////////////////////////////////////////
void CComandBar::OnTa() 
{
	if(pBp==0)
	{
		CBp *p= new CBp();
		pBp=p;
		p->Create(IDD_SBP,NULL);
	}
}

////////////////////////////////////////////////////
LRESULT CComandBar::OnAccMen(WPARAM ,LPARAM ) 
{
	CString st,st1;
	m_combo = (CComboBox*)GetDlgItem(IDC_COMBO);
	m_combo->SetWindowText(direct);
	OnDir();
	return(0);
}
////////////////////////////////////////////////////
extern CLdbgApp theApp;
LRESULT CComandBar::OnAccMenInt(WPARAM ,LPARAM ) 
{
	CMainFrame *mf=(CMainFrame*)theApp.GetMainWnd();
	m_combo = (CComboBox*)GetDlgItem(IDC_COMBO);
	m_combo->SendMessage(WM_SETFOCUS);
	OnUpdateCmdUI(mf,FALSE);

	return(0);
}
////////////////////////////////////////////////////
void CComandBar::OnUpdateDir(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(dirVis);
}
void CComandBar::OnUpdateLine(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(lineVis);
}
void CComandBar::OnUpdateStop(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(stopVis);
}
void CComandBar::OnUpdateTa(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(taVis);
}
void CComandBar::OnCancel() 
{
	
}

//////////////////////////////////////////////////////
BOOL CComandBar::PreTranslateMessage(MSG* pMsg) 
{
//HOTKEY
	if (pMsg->message >= WM_KEYFIRST && pMsg->message <= WM_KEYLAST)
	{
		if (m_hAccel != NULL)
		{
			if (::TranslateAccelerator(m_hWnd, m_hAccel, pMsg))
			{
			//	MSG *SOME	=	pMsg;
			//	this->SendMessage(pMsg->message,pMsg->wParam,pMsg->lParam);
				return TRUE;
			}else
			if (::TranslateAccelerator(/*m_hWnd*/AfxGetMainWnd()->m_hWnd, m_hGlobalAccel, pMsg))
			{
				return TRUE;
			}
		}
	}	
//HOTKEY		
	return CMRCSizeDialogBar::PreTranslateMessage(pMsg);
}

void CComandBar::OnEditCopy() 
{
	CWnd*	Focused	=	GetFocus();
	CComboBoxEx*	ComboFocused	=	(CComboBoxEx*)Focused;
	ComboFocused->Copy();
	
}

void CComandBar::OnEditCut() 
{
	CWnd*	Focused	=	GetFocus();
	CComboBoxEx*	ComboFocused	=	(CComboBoxEx*)Focused;
	ComboFocused->Cut();
}


void CComandBar::OnEditPaste() 
{
	CWnd*	Focused	=	GetFocus();
	CComboBoxEx*	ComboFocused	=	(CComboBoxEx*)Focused;
	ComboFocused->Paste();
	
}

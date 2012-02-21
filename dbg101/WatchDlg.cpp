// WatchDlg.cpp : implementation file
//

#include "stdafx.h"
#include "dbg.h"
#include "WatchDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


CEvent CWatchDlg::_eWatchEndEdit(FALSE,TRUE);
CEvent CWatchDlg::_eWatchRefresh(FALSE,TRUE);
CEvent CWatchDlg::_eKillWatch(FALSE,TRUE);

/////////////////////////////////////////////////////////////////////////////
// Поток обновления Watch
DWORD WINAPI __WatchTh(LPVOID lpParam)
{

	CWatchDlg* pW = (CWatchDlg*)lpParam;
	if(pW==NULL) return (-1);

	CSingleLock _cs(&_csDbgInfo);

	CSyncObject* so[3] = {	&CWatchDlg::_eWatchRefresh,
							&CWatchDlg::_eWatchEndEdit,
							&CWatchDlg::_eKillWatch};
	CMultiLock ml(so,3);
	
	for(;;)
	{	int r = ml.Lock(INFINITE,FALSE);
	
		TRACE("\n__WatchEndEditTh is updating Watch");
				
		if( r==WAIT_OBJECT_0)
		{
		_cs.Lock();
			pW->_RefreshData();
		_cs.Unlock();
			CWatchDlg::_eWatchRefresh.ResetEvent();
		}
		else
		if(	r==WAIT_OBJECT_0+1)
		{
		_cs.Lock();
			pW->_EndEdit();
		_cs.Unlock();
			CWatchDlg::_eWatchEndEdit.ResetEvent();
		}
		else
		if(	r==WAIT_OBJECT_0+2)
		{
			CWatchDlg::_eKillWatch.ResetEvent();			
			return(0);
		}
	}

	return(0);
}

/////////////////////////////////////////////////////////////////////////////
// CWatchDlg dialog


CWatchDlg::CWatchDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CWatchDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWatchDlg)
	//}}AFX_DATA_INIT
	timerID = 1;
	pWatchTh = NULL;
}


void CWatchDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWatchDlg)
	DDX_Control(pDX, IDC_DT_LABEL, m_lDt);
	DDX_Control(pDX, IDC_DT, m_cbDt);
	DDX_Control(pDX, IDL_WATCH, m_lcWatch);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWatchDlg, CDialog)
	//{{AFX_MSG_MAP(CWatchDlg)
	ON_WM_SIZE()
	ON_NOTIFY(LVN_ENDLABELEDIT, IDL_WATCH, OnEndEdit)
	ON_NOTIFY(LVN_KEYDOWN, IDL_WATCH, OnKeydown)
	ON_NOTIFY(NM_DBLCLK, IDL_WATCH, OnDblClk)
	ON_WM_TIMER()
	ON_CBN_SELCHANGE(IDC_DT, OnSelchangeDt)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWatchDlg message handlers

BOOL CWatchDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();


	pWatchTh = AfxBeginThread((AFX_THREADPROC)__WatchTh,this);
	if(pWatchTh==NULL) throw (int)ERROR_REALIZE;
	TRACE1("\nwatch = %X",pWatchTh->m_nThreadID);


/*	DWORD id;
	hWatchEndEditTh = ::CreateThread(0,0,(LPTHREAD_START_ROUTINE)__WatchEndEditTh,
									this,0,&id);
	TRACE1("\n__WatchEndEditTh=0x%x",id);
*/
	
	m_CtrlsResize.SetParentWnd(this);
	m_CtrlsResize.AddControl(IDL_WATCH, BIND_ALL);
	m_CtrlsResize.AddControl(IDC_DT, BIND_TOP | BIND_LEFT);
	m_CtrlsResize.AddControl(IDC_DT_LABEL, BIND_TOP | BIND_LEFT);
	m_CtrlsResize.FixControls();
//---------------------------------------------------------------------------------	
	m_lcWatch.ModifyStyleEx(0,WS_EX_CLIENTEDGE);
	m_lcWatch.SetExtendedStyle(LVS_EX_FULLROWSELECT);
	
	m_lcWatch.InsertColumn(colFmt,"Name",LVCFMT_LEFT, 150);
	m_lcWatch.InsertColumn(colAdr,"Addr",LVCFMT_LEFT, 100);
	m_lcWatch.InsertColumn(colMod,"",LVCFMT_LEFT, 20);
	m_lcWatch.InsertColumn(colDat,"Value",LVCFMT_LEFT, 50000);
	
	// older versions of Windows* (NT 3.51 for instance)
	// fail with DEFAULT_GUI_FONT
	if (!m_font.CreatePointFont(100, "Courier"/*"System"*/))
		if (!m_font.CreateStockObject(DEFAULT_GUI_FONT))
			return -1;

	m_lcWatch.SetFont(&m_font);
	m_lcWatch.InsertItem(m_lcWatch.GetItemCount(),"");

	m_cbDt.SetCurSel(0);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CWatchDlg::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	m_CtrlsResize.OnSize();		
}

void CWatchDlg::OnOK(){  }
void CWatchDlg::OnCancel(){  }

void CWatchDlg::OnEndEdit(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	_iEndEdit = pDispInfo->item.iItem;
	_tEndEdit = pDispInfo->item.pszText;
	if((pWatchTh!=NULL) && !_eWatchEndEdit.Lock(0)) _eWatchEndEdit.SetEvent();

	*pResult = 0;
}

void CWatchDlg::OnKeydown(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_KEYDOWN* pLVKeyDown = (LV_KEYDOWN*)pNMHDR;
	if(pLVKeyDown->wVKey==0x002E)
	{	
		int sc = m_lcWatch.GetSelectedCount();
		for(int i=0;i<sc;i++)
		{	POSITION pos = m_lcWatch.GetFirstSelectedItemPosition();
			if(pos)
			{	int ic = m_lcWatch.GetItemCount();
				if(ic==1) m_lcWatch.SetItemText(0,colFmt,"");
				else
				{	int ni = m_lcWatch.GetNextSelectedItem(pos);
					if(ni>=0 && ni!=ic-1) m_lcWatch.DeleteItem(ni);				
				}
			}
		}
	}
	*pResult = 0;
}

void CWatchDlg::OnDblClk(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	int nSel = pNMListView->iItem;
	if(nSel>=0) m_lcWatch.EditLabel(nSel);
	*pResult = 0;
}

/////////////////////////////////////////////////////////////////////////////
void CWatchDlg::__ReadData(UINT32 fadr,ULONG cnt,char size,char type,CString &sOut )
{
	TRACE0("\nCWatchDlg::__ReadData: (i)");

// create format string
	CString fmt("| %.2d|");
	if(type=='u') fmt += "%u ";
	if(type=='d') fmt += "%d ";
	if(type=='o') fmt += "%o ";
	if(type=='x')
	{	if(size=='c') fmt += "0x%.2X ";
		else
		if(size=='w') fmt += "0x%.4X ";
		else
		if(size=='l') fmt += "0x%.8X ";
	}

// read data
	UINT32 fa = fadr; CString mess;
	for(ULONG i=0; i<cnt; i++)
	{	if(size=='c')	// read byte from memory
		{	UINT8 b;
			if(	CDebugger::m_Pko.pkoReadByte(fa,b)==ERROR_NO)
			{	
				if(type!='x')	mess.Format(fmt,i,(INT8)b);
				else			mess.Format(fmt,i,(UINT8)b);
				sOut+=mess;		}
			fa+=1;
		}
		else			// read word from memory
		if(size=='w')
		{	UINT16 w;
			if(	CDebugger::m_Pko.pkoReadWord(fa,w)==ERROR_NO)
			{	
				if(type!='x')	mess.Format(fmt,2*i,(INT16)w);
				else			mess.Format(fmt,2*i,(UINT16)w);				
				sOut+=mess;		}
			fa+=2;
		}
		else			// read double word from memory
		if(size=='l')
		{	W2DW l; l.dw=0;
			if(	CDebugger::m_Pko.pkoReadWord(fa,l.w[0])==ERROR_NO &&
				CDebugger::m_Pko.pkoReadWord(fa+2,l.w[1])==ERROR_NO)
			{	
				if(type!='x')	mess.Format(fmt,4*i,(INT32)l.dw);
				else			mess.Format(fmt,4*i,(UINT32)l.dw);
				sOut+=mess;		}
			fa+=4;
		}
	}

	TRACE0("\nCWatchDlg::__ReadData: (o)");

}

/////////////////////////////////////////////////////////////////////////////
void CWatchDlg::_EndEdit()
{

	if(	(!_tEndEdit.IsEmpty()) &&
		(_iEndEdit != -1))
	{
		CString str(_tEndEdit);
		str.TrimLeft(); str.TrimRight();
		int ic = m_lcWatch.GetItemCount();
		if( ic>0 && _iEndEdit==(ic-1) &&
			!str.IsEmpty())	m_lcWatch.InsertItem(ic,"");
	//////////////////////////////////////////////
	// get parameters
		CString s,strAdr,strFmt; int si=0;
		if(StrTok(str,s,' ',si))
		{	if(s[0]=='/') strFmt = s.Mid(1);
			else strAdr = s;
			s.Empty(); 
			if(StrTok(str,s,' ',si))
			{	if(s[0]=='/') strFmt = s.Mid(1);
				else strAdr = s;	}			
		}
	// analize format
		ULONG	cnt		= 1;			// count
		char	size	= 'w';
		char	type	= 'x';
		UINT32	sadr	= 0;
		UINT32	fadr	= 0;

		CDebugger::TakeFmt(strFmt,cnt,size,type);	
	// analize address
		CString sOut("Error symbol");
//|||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
		if( CDebugger::m_DbgInfo.diTakeAddr(strAdr,sadr))
		{	sOut.Empty();
			UINT8 par[4];
			if(CDebugger::m_Pko.pkoGetPAR(&par[0])==ERROR_NO)
			{	CSym::S2F(sadr,fadr,&par[0]);
				__ReadData(fadr,cnt,size,type,sOut);	}
			m_lcWatch.SetItemText(_iEndEdit,colAdr,ULongToStr(sadr,HEX));
		}	
//|||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
	// output data
		m_lcWatch.SetItemText(_iEndEdit,colFmt,_tEndEdit);
		m_lcWatch.SetItemText(_iEndEdit,colDat,sOut);
		m_lcWatch.Update(_iEndEdit);
	}
} 

/////////////////////////////////////////////////////////////////////////////
void CWatchDlg::_RefreshData()
{	
	CDbgApp* pApp = (CDbgApp*)AfxGetApp(); if(!pApp) return;
	if(!::IsWindow(m_lcWatch.m_hWnd)) return;

TRACE0("\nCWatchDlg::_RefreshData: (i)");

	UINT8 par[4]={0,0,0,0};
	try
	{	int ic = m_lcWatch.GetItemCount();
		if(ic<=0) throw (int)1;
		if(ic==1)
		{	CString ss = m_lcWatch.GetItemText(1,colFmt);
			if(ss.IsEmpty()) throw (int)(1);	}

		if(CDebugger::m_Pko.pkoGetPAR(&par[0])!=ERROR_NO) throw (int)(1);
		for(int i=0; i<ic; i++)
		{
			CString sComLine(m_lcWatch.GetItemText(i,colFmt));
			sComLine.TrimLeft(); sComLine.TrimRight();
			if(sComLine.IsEmpty()) continue;
			CString sOldData(m_lcWatch.GetItemText(i,colDat));
		//////////////////////////////////////////////
		// get parameters
			CString s,strAdr,strFmt; int si=0;
			if(StrTok(sComLine,s,' ',si))
			{	if(s[0]=='/') strFmt = s.Mid(1);
				else strAdr = s;
				s.Empty(); 
				if(StrTok(sComLine,s,' ',si))
				{	if(s[0]=='/') strFmt = s.Mid(1);
					else strAdr = s;	}			
			}
		// analize format
			ULONG	cnt		= 1;			// count
			char	size	= 'w';
			char	type	= 'x';
			UINT32	fadr	= 0;
			UINT32	sadr	= 0;

			CDebugger::TakeFmt(strFmt,cnt,size,type);
		// analize address
			CString sData("Error symbol");

			if(CDebugger::m_DbgInfo.diTakeAddr(strAdr,sadr))
			{	sData.Empty();
				CSym::S2F(sadr,fadr,&par[0]);
				__ReadData(fadr,cnt,size,type,sData);
				m_lcWatch.SetItemText(i,colAdr,ULongToStr(sadr,HEX));
			}

		// compare data
			CString mod("");
			if(sData.Find(sOldData)!=0) mod = "*";
			m_lcWatch.SetItemText(i,colMod,mod);
		// output data
			m_lcWatch.SetItemText(i,colDat,sData);		
		}
	}
	catch(int)
	{
	}

TRACE0("\nCWatchDlg::_RefreshData: (o)");
}

/////////////////////////////////////////////////////////////////////////////
void CWatchDlg::_ChangeDt() 
{
	CString s; m_cbDt.GetWindowText(s);
	UINT dt = StrToULong(s,DEC);

	if(dt==0) KillTimer(timerID);
	else SetTimer(timerID,dt*1000,0);	
}

/////////////////////////////////////////////////////////////////////////////
void CWatchDlg::OnSelchangeDt() 
{
	_ChangeDt();
}

/////////////////////////////////////////////////////////////////////////////
void CWatchDlg::OnTimer(UINT nIDEvent) 
{
	if(nIDEvent==timerID)
	{	
		CWatchBar* pwb = (CWatchBar*)GetParent();
		if(pwb && pwb->IsVisible())
		{
			if((pWatchTh!=NULL) && !_eWatchRefresh.Lock(0))
				_eWatchRefresh.SetEvent();
		}
	}
	CDialog::OnTimer(nIDEvent);
}

/////////////////////////////////////////////////////////////////////////////
void CWatchDlg::OnDestroy() 
{
	_eKillWatch.SetEvent();
	while(_eKillWatch.Lock(0));
	
	CDialog::OnDestroy();	
}

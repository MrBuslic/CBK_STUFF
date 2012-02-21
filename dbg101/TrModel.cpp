// TrModel.cpp : implementation file
//

#include "stdafx.h"
#include "Ldbg.h"
#include "TrModel.h"
#include "Model.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTrModel
extern void prmdi(CString);

IMPLEMENT_DYNCREATE(CTrModel, CWinThread)

CTrModel::CTrModel()
{
}
CTrModel::CTrModel(HWND hwndParent):m_W(hwndParent)
{
}

CTrModel::~CTrModel()
{
}

BOOL CTrModel::InitInstance()
{
			CModel *p= new CModel();
	p->Create(IDD_DIALOG1,NULL);
	return TRUE;
}

int CTrModel::ExitInstance()
{
	// TODO:  perform any per-thread cleanup here
	return CWinThread::ExitInstance();
}

BEGIN_MESSAGE_MAP(CTrModel, CWinThread)
	//{{AFX_MSG_MAP(CTrModel)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTrModel message handlers

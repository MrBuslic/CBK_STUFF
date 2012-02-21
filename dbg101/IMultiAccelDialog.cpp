// IMultiAccelDialog.cpp: implementation of the CIMultiAccelDialog class.
//
//////////////////////////////////////////////////////////////////////


#include "stdafx.h"
#include "IMultiAccelDialog.h"



#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

HACCEL	CIMultiAccelDialog::m_hAccel		=	NULL;
HACCEL	CIMultiAccelDialog::m_hGlobalAccel	=	NULL;

CIMultiAccelDialog::CIMultiAccelDialog()
{

}

CIMultiAccelDialog::CIMultiAccelDialog(UINT nIDTemplate, CWnd* pParentWnd):CDialog(nIDTemplate,pParentWnd)
{

}
	
CIMultiAccelDialog::CIMultiAccelDialog(LPCTSTR lpszTemplateName, CWnd* pParentWnd):CDialog(lpszTemplateName,pParentWnd)
{
}

CIMultiAccelDialog::~CIMultiAccelDialog()
{

}

void CIMultiAccelDialog::InitAccels(DWORD	ACCEL_ID,DWORD	GLACCEL_ID)
{
	m_hAccel = ::LoadAccelerators(AfxGetResourceHandle(), MAKEINTRESOURCE(ACCEL_ID));
	m_hGlobalAccel = ::LoadAccelerators(AfxGetResourceHandle(), MAKEINTRESOURCE(GLACCEL_ID));	
}

BOOL CIMultiAccelDialog::PreTranslateMessage(MSG *pMsg)
{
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
	return CDialog::PreTranslateMessage(pMsg);
}

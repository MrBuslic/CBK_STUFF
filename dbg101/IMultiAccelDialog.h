// IMultiAccelDialog.h: interface for the CIMultiAccelDialog class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_IMULTIACCELDIALOG_H__57215F18_50FD_4C2D_A901_E02ADE7CBF48__INCLUDED_)
#define AFX_IMULTIACCELDIALOG_H__57215F18_50FD_4C2D_A901_E02ADE7CBF48__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "stdafx.h"
//#include "DIMA_FILES\WINDRV\kpstdlib.h"	// Added by ClassView

//Класс реализовавает диалог на двух акселераторах: один глобальный, один локальный 
class CIMultiAccelDialog:public CDialog 
{

public:
	//Аццки отнаследованная функция
	BOOL PreTranslateMessage(MSG* pMsg);
	//Два статических акселератора и фуккция для их инициализации
	static HACCEL	m_hAccel, m_hGlobalAccel;
	static void InitAccels(DWORD	ACCEL_ID,DWORD	GLACCEL_ID);

	//все... наследование от этого класса вместо CDialog обеспечит легую жизнь многи поколениям 
	//программистов "Субмикрона", в т.ч. и мне =)
	CIMultiAccelDialog();
	CIMultiAccelDialog(UINT nIDTemplate, CWnd* pParentWnd = NULL);
	CIMultiAccelDialog(LPCTSTR lpszTemplateName, CWnd* pParentWnd = NULL);
	virtual ~CIMultiAccelDialog();

};

#endif // !defined(AFX_IMULTIACCELDIALOG_H__57215F18_50FD_4C2D_A901_E02ADE7CBF48__INCLUDED_)

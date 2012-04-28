// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__4A5C1AF9_1E44_11D3_8FE1_00605204D67A__INCLUDED_)
#define AFX_STDAFX_H__4A5C1AF9_1E44_11D3_8FE1_00605204D67A__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxdisp.h>        // MFC OLE automation classes
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#include "..\DOCK\inc\mrcext.h"
#include <afxtempl.h>
#include <afxpriv.h> 
#include <afxole.h>
#include "IMultiAccelDialog.h"

//#include "..\demoserver\DbgProto.h"

#endif // _AFX_NO_AFXCMN_SUPPORT


//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#include <exception>
class SerialError : public std::exception
{
public:
	SerialError(int code, char* file=NULL, int line=0) { errmsg.Format("%u: Ошибка при обмене @ (%s:%d)", code, file, line); };
	virtual const char* what() const 
	{
		return errmsg;
	};
private:
	CString errmsg;
};

#define CHECK_PKO(op, x) if (op != 0) throw SerialError(0, __FILE__, __LINE__); // !!
#define CHECK_MEMOP(op) if (op != 0) throw SerialError(1, __FILE__, __LINE__); // !!
#endif // !defined(AFX_STDAFX_H__4A5C1AF9_1E44_11D3_8FE1_00605204D67A__INCLUDED_)
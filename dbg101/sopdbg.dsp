# Microsoft Developer Studio Project File - Name="sopdbg" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=sopdbg - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "sopdbg.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "sopdbg.mak" CFG="sopdbg - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "sopdbg - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "sopdbg - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "sopdbg - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /MD /W4 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /FR /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x419 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x419 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 LIb/mrcext4.lib Dima_Files/adri_dll.lib Dima_Files/MKP_Dll.lib Dima_Files/MIS_Dll.lib Dima_Files/MVU_Dll.lib Dima_Files/MKS_Dll.lib Dima_Files/PCI_MKO_Driv.lib Dima_Files/Test_PKO.lib /nologo /subsystem:windows /machine:I386 /out:"Release/dbg101.exe"

!ELSEIF  "$(CFG)" == "sopdbg - Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /MDd /W4 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /D "_AFXDLL" /FR /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x419 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x419 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 LIb/mrcext4d.lib Dima_Files/adri_dll.lib Dima_Files/MKP_Dll.lib Dima_Files/MIS_Dll.lib Dima_Files/MVU_Dll.lib Dima_Files/MKS_Dll.lib Dima_Files/PCI_MKO_BASE_Dll.lib Dima_Files/Test_PKO.lib Dima_Files/Adsapi32.lib Dima_Files/PISODIO.LIB Dima_Files/MPI_Dll.lib Dima_Files/IPV_DLL.lib Dima_Files/PCI-Dask.lib /nologo /subsystem:windows /debug /machine:I386 /out:"Debug/dbg101.exe" /pdbtype:sept

!ENDIF 

# Begin Target

# Name "sopdbg - Win32 Release"
# Name "sopdbg - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\Dima_Files\WinDrv\a1_lib.c

!IF  "$(CFG)" == "sopdbg - Win32 Release"

!ELSEIF  "$(CFG)" == "sopdbg - Win32 Debug"

# SUBTRACT CPP /YX /Yc /Yu

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Bp.cpp
# End Source File
# Begin Source File

SOURCE=.\CCrystalEditView.cpp
# End Source File
# Begin Source File

SOURCE=.\CCrystalTextBuffer.cpp
# End Source File
# Begin Source File

SOURCE=.\CCrystalTextView.cpp
# End Source File
# Begin Source File

SOURCE=.\CCrystalTextView2.cpp
# End Source File
# Begin Source File

SOURCE=.\CEditReplaceDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\CFindTextDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\ChildFrm.cpp
# End Source File
# Begin Source File

SOURCE=.\ComandBar.cpp
# End Source File
# Begin Source File

SOURCE=.\cplusplus.cpp
# End Source File
# Begin Source File

SOURCE=.\Diadma.cpp
# End Source File
# Begin Source File

SOURCE=.\DIAGLOB.cpp
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\Dima_Func.cpp
# End Source File
# Begin Source File

SOURCE=.\DISASS.CPP
# End Source File
# Begin Source File

SOURCE=.\disloc.cpp
# End Source File
# Begin Source File

SOURCE=.\DismBar.cpp
# End Source File
# Begin Source File

SOURCE=.\Dm.cpp
# End Source File
# Begin Source File

SOURCE=.\Dr.cpp
# End Source File
# Begin Source File

SOURCE=.\editres.rc
# PROP Exclude_From_Build 1
# End Source File
# Begin Source File

SOURCE=.\fcom.cpp
# End Source File
# Begin Source File

SOURCE=.\forDMA.cpp
# End Source File
# Begin Source File

SOURCE=.\forelf.cpp
# End Source File
# Begin Source File

SOURCE=.\Forstruct.cpp
# End Source File
# Begin Source File

SOURCE=.\IMultiAccelDialog.cpp
# End Source File
# Begin Source File

SOURCE=.\Intkom.cpp
# End Source File
# Begin Source File

SOURCE=.\ListEditView.cpp
# End Source File
# Begin Source File

SOURCE=.\mail.cpp
# End Source File
# Begin Source File

SOURCE=.\MainFrm.cpp
# End Source File
# Begin Source File

SOURCE=.\Multi.cpp
# End Source File
# Begin Source File

SOURCE=.\Newmem.cpp
# End Source File
# Begin Source File

SOURCE=.\PKO.CPP
# End Source File
# Begin Source File

SOURCE=.\Rf.cpp
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\SKEN.cpp
# End Source File
# Begin Source File

SOURCE=.\sopdbg.cpp
# End Source File
# Begin Source File

SOURCE=.\hlp\sopdbg.hpj

!IF  "$(CFG)" == "sopdbg - Win32 Release"

USERDEP__SOPDB="$(ProjDir)\hlp\AfxCore.rtf"	"$(ProjDir)\hlp\AfxPrint.rtf"	
# Begin Custom Build - Making help file...
OutDir=.\Release
ProjDir=.
TargetName=dbg101
InputPath=.\hlp\sopdbg.hpj

"$(OutDir)\$(TargetName).hlp" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	call "$(ProjDir)\makehelp.bat"

# End Custom Build

!ELSEIF  "$(CFG)" == "sopdbg - Win32 Debug"

USERDEP__SOPDB="$(ProjDir)\hlp\AfxCore.rtf"	"$(ProjDir)\hlp\AfxPrint.rtf"	
# Begin Custom Build - Making help file...
OutDir=.\Debug
ProjDir=.
TargetName=dbg101
InputPath=.\hlp\sopdbg.hpj

"$(OutDir)\$(TargetName).hlp" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	call "$(ProjDir)\makehelp.bat"

# End Custom Build

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\sopdbg.rc
# End Source File
# Begin Source File

SOURCE=.\sopdbgDoc.cpp
# End Source File
# Begin Source File

SOURCE=.\sopdbgView.cpp
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\WinDrv\status_strings.c

!IF  "$(CFG)" == "sopdbg - Win32 Release"

!ELSEIF  "$(CFG)" == "sopdbg - Win32 Debug"

# SUBTRACT CPP /YX /Yc /Yu

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# Begin Source File

SOURCE=.\step.cpp
# End Source File
# Begin Source File

SOURCE=.\ThDeb.cpp
# End Source File
# Begin Source File

SOURCE=.\TIPI.CPP
# End Source File
# Begin Source File

SOURCE=.\TypeForm.cpp
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\WinDrv\utils.c

!IF  "$(CFG)" == "sopdbg - Win32 Release"

!ELSEIF  "$(CFG)" == "sopdbg - Win32 Debug"

# SUBTRACT CPP /YX /Yc /Yu

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Dima_Files\WinDrv\windrvr_events.c

!IF  "$(CFG)" == "sopdbg - Win32 Release"

!ELSEIF  "$(CFG)" == "sopdbg - Win32 Debug"

# SUBTRACT CPP /YX /Yc /Yu

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\Dima_Files\WinDrv\windrvr_int_thread.c

!IF  "$(CFG)" == "sopdbg - Win32 Release"

!ELSEIF  "$(CFG)" == "sopdbg - Win32 Debug"

# SUBTRACT CPP /YX /Yc /Yu

!ENDIF 

# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\Dima_Files\WinDrv\a1_lib.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\WinDrv\bits.h
# End Source File
# Begin Source File

SOURCE=.\Bp.h
# End Source File
# Begin Source File

SOURCE=.\CCrystalEditView.h
# End Source File
# Begin Source File

SOURCE=.\CCrystalTextBuffer.h
# End Source File
# Begin Source File

SOURCE=.\CCrystalTextView.h
# End Source File
# Begin Source File

SOURCE=.\cedefs.h
# End Source File
# Begin Source File

SOURCE=.\CEditReplaceDlg.h
# End Source File
# Begin Source File

SOURCE=.\CFindTextDlg.h
# End Source File
# Begin Source File

SOURCE=.\ChildFrm.h
# End Source File
# Begin Source File

SOURCE=.\ComandBar.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\DEVICE.H
# End Source File
# Begin Source File

SOURCE=.\Diadma.h
# End Source File
# Begin Source File

SOURCE=.\DIAGLOB.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\Dima_Func.h
# End Source File
# Begin Source File

SOURCE=.\disloc.h
# End Source File
# Begin Source File

SOURCE=.\DismBar.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\DLLClient.h
# End Source File
# Begin Source File

SOURCE=.\Dm.h
# End Source File
# Begin Source File

SOURCE=.\Dr.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\Driver.h
# End Source File
# Begin Source File

SOURCE=.\editcmd.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\EVENT.H
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\IEasyDriver.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\IEasyPort.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\IFactory.h
# End Source File
# Begin Source File

SOURCE=.\IMultiAccelDialog.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\KIOP.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\WinDrv\kpstdlib.h
# End Source File
# Begin Source File

SOURCE=.\Ldbg.h
# End Source File
# Begin Source File

SOURCE=.\LdbgView.h
# End Source File
# Begin Source File

SOURCE=.\ListEditView.h
# End Source File
# Begin Source File

SOURCE=.\MainFrm.h
# End Source File
# Begin Source File

SOURCE=.\Multi.h
# End Source File
# Begin Source File

SOURCE=.\Newmem.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\OS.H
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\PARAS.H
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\PCI.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\WinDrv\pci_regs.h
# End Source File
# Begin Source File

SOURCE=.\Resource.h
# End Source File
# Begin Source File

SOURCE=.\Rf.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\SKEN.h
# End Source File
# Begin Source File

SOURCE=.\sopdbgDoc.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\WinDrv\status_strings.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.h
# End Source File
# Begin Source File

SOURCE=.\TypeForm.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\WinDrv\utils.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\WinDrv\wd_ver.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\WinDrv\windrvr.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\WinDrv\windrvr_events.h
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\WinDrv\windrvr_int_thread.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;cnt;rtf;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\res\Ldbg.ico
# End Source File
# Begin Source File

SOURCE=.\res\LdbgDoc.ico
# End Source File
# Begin Source File

SOURCE=.\res\mg_cur.cur
# End Source File
# Begin Source File

SOURCE=.\res\sopdbg.ico
# End Source File
# Begin Source File

SOURCE=.\res\sopdbgDoc.ico
# End Source File
# Begin Source File

SOURCE=.\res\Toolbar.bmp
# End Source File
# End Group
# Begin Group "Help Files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\hlp\AfxCore.rtf
# End Source File
# Begin Source File

SOURCE=.\hlp\AfxPrint.rtf
# End Source File
# Begin Source File

SOURCE=.\hlp\AppExit.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\Bullet.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\CurArw2.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\CurArw4.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\CurHelp.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\EditCopy.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\EditCut.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\EditPast.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\EditUndo.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\FileNew.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\FileOpen.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\FilePrnt.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\FileSave.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\HlpSBar.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\HlpTBar.bmp
# End Source File
# Begin Source File

SOURCE=.\MakeHelp.bat
# End Source File
# Begin Source File

SOURCE=.\hlp\RecFirst.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\RecLast.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\RecNext.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\RecPrev.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\Scmax.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\ScMenu.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\Scmin.bmp
# End Source File
# Begin Source File

SOURCE=.\hlp\sopdbg.cnt
# End Source File
# End Group
# Begin Source File

SOURCE=.\ReadMe.txt
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\REGKEY\VT_Drivers.ri
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\REGKEY\VT_EasyDriver.ri
# End Source File
# Begin Source File

SOURCE=.\Dima_Files\REGKEY\VT_Library.ri
# End Source File
# End Target
# End Project

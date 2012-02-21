# Microsoft Developer Studio Project File - Name="RomChipDll" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=RomChipDll - Win32 DebugWithError2
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "RomChipDll.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "RomChipDll.mak" CFG="RomChipDll - Win32 DebugWithError2"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "RomChipDll - Win32 Release" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "RomChipDll - Win32 Debug" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "RomChipDll - Win32 ReleaseWithError1" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "RomChipDll - Win32 ReleaseWithError2" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "RomChipDll - Win32 DebugWithError1" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "RomChipDll - Win32 DebugWithError2" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "RomChipDll - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_AFXEXT" /D "_WINDLL" /D "_PKO_FAST" /D "_TST_OS" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x419 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x419 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /dll /machine:I386
# ADD LINK32 /nologo /subsystem:windows /dll /machine:I386 /out:"Release/smRomChip.dll"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=copy Pko.h ..\Common\Lib\Pko.h	copy RomChip.h ..\Common\Lib\RomChip.h	copy Release\smRomChip.dll ..\Common\Lib\smRomChip.dll	copy Release\smRomChip.lib ..\Common\Lib\smRomChip.lib	copy RomChip.h ..\Common\Lib\RomChip.h	copy Release\smRomChip.dll ..\!Distributive\Release\smRomChip.dll
# End Special Build Tool

!ELSEIF  "$(CFG)" == "RomChipDll - Win32 Debug"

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
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x419 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x419 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /dll /debug /machine:I386 /pdbtype:sept
# ADD LINK32 /nologo /subsystem:windows /dll /debug /machine:I386 /out:"Debug/smRomChipd.dll" /pdbtype:sept
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=copy Debug\smRomChipd.dll ..\Common\Lib\smRomChipd.dll	copy Debug\smRomChipd.lib ..\Common\Lib\smRomChipd.lib	copy RomChip.h ..\Common\Lib\RomChip.h	copy Debug\smRomChipd.dll ..\!Distributive\Debug\smRomChipd.dll	copy Pko.h ..\Common\Lib\Pko.h
# End Special Build Tool

!ELSEIF  "$(CFG)" == "RomChipDll - Win32 ReleaseWithError1"

# PROP BASE Use_MFC 5
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "RomChipDll___Win32_ReleaseWithError1"
# PROP BASE Intermediate_Dir "RomChipDll___Win32_ReleaseWithError1"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseWithError1"
# PROP Intermediate_Dir "ReleaseWithError1"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_AFXEXT" /D "_WINDLL" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_AFXEXT" /D "_WINDLL" /D "_WITH_ERROR1" /D "_PKO_FAST" /D "_TST_OS" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x419 /d "NDEBUG"
# ADD RSC /l 0x419 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /dll /machine:I386 /out:"Release/smRomChip.dll"
# ADD LINK32 ..\Common\Lib\smErr.lib /nologo /subsystem:windows /dll /machine:I386 /out:"ReleaseWithError1/smRomChip_WithError1.dll"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=copy Pko.h ..\Common\Lib\Pko.h	copy RomChip.h ..\Common\Lib\RomChip.h
# End Special Build Tool

!ELSEIF  "$(CFG)" == "RomChipDll - Win32 ReleaseWithError2"

# PROP BASE Use_MFC 5
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "RomChipDll___Win32_ReleaseWithError2"
# PROP BASE Intermediate_Dir "RomChipDll___Win32_ReleaseWithError2"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ReleaseWithError2"
# PROP Intermediate_Dir "ReleaseWithError2"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_AFXEXT" /D "_WINDLL" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_AFXEXT" /D "_WINDLL" /D "_WITH_ERROR2" /D "_PKO_FAST" /D "_TST_OS" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x419 /d "NDEBUG"
# ADD RSC /l 0x419 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /dll /machine:I386 /out:"Release/smRomChip.dll"
# ADD LINK32 ..\Common\Lib\smErr.lib /nologo /subsystem:windows /dll /machine:I386 /out:"ReleaseWithError2/smRomChip_WithError2.dll"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=copy Pko.h ..\Common\Lib\Pko.h	copy RomChip.h ..\Common\Lib\RomChip.h
# End Special Build Tool

!ELSEIF  "$(CFG)" == "RomChipDll - Win32 DebugWithError1"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "RomChipDll___Win32_DebugWithError1"
# PROP BASE Intermediate_Dir "RomChipDll___Win32_DebugWithError1"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugWithError1"
# PROP Intermediate_Dir "DebugWithError1"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /D "_WITH_ERROR1" /D "_PKO_FAST" /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x419 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x419 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /dll /debug /machine:I386 /out:"Debug/smRomChipd.dll" /pdbtype:sept
# ADD LINK32 ..\Common\Lib\smErrd.lib /nologo /subsystem:windows /dll /debug /machine:I386 /out:"DebugWithError1/smRomChip_WithError1d.dll" /pdbtype:sept
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=copy Debug\smRomChipd.dll ..\Common\Lib\smRomChipd.dll	copy Debug\smRomChipd.lib ..\Common\Lib\smRomChipd.lib	copy RomChip.h ..\Common\Lib\RomChip.h	copy Debug\smRomChipd.dll ..\!Distributive\Debug\smRomChipd.dll	copy Pko.h ..\Common\Lib\Pko.h
# End Special Build Tool

!ELSEIF  "$(CFG)" == "RomChipDll - Win32 DebugWithError2"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "RomChipDll___Win32_DebugWithError2"
# PROP BASE Intermediate_Dir "RomChipDll___Win32_DebugWithError2"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugWithError2"
# PROP Intermediate_Dir "DebugWithError2"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /D "_WITH_ERROR1" /D "_PKO_FAST" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /D "_AFXEXT" /D "_WITH_ERROR2" /D "_PKO_FAST" /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x419 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x419 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /dll /debug /machine:I386 /out:"Debug/smRomChipd.dll" /pdbtype:sept
# ADD LINK32 ..\Common\Lib\smErrd.lib /nologo /subsystem:windows /dll /debug /machine:I386 /out:"DebugWithError2/smRomChip_WithError2d.dll" /pdbtype:sept
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=copy Debug\smRomChipd.dll ..\Common\Lib\smRomChipd.dll	copy Debug\smRomChipd.lib ..\Common\Lib\smRomChipd.lib	copy RomChip.h ..\Common\Lib\RomChip.h	copy Debug\smRomChipd.dll ..\!Distributive\Debug\smRomChipd.dll	copy Pko.h ..\Common\Lib\Pko.h
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "RomChipDll - Win32 Release"
# Name "RomChipDll - Win32 Debug"
# Name "RomChipDll - Win32 ReleaseWithError1"
# Name "RomChipDll - Win32 ReleaseWithError2"
# Name "RomChipDll - Win32 DebugWithError1"
# Name "RomChipDll - Win32 DebugWithError2"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\Common\echo.cpp
# End Source File
# Begin Source File

SOURCE=.\Pko.cpp
# End Source File
# Begin Source File

SOURCE=.\RomChip.cpp
# End Source File
# Begin Source File

SOURCE=.\RomChipDll.cpp
# End Source File
# Begin Source File

SOURCE=.\RomChipDll.rc
# End Source File
# Begin Source File

SOURCE=.\RomTypeDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\Common\echo.h
# End Source File
# Begin Source File

SOURCE=.\Pko.h
# End Source File
# Begin Source File

SOURCE=.\Resource.h
# End Source File
# Begin Source File

SOURCE=.\RomChip.h
# End Source File
# Begin Source File

SOURCE=.\RomTypeDlg.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\res\RomChipDll.rc2
# End Source File
# End Group
# Begin Source File

SOURCE=.\ReadMe.txt
# End Source File
# End Target
# End Project

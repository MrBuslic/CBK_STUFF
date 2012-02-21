@echo off
goto :done
REM -- First make map file from Microsoft Visual C++ generated resource.h
echo // MAKEHELP.BAT generated Help Map file.  Used by SOPDBG.HPJ. >"hlp\sopdbg.hm"
echo. >>"hlp\sopdbg.hm"
echo // Commands (ID_* and IDM_*) >>"hlp\sopdbg.hm"
makehm ID_,HID_,0x10000 IDM_,HIDM_,0x10000 resource.h >>"hlp\sopdbg.hm"
echo. >>"hlp\sopdbg.hm"
echo // Prompts (IDP_*) >>"hlp\sopdbg.hm"
makehm IDP_,HIDP_,0x30000 resource.h >>"hlp\sopdbg.hm"
echo. >>"hlp\sopdbg.hm"
echo // Resources (IDR_*) >>"hlp\sopdbg.hm"
makehm IDR_,HIDR_,0x20000 resource.h >>"hlp\sopdbg.hm"
echo. >>"hlp\sopdbg.hm"
echo // Dialogs (IDD_*) >>"hlp\sopdbg.hm"
makehm IDD_,HIDD_,0x20000 resource.h >>"hlp\sopdbg.hm"
echo. >>"hlp\sopdbg.hm"
echo // Frame Controls (IDW_*) >>"hlp\sopdbg.hm"
makehm IDW_,HIDW_,0x50000 resource.h >>"hlp\sopdbg.hm"
REM -- Make help for Project SOPDBG


echo Building Win32 Help files
start /wait hcw /C /E /M "hlp\sopdbg.hpj"
if errorlevel 1 goto :Error
if not exist "hlp\sopdbg.hlp" goto :Error
if not exist "hlp\sopdbg.cnt" goto :Error
echo.
if exist Debug\nul copy "hlp\sopdbg.hlp" Debug
if exist Debug\nul copy "hlp\sopdbg.cnt" Debug
if exist Release\nul copy "hlp\sopdbg.hlp" Release
if exist Release\nul copy "hlp\sopdbg.cnt" Release
echo.
goto :done

:Error
echo hlp\sopdbg.hpj(1) : error: Problem encountered creating help file

:done
echo.

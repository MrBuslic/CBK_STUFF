@echo off
if "%1" == "" GOTO end

mkdir Build
mkdir Build\%1

echo Building PKO files
call build_cbk %1
xcopy /E /Y CBK\CBKbuild\bin\*.* Build\
xcopy /E /Y CBK\CBKbuild\lib\*.* Build\

echo Building Dock control
call build_dock %1
copy DOCK\bin\ Build\%1

rem xcopy /E /Y Build\%1\*.dll Build\
rem xcopy /E /Y Build\%1\*.lib Build\

echo Building Dbg101
call build_dbg %1
copy dbg101\%1\dbg101.exe Build\%1

:end
echo Specify debug/release build
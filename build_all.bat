@echo off
if "%1" == "" GOTO end

mkdir Build
mkdir Build\%1

echo Building PKO files
call build_cbk %1
echo WTF
copy CBK\CBKbuild\ Build\%1

echo Building Dock control
call build_dock %1
copy DOCK\bin\ Build\%1

echo Building Dbg101
call build_dbg %1
copy dbg101\%1\dbg101.exe Build\%1

:end
echo Specify debug/release build
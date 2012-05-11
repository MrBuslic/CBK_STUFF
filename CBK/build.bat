@echo off
if "%1" == "" GOTO end

cd CBKBuild
cmake -Wno-dev -G "Visual Studio 9 2008" ../
devenv /clean %1 CBKLibs.sln
devenv /build %1 CBKLibs.sln

cd ..

:end
echo Specify debug/release build
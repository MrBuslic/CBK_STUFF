@echo off

if %1=="" exit
  
mkdir ..\CBKBuild\%1 
copy %1\cbk_pkodll.dll ..\CBKBuild\%1
copy %1\cbk_pko.lib ..\CBKBuild\%1 
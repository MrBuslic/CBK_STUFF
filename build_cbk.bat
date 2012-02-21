cd CBK

cd cbk_pkodll
devenv /clean %1 /project cbk_pkodll RomChipDll.vcproj
devenv /build %1 /project cbk_pkodll RomChipDll.vcproj
copy %1\cbk_pko.dll ..\CBKbuild
copy %1\cbk_pko.lib ..\CBKbuild
cd ..
cd CBKFlash
devenv /clean %1 /project CBKFlash CBKFlash.vcproj
devenv /build %1 /project CBKFlash CBKFlash.vcproj
copy %1\CBKFlash.dll ..\CBKbuild
copy %1\CBKFlash.lib ..\CBKbuild
cd ..

cd ..


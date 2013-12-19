// CBKFlash_ctest.cpp: определяет точку входа для консольного приложения.
//

#include "stdafx.h"
#include <iostream>
#include <locale>
//#define CBKFLASH_DLL
#include <Rom.h>

void PlainMessageOut(LPCSTR pMessage) { return /*std::cout << pMessage << std::endl */; } ;

class DummyRomInterface : public RomInteractionInterface
{
	void PlainMessageOut(char* pMessage) { ::PlainMessageOut(pMessage); } ;
	bool ClearOsBuf() override { return true; } ;
	bool CleanChip() override { return true; } ;
	bool CleanSector(ULONG index) override { return true; } ;
	bool BlockRead(ULONG *block, ULONG startAddr, ULONG sizeW) override { return true; } ;
	bool BlockWrite(ULONG *block, ULONG startAddr, ULONG sizeW) override { return true; } ;
	bool CommitWriteOps() override {return true;};
};

int _tmain(int argc, _TCHAR* argv[])
{
	//std::locale::global(std::locale(""));
	//std::cout << "ROMCalc v0.1" << std::endl;
	if (argc != 2)
		return -1;

	int sectors[8] = {};
	DummyRomInterface romIf;
	CRom* rom = GetRomInstance(&PlainMessageOut);
	rom->Init(&romIf);
	rom->ModelOpen(argv[1]);

	//std::cout << "Sectors: ";
	//for (int i=0; i<8; ++i)
	//	if (sectors[i] != 0)
	//		std::cout << i << " ";
	//
	//std::cout << std::endl;
	//rom->SectorWrite(2);

	std::cout << rom->GetModelDataSize() << std::endl;
	rom->ModelClose();
	
	return 0;
}


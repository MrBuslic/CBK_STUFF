// CBKFlash_ctest.cpp: определяет точку входа для консольного приложения.
//

#include "stdafx.h"
#include <iostream>
#include <locale>
#include <boost/program_options/parsers.hpp>
#include <boost/program_options/variables_map.hpp>

#define CHECK(_f, i) if (!_f) { throw i; };

namespace bpo = boost::program_options;

enum eraseFlags
{
	//rfEraseNone	  = 0x0000,
	rfEraseBusy   = 0x0001,
	rfEraseAll    = 0x0002,
	rfCheckFast   = 0x0004,
	rfAllVMs      = 0x0008
};

enum runType
{
	runHelp		= 0,
	runErase	= 0x0001,
	runWrite	= 0x0002,
	runCompare	= 0x0004
};

std::string addr, rompath;
unsigned short runMode = 0, runFlags = 0;
int vmnumber = 0;

void myLogProc(LPCSTR str)
{
	std::cout << "Log: " << str << std::endl;
}

bool parseArgs(int argc, _TCHAR* argv[])
{
	bpo::options_description desc;
	desc.add_options()
		("help", "Выдать эту справку")

		("rompath", bpo::value<std::string>(), "Путь до файла модели")
		("vxiaddr", bpo::value<std::string>(), "Адрес мезонина на шине VXI (VXIx::xx::INSTR)")
		("runmode", bpo::value<std::string>(), "Режим: compare|write|erase")
		("vm", bpo::value<int>()->default_value(0), "Номер вычислительного модуля (0-3)")

		("erase-model", "Стереть сектора, занятые моделью")
		("erase-chip", "Стереть ПЗУ целиком")
		("fast-check", "Сравнить только ТОПСЕГ")
		("all-vms", "Выполнить операцию на всех ВМ, а не на одной")
		;
	
	bpo::positional_options_description pd; 
	pd.add("runmode", 1);
	pd.add("vxiaddr", 1);
	pd.add("rompath", -1);
	
	bpo::variables_map vm;
	bpo::command_line_parser wlp(argc, argv);
	wlp.options(desc);
	wlp.positional(pd);
	//wlp.allow_unregistered();

	//bpo::store(bpo::parse_command_line(argc, argv, desc), vm);

	try
	{
		bpo::store(wlp.run(), vm);
		bpo::notify(vm);

		if (!vm["help"].empty())
			runMode = runHelp;
		if (!vm["erase-model"].empty())
			runFlags = rfEraseBusy;
		if (!vm["erase-chip"].empty())
			runFlags = rfEraseAll;
		if (!vm["fast-check"].empty())
			runFlags = rfCheckFast;
		if (!vm["all-vms"].empty())
			runFlags |= rfAllVMs;
		if (!vm["runmode"].empty())
		{
			std::string mode = vm["runmode"].as<std::string>();
			if (mode == "compare")
				runMode = runCompare;
			else if (mode == "write")
				runMode = runWrite;
			else if (mode == "erase")
				runMode = runErase;
			else 
				runMode = runHelp;
		}
		vmnumber = vm["vm"].as<int>();
		addr	 = vm["vxiaddr"].as<std::string>();
		rompath  = vm["rompath"].as<std::string>();
		if ((vmnumber>3) || (vmnumber<0))
			throw 0;
	}
	catch(...) //boost::bad_any_cast
	{
		//std::cout << "Argument parsing failed!" << std::endl;
		std::cout << "Использование: " << argv[0] << " [опции] runmode vxiaddr rompath" << std::endl;
		desc.print(std::cout);
		return false;		
	}
	return true;
}

int _tmain(int argc, _TCHAR* argv[])
{
	std::locale::global(std::locale(""));
	std::cout << "CBKFlash v.0.5" << std::endl;
	
	if (!parseArgs(argc, argv))
		return 1;

	std::cout << "VXI addr: " << addr	 << "\t Номер ВМ: "		<< vmnumber	<< "\nФайл модели: " << rompath  << std::endl;
	//std::cout << "Mode: " << std::hex << runMode << " Flags: "	<< std::hex << runFlags << std::endl;
	//return 0;

	int retval = 0;
	CPko* pkoIf = GetPkoInstance((LogProc)myLogProc);
	pkoIf->InitPko(addr.c_str());
	CRom* rom = GetRomInstance((LogProc)myLogProc);
	//ULONG err=-1, timestamp=-1;
	//pkoIf->PkoRmf(0xA0000414, 4, (UCHAR*)(&timestamp));
	//pkoIf->PkoRmf(0xA0000418, 4, (UCHAR*)(&err));
	//std::cout << "Timestamp: " << std::hex << timestamp << " Err: " << std::hex << err << std::endl;
	//pkoIf->RdatAdr(0xA0000414, timestamp);
	//pkoIf->RdatAdr(0xA0000418, err);
	//std::cout << "Timestamp: " << std::hex << timestamp << " Err: " << std::hex << err << std::endl;
	

	int vmStart = vmnumber, vmEnd = vmnumber+1;
	if (runFlags & rfAllVMs)
	{
		vmStart = 0; 
		vmEnd = RS422::s_iMaxVMs;
	}

	for (int i=vmStart; i<vmEnd; i++)
	{
		pkoIf->SwitchVM(VMs[i]); //vmnumber
		try
		{
			CHECK(rom->Init(pkoIf), 0);
			CHECK(rom->ModelOpen(rompath.c_str()), 1);
			if (runMode & runCompare)
			{
				//CHECK(rom->ModelCompare(), 2);
				rom->ModelCompare((runFlags & rfCheckFast)!=0);
			}
			else if (runMode & (runWrite | runErase))
			{
				if (runFlags & rfEraseBusy)
				{
					CHECK(rom->ModelSectorsClean(), 3);
				}
				else if (runFlags & rfEraseAll)
				{
					CHECK(rom->ChipClean(), 4);
				}

				if (runMode & runWrite)
				{
					CHECK(rom->ModelWrite(), 5);
				}
			}
			CHECK(rom->ModelClose(), 6);


			/*Sleep(1000);

			CHECK(rom->Init(rs422if_2), 10);
			CHECK(rom->ModelOpen(rompath.c_str()), 11);
			if (runMode & runCompare)
			{
			rom->ModelCompare();
			}
			CHECK(rom->ModelClose(), 16);*/

			retval = 0;
		}
		catch(int i)
		{
			std::cout << "Exception caught, stage " << i << std::endl;
			retval = 1;
		}
		catch(std::exception e)
		{
			std::cout << "Exception caught: " << e.what() << std::endl;
			retval = 1;
		}
		catch(...)
		{
			std::cout << "Unknown exception caught, is VISA busy?" << std::endl;
			return 2;
		}
	}

	FreeRomInstance(rom);
	FreePkoInstance(pkoIf);
	return retval;
}


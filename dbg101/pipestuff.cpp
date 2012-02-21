#include "stdafx.h"
#include "pipestuff.h"

PipeClient* pclient;

bool PipeInit()
{
	pclient = new PipeClient(lpszPipename);	
	if (!pclient->Connect())
	{
		MessageBox(NULL, "Не установлена связь с КПА!", "Автономный режим", MB_ICONERROR);
		return false;
	}
	else
	{
		DBGMSG msg;
		msg.bStart = true;
		//msg.msgtype = pipeData;
		//msg.datatype = msgVersion;
		//const int ver = 0x100;
		//memcpy(&msg.data, &ver, sizeof(int));
		if (!pclient->Write(&msg, sizeof(msg))) 
		{
			MessageBox(NULL, "WriteFile failed\n", "", 32); 
			return false;
		}
		pclient->Flush();
	};
	return true;
};

bool PipeDeinit()
{
	if (pclient)
	{
		DBGMSG final;
		final.bFinal = true;
		if (!pclient->Write(&final, sizeof(final))) 
		{
			MessageBox(NULL, "WriteFile failed\n", "", 32); 
			return false;
		}
		pclient->Flush();
		Sleep(1000);
		delete pclient;
	}
	return true;
};

bool PokeClient()
{
	return true;
};
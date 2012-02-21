#include "stdafx.h"

#include "AppLock.h"

static const TCHAR szGlobalName[]		= TEXT("Local\\ThDbgLock");

HANDLE hGlobEvent = NULL;

bool  InstanceExists()
{
	HANDLE globEventCheck = OpenEvent(EVENT_ALL_ACCESS, TRUE, szGlobalName);
	if (globEventCheck)
	{
		CloseHandle(globEventCheck);
		return true;
	}
	return false;
};

bool IsLocked()
{
	return (hGlobEvent != NULL);

};

bool LockInit()
{
	hGlobEvent = CreateEvent(NULL, TRUE, FALSE, szGlobalName);	
	return (hGlobEvent != NULL);
};

bool LockDeinit()
{
	return (CloseHandle(hGlobEvent) == TRUE);
};
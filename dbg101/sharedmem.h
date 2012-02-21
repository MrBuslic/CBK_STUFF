#pragma once

#include "stdafx.h"
#include "MemMapProto.h"

extern MemMapClient* mclient;
extern bool bCleanRun;

void MemInit();
void MemDeInit();
void Ping();
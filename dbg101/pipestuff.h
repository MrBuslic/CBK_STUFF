#pragma once

#include "stdafx.h"

extern PipeClient* pclient;

bool PipeInit();
bool PipeDeinit();

bool PokeClient();
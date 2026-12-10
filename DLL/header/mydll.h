#pragma once
#include "pch.h"
#ifdef DLL_EXPORT
# define DLLEXPORT __declspec (dllexport)
#else
# define DLLIMPORT __declspec (dllimport)
DLLEXPORT void enterMsg(void);
DLLEXPORT void exitMsg(void);
#endif


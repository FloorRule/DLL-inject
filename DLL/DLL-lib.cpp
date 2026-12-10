// DLL-lib.cpp : Defines the exported functions for the DLL.
//

#include "pch.h"
#include "framework.h"
#include "DLL-lib.h"


// This is an example of an exported variable
DLLLIB_API int nDLLlib=0;

// This is an example of an exported function.
DLLLIB_API int fnDLLlib(void)
{
    return 0;
}

// This is the constructor of a class that has been exported.
CDLLlib::CDLLlib()
{
    return;
}

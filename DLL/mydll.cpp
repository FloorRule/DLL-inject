#include "pch.h"
#define DLL_EXPORT
#include "mydll.h"
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

DLLEXPORT void enterMsg() {
	MessageBoxA(NULL, "HELLO THERE!, How are you doing?", "From Me", NULL);
}
DLLEXPORT void exitMsg() {
	MessageBoxA(NULL, "BYE BYE!, See you soon:)", "From Me", NULL);
}
// Handle to DLL module
BOOL APIENTRY DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) // Reserved
{
	switch (ul_reason_for_call)
	{
	case DLL_PROCESS_ATTACH:
		// A process is loading the DLL.
		enterMsg();
		break;
	case DLL_THREAD_ATTACH:
		// A process is creating a new thread.
		break;
	case DLL_THREAD_DETACH:
		// A thread exits normally.
		break;
	case DLL_PROCESS_DETACH:
		// A process unloads the DLL.
		exitMsg();
		break;
	}
	return TRUE;
}
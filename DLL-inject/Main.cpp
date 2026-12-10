// Barak Gonen 2019
// Skeleton code - inject DLL to a running process

//#include "pch.h"
#include <windows.h> 
#include <tlhelp32.h> 
#include <shlwapi.h>
#include <conio.h> 
#include <stdio.h>
#include <iostream>
using namespace std;

//this func takes the name of a process and returns the process id
DWORD GetProcessId2(IN PCHAR szExeName)
{
	DWORD dwRet = 0;
	DWORD dwCount = 0;

	HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

	if (hSnapshot != INVALID_HANDLE_VALUE)
	{
		PROCESSENTRY32 pe = { 0 };
		pe.dwSize = sizeof(PROCESSENTRY32);

		BOOL bRet = Process32First(hSnapshot, &pe);

		while (bRet)
		{
			if (!strcmp(szExeName, (char*)pe.szExeFile))
			{
				dwCount++;
				dwRet = pe.th32ProcessID;
			}
			bRet = Process32Next(hSnapshot, &pe);
		}

		if (dwCount > 1)
			dwRet = 0xFFFFFFFF;

		CloseHandle(hSnapshot);
	}

	return dwRet;
}

int main()
{
	while(true)
	{
		char dll[MAX_PATH];

		DWORD err;

		// Get full path of DLL to inject
		DWORD pathLen = GetFullPathNameA("DLLLIB.dll", MAX_PATH, dll, NULL);

		// for Testing dll manuly
		//const char* dll_path = "";

		LPCSTR path = (LPCSTR)"Kernel32.dll";
		PCHAR notepadPath = (PCHAR)"notepad.exe";
		DWORD id = GetProcessId2(notepadPath);

		cout << "Waiting for notepad.exe to be opened..." << endl;
		while (id == 0)
		{
			id = GetProcessId2(notepadPath);
			Sleep(30);
		}
		cout << "notepad.exe found!" << endl;

		// Get LoadLibrary function address –
		// the address doesn't change at remote process
		cout << "Getting LoadLibrayA..." << endl;
		HMODULE moduleH = GetModuleHandleA("Kernel32.dll");
		PVOID addrLoadLibrary;
		if (moduleH != NULL)
		{
			addrLoadLibrary = (PVOID)GetProcAddress(moduleH, "LoadLibraryA");
			cout << "LoadLibrayA recived." << endl;
		}
		else
		{
			err = GetLastError();
			cout << "fail " << err << endl;
			return 0;
		}

		// Open remote process
		cout << "Opening remote process..." << endl;
		HANDLE proc = OpenProcess(PROCESS_ALL_ACCESS, FALSE, id);
		cout << "Remote process opened." << endl;

		// Get a pointer to memory location in remote process,
		// big enough to store A Full Path
		cout << "Allocating memory..." << endl;
		void* memAddr = VirtualAllocEx(proc, NULL, strlen(dll) + 1, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
		if (NULL == memAddr) {
			err = GetLastError();
			cout << "fail1 " << err << endl;
			return 0;
		}
		cout << "Memory allocated." << endl;

		// Write DLL name to remote process memory
		cout << "Writing DLL into allocated memory..." << endl;
		BOOL check = WriteProcessMemory(proc, memAddr, (LPVOID)dll, strlen(dll) + 1, NULL);
		if (check == 0) {
			err = GetLastError();
			cout << "fail2" << endl;
			return 0;
		}
		cout << "Writing done." << endl;

		// Open remote thread, while executing LoadLibrary
		// with parameter DLL name, will trigger DLLMain
		cout << "Opening remote thread with DLL..." << endl;
		HANDLE hRemote = CreateRemoteThread(proc, NULL, NULL, (LPTHREAD_START_ROUTINE)addrLoadLibrary, memAddr, NULL, NULL);
		if (NULL == hRemote) {
			err = GetLastError();
			cout << "fail3 " << err << endl;
			return 0;
		}
		cout << "operation completed. DLL injected!" << endl << endl;

		WaitForSingleObject(hRemote, INFINITE);
		CloseHandle(hRemote);
		CloseHandle(proc);
		
		while (id != 0)
		{
			id = GetProcessId2(notepadPath);
			Sleep(30);
		}
	}
	
	return 0;
}
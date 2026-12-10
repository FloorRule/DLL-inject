// The following ifdef block is the standard way of creating macros which make exporting
// from a DLL simpler. All files within this DLL are compiled with the DLLLIB_EXPORTS
// symbol defined on the command line. This symbol should not be defined on any project
// that uses this DLL. This way any other project whose source files include this file see
// DLLLIB_API functions as being imported from a DLL, whereas this DLL sees symbols
// defined with this macro as being exported.
#ifdef DLLLIB_EXPORTS
#define DLLLIB_API __declspec(dllexport)
#else
#define DLLLIB_API __declspec(dllimport)
#endif

// This class is exported from the dll
class DLLLIB_API CDLLlib {
public:
	CDLLlib(void);
	// TODO: add your methods here.
};

extern DLLLIB_API int nDLLlib;

DLLLIB_API int fnDLLlib(void);

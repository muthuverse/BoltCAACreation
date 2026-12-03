#ifdef  _WINDOWS_SOURCE
#ifdef  __TRAClassMod
#define ExportedByTRAClassMod     __declspec(dllexport)
#else
#define ExportedByTRAClassMod     __declspec(dllimport)
#endif
#else
#define ExportedByTRAClassMod
#endif

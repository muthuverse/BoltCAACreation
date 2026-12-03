#ifdef  _WINDOWS_SOURCE
#ifdef  __TRACommandMod
#define ExportedByTRACommandMod     __declspec(dllexport)
#else
#define ExportedByTRACommandMod     __declspec(dllimport)
#endif
#else
#define ExportedByTRACommandMod
#endif

#ifdef  _WINDOWS_SOURCE
#ifdef  __TRABatchMod
#define ExportedByTRABatchMod     __declspec(dllexport)
#else
#define ExportedByTRABatchMod     __declspec(dllimport)
#endif
#else
#define ExportedByTRABatchMod
#endif

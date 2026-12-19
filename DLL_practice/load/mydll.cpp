# include <Windows.h>
# include <stdio.h>
# define DLL_EXPORT
# include "mydll.h"

extern "C"
{
    DECLDIR void Share(){
        printf("I am an exported function ;)\n");
    }
    void Keep(){
        printf("I am not an exported function ;)\n");
    }
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpReserved) {
    switch (fdwReason)
    {
    case DLL_PROCESS_ATTACH:
        // A process is loading our dll :)
        Share();
        Keep();
        break;
    case DLL_THREAD_ATTACH:
        // A process is creating a new thread
        break;
    case DLL_THREAD_DETACH:
        // A thread exits normally
        break;
    case DLL_PROCESS_DETACH:
        // A process unloads the DLL.
        break;
    
    }
    return TRUE;
}

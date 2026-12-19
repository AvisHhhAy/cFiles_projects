# include <Windows.h>
# define DLL_EXPORT
# include "mydll.h"


extern "C"{
    DECLDIR VOID inject(){
        while(true)
            MessageBoxA(NULL, "You been hacked by Amit and Avish!!!", "Virus", MB_ICONERROR);
    }



BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpReserved) {
    switch (fdwReason)
    {
    case DLL_PROCESS_ATTACH:
        inject();
        break;
    default:
        break;
    }

    return TRUE;
}

}
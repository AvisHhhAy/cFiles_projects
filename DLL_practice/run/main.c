# include <Windows.h>
# include <stdio.h>
# include <stdlib.h>

# define DLL_ADDRESS "C:\\Users\\User\\Desktop\\os\\Practice_projects_in_c\\winapi_practice\\DLL_practice\\DllInjection\\CreateDll\\mydll.dll"

typedef void(*PFUNC)(void);

int main(int argc, char const *argv[])
{
    HMODULE hModule = LoadLibraryA(DLL_ADDRESS);
    if (hModule == NULL)
    {
        printf("Cant load the certain DLL.\n");
        return 1;
    }
    PFUNC pFuncShare = (PFUNC)GetProcAddress(hModule, "Share");
    if (pFuncShare != NULL)
    {
        (*pFuncShare)();  // pointer ->shareFunc "execute()""
    }else{
        printf("Cannot find function Share in DLL\n");
    }
    return 0;
}

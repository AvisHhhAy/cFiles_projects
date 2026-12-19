# include <stdio.h>
# include <Windows.h>
# include <stdbool.h>
# include <stdlib.h>
# include <string.h>
# define APP_PATH "sharedMemmory.exe"



void startProcess(LPSTARTUPINFO si, LPPROCESS_INFORMATION pi){
    CreateProcessA(
        NULL,
        APP_PATH,
        NULL,
        NULL,
        false,
        0,
        NULL,
        NULL,
        si,
        pi
    );
}


int main(int argc, char const *argv[])
{
    STARTUPINFO si1;
    PROCESS_INFORMATION pi1;
    ZeroMemory(&si1, sizeof(STARTUPINFO));
    si1.cb = sizeof(STARTUPINFO);
    ZeroMemory(&pi1, sizeof(STARTUPINFO));
    startProcess(&si1, &pi1);
    Sleep(5000);
   
    

    STARTUPINFO si2;
    PROCESS_INFORMATION pi2;
    ZeroMemory(&si2, sizeof(STARTUPINFO));
    si2.cb = sizeof(STARTUPINFO);
    ZeroMemory(&pi2, sizeof(STARTUPINFO));
    
    startProcess(&si2, &pi2);
    
    WaitForSingleObject(pi1.hProcess, INFINITE);
    Sleep(1000);
    WaitForSingleObject(pi2.hProcess, INFINITE);

    return 0;
}
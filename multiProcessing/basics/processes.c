# include <stdio.h>
# include <stdlib.h>
# include <Windows.h>
# include <string.h>
# include <stdbool.h>

# define APPLICTION_PATH "bin//executable.exe"
# define ARGUMENT "10"


void createNewProcess(){
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    CHAR applictionPath[] = APPLICTION_PATH; 
    CHAR argument[] = ARGUMENT;
    INT size = strlen(applictionPath) + strlen(argument) + 2;  
    PCHAR newStr = (PCHAR)malloc(size * sizeof(CHAR));
    snprintf(newStr, size, "%s %s", applictionPath, argument);
    
    CreateProcessA(
        NULL,
        newStr,
        NULL,
        NULL,
        false,
        0,
        NULL,
        NULL,
        &si,
        &pi
    );
    WaitForSingleObject(pi.hThread, INFINITE);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    free(newStr);
}

int main(int argc, char const *argv[])
{
    createNewProcess();
    return 0;
}

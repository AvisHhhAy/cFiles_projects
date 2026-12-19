# include <Windows.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <stdbool.h>
# include <time.h>

# define APPLICTION_PATH "SinglePhilosopher.exe"
# define STICK_LENGTH 6
# define NUMBER_OF_PHILOSOPHERS 5

int main(int argc, char const *argv[])
{
    INT commandSize = strlen(APPLICTION_PATH) + 3; 
    LPPROCESS_INFORMATION pis = (LPPROCESS_INFORMATION)malloc(sizeof(PROCESS_INFORMATION)*NUMBER_OF_PHILOSOPHERS);
    LPSTARTUPINFO sis = (LPSTARTUPINFO)malloc(sizeof(STARTUPINFO)*NUMBER_OF_PHILOSOPHERS);
    LPHANDLE sticks = (LPHANDLE)malloc(sizeof(HANDLE)*NUMBER_OF_PHILOSOPHERS);
    PCHAR* commands =  (PCHAR*)malloc(commandSize * NUMBER_OF_PHILOSOPHERS);
    for (INT i = 0; i < NUMBER_OF_PHILOSOPHERS; i++)
    {
        commands[i] = (PCHAR)malloc(commandSize);
    }

    for (INT i = 0; i < NUMBER_OF_PHILOSOPHERS; i++)
    {
        CHAR name[STICK_LENGTH + 2];
        snprintf(name, STICK_LENGTH + 2, "stick%d", i);
        sticks[i] = CreateMutex(NULL, FALSE, name);
    }


    for (INT i = 0; i < NUMBER_OF_PHILOSOPHERS; i++)
    {
        snprintf(commands[i], commandSize, "%s %d", APPLICTION_PATH, i);
        ZeroMemory(&sis[i], sizeof(STARTUPINFO));
        sis[i].cb = sizeof(STARTUPINFO);
        ZeroMemory(&pis[i], sizeof(PROCESS_INFORMATION));
        CreateProcessA(NULL, commands[i], NULL, NULL, FALSE, 0, NULL, NULL, &sis[i], &pis[i]);
    }
   

    clock_t start = clock();
    for (INT i = 0; i < NUMBER_OF_PHILOSOPHERS; i++)
    {
        WaitForSingleObject(pis[i].hProcess, INFINITE);
    }
    clock_t end = clock();
    printf("Took %lf", (((double)(end-start))/CLOCKS_PER_SEC));

    for (int i = 0; i < NUMBER_OF_PHILOSOPHERS; i++)
    {
        ReleaseMutex(sticks[i]);
        CloseHandle(pis[i].hProcess);
        CloseHandle(pis[i].hThread);
    }
    for (INT i = 0; i < NUMBER_OF_PHILOSOPHERS; i++)
    {
        free(commands[i]);
    }
    free(commands);
    free(pis);
    free(sis);
    free(sticks);
    return 0;
}

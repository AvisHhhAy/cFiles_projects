# include <stdio.h>
# include <stdlib.h>
# include <Windows.h>
# include <string.h>
# include <stdbool.h>

# define LOOP_SIZE 1000
# define NUMBER_OF_THREADS 4

typedef struct {
    INT i;
    INT id;
}Params;


DWORD WINAPI count(LPVOID lparam){
    Params* pParams = (Params*)lparam;
    for (pParams->i = 0; pParams->i < LOOP_SIZE; pParams->i++)
    {
        printf("Thread %d, var = %d\n", pParams->id, pParams->i);
    }
    free(pParams);
}

HANDLE createThread(INT id){
    Params* pParams = (Params*)malloc(sizeof(Params));
    pParams -> id = id;
    pParams -> i = 0;
    return CreateThread(
        NULL,
        0,
        count,
        (LPVOID*)pParams,
        0,
        NULL
    );
}
int main(int argc, char const *argv[])
{
    LPHANDLE handles = (LPHANDLE)malloc(NUMBER_OF_THREADS * sizeof(HANDLE));
    for (int i = 0; i < NUMBER_OF_THREADS; i++)
    {
        handles[i] = createThread(i);
    }
    
    WaitForMultipleObjects(NUMBER_OF_THREADS, handles, true, INFINITE);
    return 0;
}

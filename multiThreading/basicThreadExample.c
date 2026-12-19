# include <stdio.h>
# include <Windows.h>
# include <string.h>
# include <stdbool.h>

typedef struct TwoNums{
    INT num1;
    INT num2;
    INT totalSum;
}TwoNums;


DWORD WINAPI ThreadFunction(LPVOID lparam){
    TwoNums* twoNums = (TwoNums*)lparam;
    twoNums->totalSum = twoNums->num1 + twoNums->num2;
} 

int main(int argc, char const *argv[])
{
    TwoNums* twoNums = (TwoNums*)malloc(sizeof(TwoNums));
    twoNums -> num1 = 10;
    twoNums -> num2 = 5;
    twoNums -> totalSum = 0;

    HANDLE threadHandle = CreateThread(
        NULL,
        0,
        ThreadFunction,
        (LPVOID*)twoNums,
        0,
        NULL
    );
    WaitForSingleObject(threadHandle, INFINITE);
    if (threadHandle == INVALID_HANDLE_VALUE)
    {
        printf("Cannot open a new thread sorry :(");
        free(twoNums);
        return 1;
    }
    
    printf("The sum is: %d\n", twoNums->totalSum);
    free(twoNums);
    return 0;
}


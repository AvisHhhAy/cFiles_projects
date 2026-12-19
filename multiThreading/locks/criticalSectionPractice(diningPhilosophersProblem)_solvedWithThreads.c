# include <stdio.h>
# include <stdlib.h>
# include <Windows.h>
# include <string.h>
# include <stdbool.h>
# include <time.h>

# define NUMBER_OF_PHILOSOPHERS 5
# define NUMBER_OF_STICKS 5
# define TIMES_TO_EAT 1000000


LPCRITICAL_SECTION sticks; 
LPINT philosophers; 



BOOL CanEat(INT id, INT nextId){
    if (TryEnterCriticalSection(&sticks[id]))
    {
        if (TryEnterCriticalSection(&sticks[nextId]))
            return true;
        else{
            LeaveCriticalSection(&sticks[id]);
            return false;
        }
    }
    return false;
}

void eat(LPINT food, INT id, INT nextId){
    if (CanEat(id, nextId)){
        (*food)--;
        // printf("philosopher numer %d is eating, remaining: %d\n", id, (*food));
        LeaveCriticalSection(&sticks[id]);
        LeaveCriticalSection(&sticks[nextId]);
    }
}


DWORD WINAPI ThreadFunction(LPVOID lparam){
    LPINT pId = (LPINT)lparam;
    INT id = *pId;
    LPINT pFood = &(philosophers[id]); 
    
    INT nextId = id + 1;
    if (nextId > NUMBER_OF_PHILOSOPHERS -1)
        nextId = 0;
    
    while ((*pFood)>0)
        eat(pFood, id, nextId);
    // printf("philosopher number %d finished\n", id);
    free(pId);
    return 0; // important avish!!!!
}

HANDLE CreateNewThread(INT id){
    LPINT pId = (LPINT)malloc(sizeof(INT));
    (*pId) = id;
    return CreateThread(
        NULL, 
        0,
        ThreadFunction,
        (LPVOID)pId,
        0,
        NULL
    );
}



int main(int argc, char const *argv[])
{
    sticks = (LPCRITICAL_SECTION)malloc(sizeof(CRITICAL_SECTION) * NUMBER_OF_STICKS);
    philosophers = (LPINT)malloc(sizeof(int) * NUMBER_OF_PHILOSOPHERS);
    LPHANDLE handles = (LPHANDLE)malloc(sizeof(HANDLE)*NUMBER_OF_PHILOSOPHERS);

    for (INT i = 0; i < NUMBER_OF_STICKS; i++)
        InitializeCriticalSection(&sticks[i]);
    
    
    for (int i = 0; i < NUMBER_OF_PHILOSOPHERS; i++){
        philosophers[i] = TIMES_TO_EAT;
        handles[i] = CreateNewThread(i);
    }    
    clock_t start = clock();
    WaitForMultipleObjects(NUMBER_OF_PHILOSOPHERS, handles, TRUE, INFINITE);
    clock_t end = clock();
    printf("Took %lf", (((double)(end-start))/CLOCKS_PER_SEC));

    for (INT i = 0; i < NUMBER_OF_PHILOSOPHERS; i++)
        CloseHandle(handles[i]);

    for (INT i = 0; i < NUMBER_OF_STICKS; i++)
        DeleteCriticalSection(&sticks[i]);
    free(sticks);
    free(philosophers);
    free(handles);
    return 0;
}


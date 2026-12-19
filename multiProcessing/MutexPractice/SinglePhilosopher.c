# include <Windows.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <stdbool.h>

# define FOOD 1000000
# define NUMBER_OF_PHILOSOPHERS 5

bool IsTimeToEat(HANDLE handleToMutex1, HANDLE handleToMutex2){
    DWORD resulet = WaitForSingleObject(handleToMutex1, 0);
    if (resulet == WAIT_OBJECT_0)
    {
        resulet = WaitForSingleObject(handleToMutex2, 0);
        if (resulet == WAIT_OBJECT_0)
        {
            return TRUE;
        }else{
            ReleaseMutex(handleToMutex1);
        }
    }
    return FALSE;
}



void eat(LPINT food, HANDLE handleToMutex1, HANDLE handleToMutex2, INT id){
    if (IsTimeToEat(handleToMutex1, handleToMutex2))
    {
        printf("Philosopher number %d is eating, remaining: %d\n", id, (*food));
        (*food)--;
        ReleaseMutex(handleToMutex1);
        ReleaseMutex(handleToMutex2);
    }
}

int main(int argc, char const *argv[])
{
    if (argc - 1 != 1)
    {
        printf("Problem with the number of parameters!!!\n");
        return 0;
    }

    INT id = atoi(argv[1]);
    INT nextId = id +1;
    if (nextId-1>NUMBER_OF_PHILOSOPHERS)
        nextId = 0;
    
    INT size = sizeof(CHAR) * (strlen("stick") + 1 + 1);
    PCHAR mutexName1 = (PCHAR)malloc(size);
    PCHAR mutexName2 = (PCHAR)malloc(size);

    snprintf(mutexName1, size, "stick%d", id);
    snprintf(mutexName2, size, "stick%d", nextId);
    
    HANDLE handleToMutex1 = CreateMutexA(NULL, FALSE, mutexName1);
    HANDLE handleToMutex2 = CreateMutexA(NULL, FALSE, mutexName2);
    
    INT food = FOOD;
    LPINT pFood = &food;

    while (food > 0)
    {
        eat(pFood, handleToMutex1, handleToMutex2, id);
    }
    // printf("Philosopher number %d is done eating\n", id);

    free(mutexName1);
    free(mutexName2);
    ReleaseMutex(handleToMutex1);
    ReleaseMutex(handleToMutex2);
    CloseHandle(handleToMutex1);
    CloseHandle(handleToMutex2);
    return 1;
}

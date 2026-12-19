# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <Windows.h>
# include <stdbool.h>

# define PATH "gibrish.bin"
# define TAV 'A'


HANDLE OpenTextFile(){
    return CreateFileA(PATH, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
}


void count(LPCSTR str, LPDWORD pCounter, size_t size){
    size_t counterTemp = 0;
    for (int i = 0; i < size; i++)
    {
        if (str[i] == TAV)
        {
            counterTemp++;
        }
    }
    (*pCounter) = counterTemp;
}

int main(int argc, char const *argv[])
{
    HANDLE fileHandle = OpenTextFile();
    size_t size = GetFileSize(fileHandle, NULL);
    LPCSTR str = (LPCSTR)malloc(size);
    ReadFile(fileHandle, (LPVOID)str, size, NULL, NULL);
    DWORD counter = 0;
    LPDWORD pCounter = &counter;
    count(str, pCounter, size);
    printf("The number of appearances of A is %d", (counter));
    free((LPVOID)str);
    CloseHandle(fileHandle);
    return 0;
}

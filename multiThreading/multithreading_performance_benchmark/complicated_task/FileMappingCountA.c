# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <stdbool.h>
# include <Windows.h>
# include <time.h>

# define PATH "gibrish.bin"
# define TAV 'A'
# define BUFFER_SIZE_MAP 65536

HANDLE OpenTxtFile(){
    return CreateFileA(PATH, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
}

HANDLE CreateMemmoryMapping(HANDLE fileHandle){
    return CreateFileMapping(fileHandle, NULL, PAGE_READONLY, 0, 0, "MemmoryMappingAmitAndAvish");
}

LPSTR GetBuffer(INT blockNumber, HANDLE mappingHandle, INT currentBlockSize) {
    return (LPSTR)MapViewOfFile(mappingHandle, FILE_MAP_READ, 0, blockNumber * BUFFER_SIZE_MAP, currentBlockSize);
}

void Count(PINT pCounter, LPSTR str, INT currentBlockSize){
    for (int i = 0; i <currentBlockSize; i++)
    {
        if (str[i] == TAV)
            (*pCounter)++;
    }
}


int main(int argc, char const *argv[])
{
    HANDLE fileHandle = OpenTxtFile();
    size_t size = GetFileSize(fileHandle, NULL);
    HANDLE mappingHandle = CreateMemmoryMapping(fileHandle);
    INT blockNumber = 0;
    LPSTR str;
    INT counter = 0;
    PINT pCounter = &counter;
    INT remainingSize = size;
    while (remainingSize > 0)
    {
        int currentBlockSize = (remainingSize < BUFFER_SIZE_MAP)? remainingSize : BUFFER_SIZE_MAP; 
        str = GetBuffer(blockNumber, mappingHandle, currentBlockSize);
        Count(pCounter, str, currentBlockSize);
        blockNumber++;
        remainingSize -= currentBlockSize;
        UnmapViewOfFile((LPVOID)str);
    }

    printf("The number of appearances of A is %d\n", (*pCounter));

    CloseHandle(mappingHandle);    
    CloseHandle(fileHandle);

    return 0;
}

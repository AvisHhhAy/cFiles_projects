# include <stdio.h>
# include <Windows.h>


int main(){
    LPCSTR fileName = "test.py";
    HANDLE fileHandle = CreateFileA(
        fileName,
        GENERIC_WRITE | GENERIC_READ,
        0,
        NULL,
        CREATE_NEW,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );
    if (fileHandle == INVALID_HANDLE_VALUE)
    {
        printf("Failed to create a new file. Error %lu\n", GetLastError());
        return 1;
    }
    LPCVOID data = "print('Hello world!!!')";
    DWORD dataLength = strlen((LPCSTR)data);
    WriteFile(
        fileHandle,
        data,
        dataLength,
        NULL,
        NULL
    );
    CloseHandle(fileHandle);
}


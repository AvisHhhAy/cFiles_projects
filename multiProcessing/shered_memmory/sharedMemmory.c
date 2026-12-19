# include <stdio.h>
# include <stdlib.h>
# include <stdbool.h>
# include <string.h>
# include <windows.h>

# define APP_PATH "gibrish.bin"
# define MEMMORY_MAPPING_NAME "AvishAndAmitFileFIN"
# define BLOCK_OF_MEMMORY 65536
# define TAV '*'

BOOL IsFirstProcess(){
    return (OpenFileMappingA(FILE_MAP_ALL_ACCESS,FALSE,MEMMORY_MAPPING_NAME) == NULL);
}

HANDLE OpenBinFile(){
    return(CreateFileA(APP_PATH,GENERIC_ALL,0,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL));
}

HANDLE CreateOurSheredMemmory(HANDLE fileHandle){
    return CreateFileMappingA(fileHandle,NULL,PAGE_READWRITE,0,0,MEMMORY_MAPPING_NAME);
}
void writeToSharedMemmory(HANDLE MappingHandle) {
    LPSTR str = MapViewOfFile(MappingHandle,FILE_MAP_WRITE,0,0,BLOCK_OF_MEMMORY);
    str[0] = TAV;
    UnmapViewOfFile((LPVOID)str);


}
int main(int argc, char const *argv[])
{   
    if(IsFirstProcess()){
    printf("first\n");
    HANDLE file = OpenBinFile();
    HANDLE mapedFile = CreateOurSheredMemmory(file);
    Sleep(5000);
    CloseHandle(file);
    CloseHandle(mapedFile);
    

    }
    else{
        printf("second\n");
        HANDLE mapedFile = OpenFileMappingA(FILE_MAP_ALL_ACCESS,FALSE,MEMMORY_MAPPING_NAME);
        writeToSharedMemmory(mapedFile);
        Sleep(10);
        CloseHandle(mapedFile);

    }

    

   
    return 0;
}



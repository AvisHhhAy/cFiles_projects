#include "File_io.h"


size_t FILE_SIZE = 1024;

STATUS_e write_File(char *buffer, const char *fileName)
{
    if (!buffer)
    {
        printf("nothing to write..");
        return ERROR_NULL_POINTER_EXCEPTION;
    }
    FILE *file = NULL;

    if (fopen_s(&file, fileName, "w") != STATUS_SUCCESS)
    {
        printf("file not found");
        return ERROR_FILE_NOT_FOUND;
    }

    size_t bufferSize = (strlen(buffer)) * sizeof(char);
    printf("buffer length: %d , contains: %s\n", bufferSize, buffer);
    if (fwrite(buffer, sizeof(char), bufferSize, file) != bufferSize)
    {
        fclose(file);
        return ERROR_INTERNAL_ERROR;
    }

    fclose(file);
    return STATUS_SUCCESS;
}

STATUS_e read_File(char **buffer, const char *fileName)
{

    if (buffer == NULL)
    {
        return ERROR_NULL_POINTER_EXCEPTION;
    }
    FILE *pFile = NULL;
    if (fopen_s(&pFile, fileName, "rb") != STATUS_SUCCESS || pFile == NULL)
    {
        printf("file not found");
        return ERROR_FILE_NOT_FOUND;
    }

    (void)fseek(pFile, 0, SEEK_END);
    FILE_SIZE = ftell(pFile);
    if (FILE_SIZE == -1L)
    {
        fclose(pFile);
        return ERROR_INTERNAL_ERROR;
    }
    printf("fileSize : %d \n", (int)FILE_SIZE);
    (void)fseek(pFile, 0, SEEK_SET);
    char *temp = (char *)malloc(sizeof(char) * (FILE_SIZE + 1));
    if (temp == NULL)
    {
        fclose(pFile);
        printf("got stuck\n");
        return ERROR_MEMORY_ALLOCATION_FAILED;
    }

    *buffer = temp;
    size_t read_size = fread(*buffer, sizeof(char), FILE_SIZE, pFile);
    printf("readsize : %d\n", (int)read_size);
    if (read_size != (size_t)FILE_SIZE)
    {
        fclose(pFile);
        printf("found it readsize = %d, filesize = %d\n", (int)read_size, (int)FILE_SIZE);
        return ERROR_INTERNAL_ERROR;
    }

    (*buffer)[FILE_SIZE] = '\0';
    printf("in readfunc : %s\n", *buffer);
    fclose(pFile);
    return STATUS_SUCCESS;
}

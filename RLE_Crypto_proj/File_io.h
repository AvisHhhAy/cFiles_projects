#ifndef __FILEIO__H
#define __FILEIO__H
#define FILE_NAME "textToCrypt.txt"


#include "common.h"


extern size_t FILE_SIZE; 

STATUS_e read_File(char** buffer, const char* fileName);

STATUS_e write_File(char* buffer, const char* fileName);

#endif
#include<stdio.h>
#include "File_io.h"
#include"rle_list.h"
 


int main(){
    // printf("letsstart..\n");
    // char* buffer = (char*)malloc(100);
    // scanf("%s",buffer);
    // buffer[(int)strlen((const char*)buffer)] = '\0';
    
    // (void)write_File(buffer,FILE_NAME);
    // free(buffer);
   
    char* buf = NULL;
    int code = read_File(&buf,FILE_NAME);
    if(code != STATUS_SUCCESS){
        printf("failed to read with code : %d",code);
    }
    printf("read part successful\n");
    RLENode* temp = NULL;
    STATUS_e codeList = compress_string(&temp,(const char*)buf) ;
    if(codeList != STATUS_SUCCESS){
        printf("couldnt compress file\n");
        return code;
    }
    printList(temp);
    encrypt_List(temp);
    decrypt_List(temp);
    printf("decompress returned : %d \n",decompress_list(temp,&buf));
    printf("buffer: ------------> %s \n", buf);
    write_File(buf,FILE_NAME);
    
    free(buf);
    free_list(&temp);
    return STATUS_SUCCESS;

    


    
}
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
    decompress_list(temp,&buf);
    write_File(buf,FILE_NAME);
    
    free(buf);
    free_list(&temp);
    // RLENode* test = NULL;
    // int status = createNode(&test,'a',10);
    // if(status != STATUS_SUCCESS){
    //     printf("bye\n");
    //     return status;
    // }
    // status = append_node(test,'b',20);
    // if (status != STATUS_SUCCESS){
    //     return status;
    // }

   
    // printList(test);
    // printf("i did good\n");
    
    // free_list(&test);
   
    

    
    



    return STATUS_SUCCESS;

    


    
}
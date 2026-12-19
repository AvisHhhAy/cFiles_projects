#include "rle_list.h"


STATUS_e createNode(RLENode** head,char ch, unsigned char freq){
    if (!head){
        return ERROR_INVALID_INPUT;
    }
    RLENode* temp = (RLENode*)malloc(sizeof(RLENode));
    if (temp == NULL){
        return ERROR_MEMORY_ALLOCATION_FAILED;
    }
    temp->character = ch;
    temp->freq = freq;
    temp->next = NULL;
    (*head) = temp;
    return STATUS_SUCCESS;

}

STATUS_e append_node(RLENode* tail, char ch, unsigned char freq){
    if (!tail){
        return ERROR_INVALID_INPUT;
    }
    RLENode* temp = (RLENode*)malloc(sizeof(RLENode));
    if (temp == NULL){
        return ERROR_MEMORY_ALLOCATION_FAILED;
    }
    temp->character = ch;
    temp->freq = freq;
    tail->next = temp;
    temp->next = NULL;
    return STATUS_SUCCESS;
    
}

STATUS_e free_list(RLENode** head){
    RLENode* temp;
    while(*head != NULL){
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
    *head = NULL;
    return STATUS_SUCCESS;
}

STATUS_e encrypt_List(RLENode* head){
    if (head == NULL){
        return ERROR_NULL_POINTER_EXCEPTION;
    }
    RLENode* temp = head;
    STATUS_e status;
    while(temp != NULL){
        status = encrypt_byte(temp->character,CRYPTO_KEY,&temp->character);
        if (status != STATUS_SUCCESS){
            return status;
        }
        temp = temp->next;
    }
    return STATUS_SUCCESS;
}

STATUS_e decrypt_List(RLENode* head){
    if (head == NULL){
        return ERROR_NULL_POINTER_EXCEPTION;
    }
    RLENode* temp = head;
    STATUS_e status;
    while(temp != NULL){
        status = decrypt_byte(temp->character,CRYPTO_KEY,&temp->character);
        if (status != STATUS_SUCCESS){
            return status;
        }
        temp = temp->next;
    }
    return STATUS_SUCCESS;
}

STATUS_e compress_string(RLENode** head ,const char* input_str){
    if(input_str == NULL || head == NULL || input_str[0] == '\0'){
        return ERROR_INVALID_PARAMETERS;
    }
    char tav = input_str[0]; 
    STATUS_e status = createNode(head,tav,1);
    if(status != STATUS_SUCCESS){
        return status;
    }
    RLENode* temp = *head;
    size_t len = strlen(input_str);
    for(size_t i = 1; i < len; i++){
        if(tav == input_str[i]){
           temp->freq++;
        }
        else{
            tav = input_str[i];
            if((status = append_node(temp,tav,1)) != STATUS_SUCCESS){
                free_list(head);
                *head = NULL;
                return status;
            }
            temp = temp->next;


        }
    }
    return STATUS_SUCCESS;


}
STATUS_e decompress_list(RLENode* head , char** res){
    if (!head || !res){
        return ERROR_INVALID_PARAMETERS;
    }
    
    char* temp = (char*)malloc(FILE_SIZE);
    if(!temp){
        return ERROR_MEMORY_ALLOCATION_FAILED;
    }
    *res = temp;
    size_t index = 0;
    while(head){
        for(size_t i = 0; i<(size_t)head->freq;i++){
            if(index > FILE_SIZE -1 ){
                printf("in compress_string : -> fileSize eq -> %d\n", FILE_SIZE);
                free(temp);
                *res = NULL;
                return ERROR_BUFFER_OVERFLOW;
            }
            temp[index] = head->character;
            index++;
        }
        
        head = head->next;
    }
    temp[index] = '\0';
    return STATUS_SUCCESS;
}

STATUS_e printList(RLENode* head){
    if (!head){
        return ERROR_NULL_POINTER_EXCEPTION;
    }
    while(head != NULL){

        size_t freq = head->freq;
        for(size_t i = 0 ; i<freq ; i++){
            char tav = head->character;
            printf("%c",tav);
        }
        head = head->next;
       
    }
    printf("\n");
    
    return STATUS_SUCCESS;
}



//todo : figure away to work with a fixed size when reading/writing to file and working with the d/commpressing the list maybe ךהתייעץ עם המרצה לC



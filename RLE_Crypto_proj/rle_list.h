#ifndef __RLE_LIST_H__
#define __RLE_LIST_H__

#include "common.h"
#include "File_io.h"
#include "crypto.h"




typedef struct RLENode{
    char character;
    unsigned char freq;
    struct RLENode* next;
    
}RLENode;

STATUS_e createNode(RLENode** head,char ch, unsigned char freq);
STATUS_e append_node(RLENode* tail, char ch, unsigned char freq);
STATUS_e free_list(RLENode** head);
STATUS_e printList(RLENode* head);
STATUS_e encrypt_List(RLENode* head);
STATUS_e decrypt_List(RLENode* head);
STATUS_e compress_string(RLENode** head ,const char* input_str);
STATUS_e decompress_list(RLENode* head , char** res);

   





#endif 
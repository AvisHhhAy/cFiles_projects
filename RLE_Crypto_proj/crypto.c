#include "crypto.h"


STATUS_e swap_nibbles(unsigned char data, unsigned char* out_data){
    if(!out_data){
        return ERROR_NULL_POINTER_EXCEPTION;
    }
    *out_data =  ((data & 0x0f) << 4) | ((data & 0xf0) >> 4);
    return STATUS_SUCCESS;

}

STATUS_e encrypt_byte(char data, unsigned char key, char* out_cipher){
    if (!out_cipher){
        return ERROR_NULL_POINTER_EXCEPTION;
    }
    unsigned char swapped = '\0';
    (void)swap_nibbles((unsigned char)data,&swapped);
    *out_cipher = swapped ^ key;
    return STATUS_SUCCESS;

}

STATUS_e decrypt_byte(char cipherData, unsigned char key, char* out_plain){
    if(!out_plain){
    return ERROR_NULL_POINTER_EXCEPTION ;
}
    unsigned char swapped = cipherData ^ key;
    (void)swap_nibbles(swapped,out_plain);
    return STATUS_SUCCESS;

    
}


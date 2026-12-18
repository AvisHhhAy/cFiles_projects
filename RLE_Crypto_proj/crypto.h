#ifndef CRYPTO_H
#define CRYPTO_H

#include "common.h"

#define CRYPTO_KEY 0x5A

STATUS_e swap_nibbles(unsigned char data, unsigned char* out_data);

STATUS_e encrypt_byte(char data, unsigned char key, char* out_cipher);

STATUS_e decrypt_byte(char cipher_data, unsigned char key, char* out_plain);

#endif // CRYPTO_H

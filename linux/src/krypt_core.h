#ifndef KRYPT_CORE_H
#define KRYPT_CORE_H

#include <stdint.h>
#include <stddef.h>

#define KEY_SIZE_BYTES 67108864
#define BLOAT_SIZE 104857600

void show_credits(void);
int generate_master_key(const char *path);
int run_encryption(const char *in, const char *out, const char *key_path, const char *pass);
int run_decryption(const char *in, const char *out, const char *key_path, const char *pass);

// Shared Shuffler Logic
unsigned long hash_pass(const char *str);
void shuffle_key(uint8_t *map, const char *pass);

#endif

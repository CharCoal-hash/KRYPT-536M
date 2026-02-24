#include "krypt_core.h"
#include <windows.h>
#include <bcrypt.h>
#include <stdio.h>
#include <stdlib.h>

#pragma comment(lib, "bcrypt.lib")

unsigned long hash_pass(const char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++)) hash = ((hash << 5) + hash) + c;
    return hash;
}

void shuffle_key(uint8_t *map, const char *pass) {
    srand(hash_pass(pass));
    for (size_t i = KEY_SIZE_BYTES - 1; i > 0; i--) {
        size_t j = rand() % (i + 1);
        uint8_t tmp = map[i];
        map[i] = map[j];
        map[j] = tmp;
    }
}

int generate_master_key(const char *path) {
    FILE *fkey = fopen(path, "wb");
    if (!fkey) return -1;

    uint8_t buffer[8192];
    size_t total = 0;
    while (total < KEY_SIZE_BYTES) {
        BCryptGenRandom(NULL, buffer, sizeof(buffer), BCRYPT_USE_SYSTEM_PREFERRED_RNG);
        fwrite(buffer, 1, sizeof(buffer), fkey);
        total += sizeof(buffer);
    }
    fclose(fkey);
    return 0;
}

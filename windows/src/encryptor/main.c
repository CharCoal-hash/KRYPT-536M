#include "../krypt_core.h"
#include <windows.h>
#include <bcrypt.h>
#include <stdio.h>

int run_encryption(const char *in, const char *out, const char *key_path, const char *pass) {
    HANDLE hFile = CreateFileA(key_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE) return -1;

    HANDLE hMap = CreateFileMappingA(hFile, NULL, PAGE_WRITECOPY, 0, 0, NULL);
    uint8_t *key_map = (uint8_t*)MapViewOfFile(hMap, FILE_MAP_COPY, 0, 0, KEY_SIZE_BYTES);

    printf("🎲 Shuffling key with Windows entropy...\n");
    shuffle_key(key_map, pass);

    FILE *fin = fopen(in, "rb");
    FILE *fout = fopen(out, "wb");
    uint8_t buffer[65536];
    size_t bytes_read, total = 0;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), fin)) > 0) {
        for (size_t i = 0; i < bytes_read; i++) {
            buffer[i] ^= key_map[(total + i) % KEY_SIZE_BYTES];
        }
        fwrite(buffer, 1, bytes_read, fout);
        total += bytes_read;
    }

    for (size_t i = 0; i < BLOAT_SIZE / sizeof(buffer); i++) {
        BCryptGenRandom(NULL, buffer, sizeof(buffer), BCRYPT_USE_SYSTEM_PREFERRED_RNG);
        fwrite(buffer, 1, sizeof(buffer), fout);
    }

    UnmapViewOfFile(key_map);
    CloseHandle(hMap); CloseHandle(hFile);
    fclose(fin); fclose(fout);
    return 0;
}

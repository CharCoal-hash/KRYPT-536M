#include "../krypt_core.h"
#include <windows.h>
#include <stdio.h>

int run_decryption(const char *in, const char *out, const char *key_path, const char *pass) {
    WIN32_FILE_ATTRIBUTE_DATA fad;
    if (!GetFileAttributesExA(in, GetFileExInfoStandard, &fad)) return -1;
    long long original_size = ((long long)fad.nFileSizeHigh << 32 | fad.nFileSizeLow) - BLOAT_SIZE;

    HANDLE hFile = CreateFileA(key_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    HANDLE hMap = CreateFileMappingA(hFile, NULL, PAGE_WRITECOPY, 0, 0, NULL);
    uint8_t *key_map = (uint8_t*)MapViewOfFile(hMap, FILE_MAP_COPY, 0, 0, KEY_SIZE_BYTES);

    shuffle_key(key_map, pass);

    FILE *fin = fopen(in, "rb");
    FILE *fout = fopen(out, "wb");
    uint8_t buffer[65536];
    long long total = 0;

    while (total < original_size) {
        size_t to_read = (original_size - total < sizeof(buffer)) ? (size_t)(original_size - total) : sizeof(buffer);
        size_t bytes = fread(buffer, 1, to_read, fin);
        if (bytes <= 0) break;
        for (size_t i = 0; i < bytes; i++) {
            buffer[i] ^= key_map[(total + i) % KEY_SIZE_BYTES];
        }
        fwrite(buffer, 1, bytes, fout);
        total += bytes;
    }

    UnmapViewOfFile(key_map);
    CloseHandle(hMap); CloseHandle(hFile);
    fclose(fin); fclose(fout);
    return 0;
}

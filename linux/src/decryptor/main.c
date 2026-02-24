#include "../krypt_core.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

int run_decryption(const char *in, const char *out, const char *key_path, const char *pass) {
    struct stat st;
    if (stat(in, &st) != 0) return -1;
    long long original_size = st.st_size - BLOAT_SIZE;
    if (original_size < 0) return -2;

    int fd_key = open(key_path, O_RDONLY);
    if (fd_key < 0) return -1;

    uint8_t *key_map = mmap(NULL, KEY_SIZE_BYTES, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd_key, 0);
    if (key_map == MAP_FAILED) { close(fd_key); return -1; }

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

    munmap(key_map, KEY_SIZE_BYTES);
    fclose(fin); fclose(fout); close(fd_key);
    return 0;
}

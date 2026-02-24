#include "../krypt_core.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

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
    int fd_rand = open("/dev/urandom", O_RDONLY);
    if (fd_rand < 0) return -1;
    FILE *fkey = fopen(path, "wb");
    if (!fkey) { close(fd_rand); return -1; }

    uint8_t buffer[8192];
    size_t total = 0;
    while (total < KEY_SIZE_BYTES) {
        read(fd_rand, buffer, sizeof(buffer));
        fwrite(buffer, 1, sizeof(buffer), fkey);
        total += sizeof(buffer);
    }
    fclose(fkey); close(fd_rand);
    return 0;
}

int run_encryption(const char *in, const char *out, const char *key_path, const char *pass) {
    int fd_key = open(key_path, O_RDONLY);
    if (fd_key < 0) return -1;

    uint8_t *key_map = mmap(NULL, KEY_SIZE_BYTES, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd_key, 0);
    if (key_map == MAP_FAILED) { close(fd_key); return -1; }

    printf("🎲 Shuffling key with password entropy...\n");
    shuffle_key(key_map, pass);

    FILE *fin = fopen(in, "rb");
    FILE *fout = fopen(out, "wb");
    if (!fin || !fout) return -1;

    uint8_t buffer[65536];
    size_t bytes_read, total = 0;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), fin)) > 0) {
        for (size_t i = 0; i < bytes_read; i++) {
            buffer[i] ^= key_map[(total + i) % KEY_SIZE_BYTES];
        }
        fwrite(buffer, 1, bytes_read, fout);
        total += bytes_read;
    }

    int fd_rand = open("/dev/urandom", O_RDONLY);
    for (size_t i = 0; i < BLOAT_SIZE / sizeof(buffer); i++) {
        read(fd_rand, buffer, sizeof(buffer));
        fwrite(buffer, 1, sizeof(buffer), fout);
    }

    munmap(key_map, KEY_SIZE_BYTES);
    fclose(fin); fclose(fout); close(fd_key); close(fd_rand);
    return 0;
}

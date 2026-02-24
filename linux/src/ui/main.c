#include <stdio.h>
#include <string.h>
#include "../krypt_core.h"

int main(int argc, char **argv) {
    show_credits();

    if (argc < 2) {
        printf("\033[1;33mUsage:\033[0m\n");
        printf("  ./krypt_wizard genkey\n");
        printf("  ./krypt_wizard enc <file> <key> <pass>\n");
        printf("  ./krypt_wizard dec <file.krypt> <key> <pass>\n\n");
        return 0;
    }

    if (strcmp(argv[1], "genkey") == 0) {
        printf("Generating Krypt Key (64 MiB)...\n");
        if (generate_master_key("master.key") == 0)
            printf("master.key created.\n");
        else
            printf("Error generating key.\n");
    }
    else if (strcmp(argv[1], "enc") == 0 && argc == 5) {
        printf("Encrypting %s...\n", argv[2]);
        if (run_encryption(argv[2], "vault.krypt", argv[3], argv[4]) == 0)
            printf("Success: vault.krypt created.\n");
        else
            printf("Encryption failed.\n");
    }
    else if (strcmp(argv[1], "dec") == 0 && argc == 5) {
        printf("Decrypting %s...\n", argv[2]);
        if (run_decryption(argv[2], "restored_data", argv[3], argv[4]) == 0)
            printf("Success: Data restored to 'restored_data'.\n");
        else
            printf("Decryption failed. Wrong password or key\n");
    }

    return 0;
}

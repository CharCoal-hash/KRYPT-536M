#include <stdio.h>
#include <string.h>
#include "../krypt_core.h"
#include "krypt_ui.h"

int main(int argc, char **argv) {
    // 1. CLI Mode (Arguments provided)
    if (argc >= 2) {
        if (strcmp(argv[1], "genkey") == 0) generate_master_key("master.key");
        else if (strcmp(argv[1], "enc") == 0 && argc == 5) run_encryption(argv[2], "vault.krypt", argv[3], argv[4]);
        else if (strcmp(argv[1], "dec") == 0 && argc == 5) run_decryption(argv[2], "restored_data", argv[3], argv[4]);
        else printf("Usage: krypt_wizard.exe <genkey|enc|dec> [args]\n");

        return 0;
    }

    // 2. Interactive Mode (No arguments)
    // This function now contains your interactive loop
    show_credits();

    return 0;
}

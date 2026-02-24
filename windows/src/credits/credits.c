#include <stdio.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <direct.h>
#include <conio.h>  // Required for real-time key detection (_getch)
#include "../ui/krypt_ui.h"
#include "../krypt_core.h"

// --- NEW: Internal Interactive Nano Editor ---
void krypt_nano(const char* filename) {
    char buffer[8192] = {0}; // 8KB text buffer
    int pos = 0;
    char c;

    printf("\033[H\033[2J"); // Clear screen
    printf("\033[1;33m--- KRYPT INTERACTIVE EDITOR | FILE: %s ---\033[0m\n", filename);
    printf("\033[1;30mCommands: [ESC] then ':wq' to Save/Exit | [ESC] then ':q' to Discard\033[0m\n");
    printf("----------------------------------------------------------------------\n");

    while (1) {
        c = _getch();

        if (c == 27) { // ESC key pressed: Enter Command Mode
            printf("\n\033[1;33mEDITOR COMMAND: \033[0m");
            char cmd[10];
            scanf("%s", cmd);
            getchar(); // Consume trailing newline

            if (strcmp(cmd, ":wq") == 0) {
                FILE* f = fopen(filename, "w");
                if (f) {
                    fprintf(f, "%s", buffer);
                    fclose(f);
                    printf("\033[1;32m[+] Changes committed to %s\033[0m\n", filename);
                }
                break;
            } else if (strcmp(cmd, ":q") == 0) {
                printf("\033[1;31m[!] Discarding changes...\033[0m\n");
                break;
            } else {
                printf("\033[1;31mUnknown command.\033[0m Continuing edit...\n");
            }
        } else if (c == 8) { // Backspace
            if (pos > 0) {
                pos--;
                buffer[pos] = '\0';
                printf("\b \b");
            }
        } else if (c == 13) { // Enter Key
            if (pos < 8191) {
                buffer[pos++] = '\n';
                printf("\n");
            }
        } else { // Regular character input
            if (pos < 8191) {
                buffer[pos++] = c;
                printf("%c", c);
            }
        }
    }
    Sleep(800);
    printf("\033[H\033[2J"); // Clear after exit
}

void typewriter_print(const char* text, int delay_ms) {
    for (int i = 0; text[i] != '\0'; i++) {
        printf("%c", text[i]);
        fflush(stdout);
        Sleep(delay_ms);
    }
    printf("\n");
}

void process_command(char* cmd) {
    char file_in[256], file_out[256], key[256], nonce[256];

    // --- 1. FILESYSTEM & EDITING ---
    if (strncmp(cmd, "nano ", 5) == 0) {
        krypt_nano(cmd + 5);
    }
    else if (strncmp(cmd, "cd ", 3) == 0) {
        if (_chdir(cmd + 3) != 0) printf("\033[1;31mDirectory not found.\033[0m\n");
    }
    else if (strcmp(cmd, "ls") == 0) system("dir /w");
    else if (strcmp(cmd, "pwd") == 0) {
        char cwd[MAX_PATH];
        if (_getcwd(cwd, sizeof(cwd))) printf("%s\n", cwd);
    }
    else if (strncmp(cmd, "mkdir ", 6) == 0) system(cmd);
    else if (strncmp(cmd, "touch ", 6) == 0) {
        char sys_cmd[300]; sprintf(sys_cmd, "type nul > %s", cmd + 6); system(sys_cmd);
    }
    else if (strncmp(cmd, "cp ", 3) == 0) {
        char sys_cmd[600]; sprintf(sys_cmd, "copy %s", cmd + 3); system(sys_cmd);
    }
    else if (strncmp(cmd, "mv ", 3) == 0) {
        char sys_cmd[600]; sprintf(sys_cmd, "move %s", cmd + 3); system(sys_cmd);
    }
    else if (strncmp(cmd, "rm ", 3) == 0) {
        char sys_cmd[300];
        if (strstr(cmd, "-r")) sprintf(sys_cmd, "rd /s /q %s", cmd + 6);
        else sprintf(sys_cmd, "del /f /q %s", cmd + 3);
        system(sys_cmd);
    }
    else if (strncmp(cmd, "cat ", 4) == 0) {
        char sys_cmd[300]; sprintf(sys_cmd, "type %s", cmd + 4); system(sys_cmd);
    }
    else if (strncmp(cmd, "grep ", 5) == 0) {
        char sys_cmd[600]; sprintf(sys_cmd, "findstr %s", cmd + 5); system(sys_cmd);
    }

    // --- 2. SYSTEM & PROCESS ---
    else if (strcmp(cmd, "ps") == 0 || strcmp(cmd, "top") == 0) system("tasklist");
    else if (strncmp(cmd, "kill ", 5) == 0) {
        char sys_cmd[300]; sprintf(sys_cmd, "taskkill /F /PID %s", cmd + 5); system(sys_cmd);
    }
    else if (strcmp(cmd, "df -h") == 0) system("wmic logicaldisk get caption,freeSpace,size");
    else if (strcmp(cmd, "free -h") == 0) system("systeminfo | findstr /C:\"Total Physical Memory\"");
    else if (strcmp(cmd, "uname -a") == 0) printf("Krypt-OS 2.0.4-penguinator x86_64 Windows_NT\n");
    else if (strcmp(cmd, "whoami") == 0) system("whoami");
    else if (strcmp(cmd, "sudo") == 0) printf("\033[1;33m[!] Incident reported to penguinator.\033[0m\n");

    // --- 3. NETWORKING ---
    else if (strncmp(cmd, "ping ", 5) == 0) system(cmd);
    else if (strncmp(cmd, "curl ", 5) == 0 || strncmp(cmd, "wget ", 5) == 0) system(cmd);

    // --- 4. KRYPT ENGINE ---
    else if (strcmp(cmd, "enc") == 0) {
        printf("\n\033[1;33m[ ENCRYPTION WIZARD ]\033[0m\nTarget File: "); scanf("%255s", file_in);
        printf("Output Name: "); scanf("%255s", file_out);
        printf("Key Path   : "); scanf("%255s", key);
        printf("Password   : "); scanf("%255s", nonce);
        getchar(); run_encryption(file_in, file_out, key, nonce);
    }
    else if (strcmp(cmd, "dec") == 0) {
        printf("\n\033[1;35m[ DECRYPTION WIZARD ]\033[0m\nSource Krypt: "); scanf("%255s", file_in);
        printf("Restore To  : "); scanf("%255s", file_out);
        printf("Key Path    : "); scanf("%255s", key);
        printf("Password    : "); scanf("%255s", nonce);
        getchar(); run_decryption(file_in, file_out, key, nonce);
    }
    else if (strcmp(cmd, "genkey") == 0) generate_master_key("master.key");
    else if (strcmp(cmd, "help") == 0) {
        printf("\n\033[1;37mFILESYSTEM :\033[0m ls, cd, pwd, mkdir, touch, cp, mv, rm, cat, grep, nano\n");
        printf("\033[1;37mSYSTEM     :\033[0m ps, top, kill, df, free, uname, whoami, sudo\n");
        printf("\033[1;37mNETWORK    :\033[0m ping, curl, wget\n");
        printf("\033[1;37mCRYPTO     :\033[0m enc, dec, genkey, clear, exit\n");
    }
    else if (strcmp(cmd, "clear") == 0) printf("\033[H\033[2J");
    else if (strlen(cmd) > 0) printf("\033[1;31mCommand not found: %s\033[0m\n", cmd);
}

void show_credits() {
    SetConsoleOutputCP(65001);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    if (GetConsoleMode(hOut, &dwMode)) {
        dwMode |= 0x0004;
        SetConsoleMode(hOut, dwMode);
    }

    printf("\033[H\033[2J\033[1;36m");

    const char* cat_art[] = {
        "#################################---######################################################-.........",
        "##################################.#+####-#############################################-............",
        "##################################++-####-##############################-############-.-............",
        "###################################.-####-######+#######################+##########.................",
        "###############################++...-####-##.+###################################+..................",
        "################################--...#######+-..+###############################-...................",
        "#######################+#######--.....######-#-....#+##################-####-##-.+..................",
        "#######################--#--#+-+++....#######-.--+.+#######################-##---...................",
        "#################--.-####+-+-+.-..+.-.-#####------.+###############-..#######--#-...................",
        "################################--.-..---++.---+##--####+#######+###-..######-...--.................",
        "######################++-.--+#####+-.....-..-.-++#######-###########+....+####....#-................",
        "####################-..---####+--####+.-....---#+#######+--#######--#.....####....####.............+",
        "##################+.-+##--..-..-##++###--.....+-################+#####.....##......---##-........+##",
        "##############+#+..+#+.--##+####-.-#-####--....+###########+#++###-###-.................+......+####",
        "########+-.+#++#--+#..+#-.+####--#+.#--###--..--################++-.##...........+#####+..--.+######",
        "######---...#-##..#-.+#.#.#---#-#.#..#--##+---.-########+#########.-+........-###########-.#######-.",
        "#######++-.--#+#..#+.#+---+##+++#.#-.#-.###----.-#################--+.......+-+#-+...######-##+.....",
        "########+++...##++##.+++-#+++---#.#.-#+-#####.--+##################--.......+#..-####+..####.-......",
        "############+-.-+-.##.#-+--##+-#.#--##..-####---+###################+....+.#+.#+-----.-#+-##+.......",
        "##############+-#+.-#+.##.-++-.+#--##..###############################...-#..#.++.---.#-.#-#+#.....-",
        "###################-++#-.-+###-.-+#---#################################.-++.#-#-+-+-+-#---+-###-...-",
        "#######################++-##+####--.######################################+.#.#++-##+++-+++-#.##....",
        "###########################++#+####-#####################################+#.#-#-+-+----#-#.+#.######",
        "####################################+#######################################.#+.#+---++.#.-##..+####",
        "#############################################################################.-##++-+##-.###-...+###",
        "#################################+#############################################+-.....++#-#-.....###",
        "##############################+++########+#########################+##########..+##+##+#-.......####",
        "####################++#+#######---######+#######################+........######+####################",
        "######################+########+#+######-######################+............#####+####+#############",
        "#################################################################............##+####################",
        "############################+####################+-#-#+##########+..-...+##+--#+++###+.+-+-.########",
        "#############################################-.....-.......-#####...-..+####+.++##-+#-+--...--+#####",
        "#####################################+#-##+##-.-..--.........###+..+...#.......-###+#--.-..+-..#####",
        "##############################################+#-.............-##.-#..+-........+###+--.-.....+#####",
        "###############################+++##########+..................+#-####-..........#####-..-.-..######",
        "##################---...-+#######+####+-........................+###-...........--++##-.-#++########",
        "##+---+++##-...----#+-..+################+###+...--..............##..............--..-++##+#########",
        "###+---+#####+-.-+####################-###.+-....................##-..............##-..-+--+########",
        "#++###+..+#+-..-+######-..--..+#-.+#-.....--..--...............-###...............--#+.-+.-.+#######",
        "-...-+###++--....-+++..-###--########+#.-.#..-..-..-.........-######--............-.-#+-..-#-#######",
        "######+---####-.-+#####--##+..+###+-+###--...............++####+#####..............-..-..-.--#######",
        "--######+.-#########-.-+######+.+####--.........-.-.#+#+--.#-.....####+-...........-#-..-..-#--##-+#",
        "####--#########+--.########--######--+-..-....++######-#-+..........-###............-.-...-#.-##+-##",
        "--#########+-###-######--########.+++.-....+#######--.................###........+....--.--..--.+###",
        "#######-+#####-####+-+###++####.+-####-#####+#+#+#-....................-+-.......----+--.-..#-....+#",
        "###++###########--#####+#####.#-#####.####.++#+..-..............................-..--.---#+...-##...",
        "++########+##--######.+++-#-+-##+#+#---+-#-.........................................-+-.#-+##---.+#+",
        "#########.#-#######-+---------#--+--.--+-#.-+.-..................................+....++###+-#+#+--.",
        "########--#######-###-+#.+.+-+#-+---......--..--..................................-....+#+###+-####-",
        "###--#--#######-++#####.----+--....-.-.....-..--...................................--..###+####++###",
        "####+-+-.#+##+---..-.-.-..#--.........-..-..-.-......................................+-#####+####.##",
        "###......-..-#+....+-..........-.....+................................................#######+####+#",
        "#+-####--.......++-.......-........-..................................................##############",
        "-########.#--+-....+....................+-...........................................###############",
        "#########---.-......................................................................-###############"
    };

    for (int i = 0; i < (sizeof(cat_art)/sizeof(cat_art[0])); i++) {
        printf("%s\n", cat_art[i]);
        Sleep(5);
    }

    printf("\033[1;31m");
    typewriter_print("\n[ SYSTEM ]: KRYPT-536M INTERACTIVE CONSOLE", 30);
    printf("\033[1;32m");
    typewriter_print("[ ARCHITECT ]: _penguinator_", 30);
    printf("\033[1;37mType 'help' for commands.\n");

    char input[100];
    char cwd[MAX_PATH];
    while (1) {
        _getcwd(cwd, sizeof(cwd));
        // Find the last backslash to show just the current folder name like a real shell
        char* folder = strrchr(cwd, '\\');
        if (folder) folder++; else folder = cwd;

        printf("\n\033[1;36mpenguinator@krypt_wizard\033[1;37m:~/%s$ ", folder);

        if (fgets(input, sizeof(input), stdin) == NULL) break;
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            typewriter_print("Terminating encryption tunnel...", 20);
            Sleep(500);
            break;
        }

        process_command(input);
    }
}

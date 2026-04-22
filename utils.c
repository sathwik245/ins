/* ============================================
   WIRELESS AUDIT PRO — UTILITIES
   ============================================ */
#include "audit.h"

void enable_ansi(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(h, &mode);
    SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

void msleep(int ms) { Sleep(ms); }

void random_mac(char *buf) {
    sprintf(buf, "%02X:%02X:%02X:%02X:%02X:%02X",
        rand()%256, rand()%256, rand()%256,
        rand()%256, rand()%256, rand()%256);
}

void random_hex(char *buf, int bytes) {
    buf[0] = '\0';
    for (int i = 0; i < bytes; i++) {
        char tmp[4];
        sprintf(tmp, "%s%02X", i ? ":" : "", rand()%256);
        strcat(buf, tmp);
    }
}

void print_separator(void) {
    printf(DIM CYN);
    for (int i = 0; i < 70; i++) printf("─");
    printf(RST "\n");
}

void print_box_top(const char *title) {
    printf(CYN "  ╔");
    for (int i = 0; i < 66; i++) printf("═");
    printf("╗\n");
    printf("  ║" BWHT BOLD "  %-64s" RST CYN "║\n", title);
    printf("  ╠");
    for (int i = 0; i < 66; i++) printf("═");
    printf("╣\n" RST);
}

void print_box_bottom(void) {
    printf(CYN "  ╚");
    for (int i = 0; i < 66; i++) printf("═");
    printf("╝\n" RST);
}

void print_progress_bar(int current, int total, int width, const char *color) {
    int filled = (int)((double)current / total * width);
    printf("  %s[", color);
    for (int i = 0; i < width; i++)
        printf(i < filled ? "█" : DIM "░" RST);
    printf("%s] %d%%\n" RST, color, (int)((double)current/total*100));
}

void print_banner(void) {
    CLEAR_SCREEN();
    printf("\n");
    printf(BCYN BOLD
    "    ██╗    ██╗██╗██████╗ ███████╗██╗     ███████╗███████╗███████╗\n"
    "    ██║    ██║██║██╔══██╗██╔════╝██║     ██╔════╝██╔════╝██╔════╝\n"
    "    ██║ █╗ ██║██║██████╔╝█████╗  ██║     █████╗  ███████╗███████╗\n"
    "    ██║███╗██║██║██╔══██╗██╔══╝  ██║     ██╔══╝  ╚════██║╚════██║\n"
    "    ╚███╔███╔╝██║██║  ██║███████╗███████╗███████╗███████║███████║\n"
    "     ╚══╝╚══╝ ╚═╝╚═╝  ╚═╝╚══════╝╚══════╝╚══════╝╚══════╝╚══════╝\n"
    RST);
    printf(BMAG BOLD
    "             █████╗ ██╗   ██╗██████╗ ██╗████████╗\n"
    "            ██╔══██╗██║   ██║██╔══██╗██║╚══██╔══╝\n"
    "            ███████║██║   ██║██║  ██║██║   ██║\n"
    "            ██╔══██║██║   ██║██║  ██║██║   ██║\n"
    "            ██║  ██║╚██████╔╝██████╔╝██║   ██║\n"
    "            ╚═╝  ╚═╝ ╚═════╝ ╚═════╝ ╚═╝   ╚═╝\n"
    RST);
    printf(DIM CYN
    "         ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n" RST);
    printf(BWHT
    "          Wireless Security Audit & WEP/WPA Decryption\n" RST);
    printf(DIM
    "          Information & Network Security — Mini Project\n" RST);
    printf(DIM CYN
    "         ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n" RST);
}

void print_menu(void) {
    printf(BOLD BWHT "  ┌─────────────────────────────────────┐\n" RST);
    printf(BOLD BWHT "  │" BCYN "       MAIN MENU                    " BWHT "│\n" RST);
    printf(BOLD BWHT "  ├─────────────────────────────────────┤\n" RST);
    printf(BOLD BWHT "  │" RST "  " BGRN "[1]" RST " WEP Cracking Simulation      " BOLD BWHT "│\n" RST);
    printf(BOLD BWHT "  │" RST "  " BGRN "[2]" RST " WPA2 Dictionary Attack        " BOLD BWHT "│\n" RST);
    printf(BOLD BWHT "  │" RST "  " BGRN "[3]" RST " Network Scanner (airodump)    " BOLD BWHT "│\n" RST);
    printf(BOLD BWHT "  │" RST "  " BGRN "[4]" RST " Full Audit Workflow            " BOLD BWHT "│\n" RST);
    printf(BOLD BWHT "  │" RST "  " BGRN "[5]" RST " Protocol Comparison            " BOLD BWHT "│\n" RST);
    printf(BOLD BWHT "  │" RST "  " BGRN "[6]" RST " Tools & Defenses               " BOLD BWHT "│\n" RST);
    printf(BOLD BWHT "  │" RST "  " BRED "[0]" RST " Exit                           " BOLD BWHT "│\n" RST);
    printf(BOLD BWHT "  └─────────────────────────────────────┘\n" RST);
    printf("\n  " BCYN "▶ " BWHT "Select option: " RST);
}

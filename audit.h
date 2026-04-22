/* ============================================
   WIRELESS AUDIT PRO — CLI HEADER
   ============================================ */
#ifndef AUDIT_H
#define AUDIT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

/* ── ANSI Color Codes ── */
#define RST   "\033[0m"
#define BOLD  "\033[1m"
#define DIM   "\033[2m"
#define ITAL  "\033[3m"
#define ULINE "\033[4m"

#define RED    "\033[31m"
#define GRN    "\033[32m"
#define YEL    "\033[33m"
#define BLU    "\033[34m"
#define MAG    "\033[35m"
#define CYN    "\033[36m"
#define WHT    "\033[37m"

#define BRED   "\033[91m"
#define BGRN   "\033[92m"
#define BYEL   "\033[93m"
#define BBLU   "\033[94m"
#define BMAG   "\033[95m"
#define BCYN   "\033[96m"
#define BWHT   "\033[97m"

#define BG_DKGRAY "\033[48;5;236m"
#define BG_RST    "\033[49m"

/* ── Utility macros ── */
#define CLEAR_SCREEN() printf("\033[2J\033[H")
#define HIDE_CURSOR()  printf("\033[?25l")
#define SHOW_CURSOR()  printf("\033[?25h")

/* ── Structs ── */
typedef struct {
    char bssid[18];
    int  pwr;
    int  beacons;
    int  data;
    int  ch;
    char enc[8];
    char cipher[12];
    char auth[8];
    char essid[32];
} AccessPoint;

typedef struct {
    char mac[18];
    int  pwr;
    char rate[12];
    int  lost;
    int  frames;
    char probes[48];
} Client;

/* ── Function declarations ── */
void enable_ansi(void);
void msleep(int ms);
void print_banner(void);
void print_menu(void);
void print_separator(void);
void print_box_top(const char *title);
void print_box_bottom(void);
void random_mac(char *buf);
void random_hex(char *buf, int bytes);

void run_wep_simulation(void);
void run_wpa_simulation(void);
void run_network_scanner(void);
void run_audit_workflow(void);
void show_protocol_comparison(void);
void show_tools_and_defenses(void);

void print_progress_bar(int current, int total, int width, const char *color);

#endif /* AUDIT_H */

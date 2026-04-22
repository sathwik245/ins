/* ============================================
   WIRELESS AUDIT PRO — MAIN ENTRY POINT
   ============================================ */
#include "audit.h"

int main(void) {
    enable_ansi();
    srand((unsigned)time(NULL));
    SHOW_CURSOR();

    int choice;
    do {
        print_banner();
        print_menu();

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = -1;
        }

        switch (choice) {
            case 1: run_wep_simulation();       break;
            case 2: run_wpa_simulation();       break;
            case 3: run_network_scanner();      break;
            case 4: run_audit_workflow();        break;
            case 5: show_protocol_comparison(); break;
            case 6: show_tools_and_defenses();  break;
            case 0:
                CLEAR_SCREEN();
                printf(BCYN BOLD "\n  Thank you for using WirelessAuditPro!\n" RST);
                printf(DIM "  Educational Purpose Only. Always get written permission.\n\n" RST);
                break;
            default:
                printf(BRED "\n  Invalid option. Try again.\n" RST);
                msleep(800);
                break;
        }
    } while (choice != 0);

    SHOW_CURSOR();
    return 0;
}

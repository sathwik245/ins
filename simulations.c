/* ============================================
   WIRELESS AUDIT PRO — SIMULATIONS
   ============================================ */
#include "audit.h"

/* ── WEP Cracking Simulation ── */
void run_wep_simulation(void) {
    CLEAR_SCREEN();
    print_box_top("WEP IV Collision Attack Simulator");

    const char *wep_key[] = {"AB","CD","EF","12","34"};
    char bssid[18];
    random_mac(bssid);

    printf(CYN "  ║" RST "  WEP Key (target): " BYEL "AB:CD:EF:12:34" RST "\n");
    printf(CYN "  ║" RST "  Key Length:        " DIM "128-bit (104-bit key + 24-bit IV)" RST "\n");
    printf(CYN "  ║" RST "  Attack:            " DIM "FMS/PTW Statistical Attack" RST "\n");
    print_box_bottom();
    printf("\n");

    /* Phase 1 — Monitor mode */
    printf(BGRN "  $" RST " airmon-ng start wlan0\n");
    msleep(500);
    printf(BGRN "  [+]" RST " Monitor mode enabled on " BCYN "wlan0mon" RST "\n");
    msleep(300);

    printf(BGRN "  $" RST " airodump-ng --encrypt WEP wlan0mon\n");
    msleep(600);
    printf(BCYN "  [i]" RST " Found WEP network: " BWHT "DemoWEP" RST " (BSSID: %s)\n", bssid);
    msleep(300);

    printf(BGRN "  $" RST " aireplay-ng -3 -b %s wlan0mon\n", bssid);
    printf(BYEL "  [!]" RST " ARP request replay attack started...\n");
    msleep(400);

    printf(BCYN "\n  [i]" RST " Collecting IVs... (PTW attack requires ~40,000-85,000 IVs)\n\n");

    /* Phase 2 — IV Collection with progress */
    int total_ivs = 85000, total_weak = 3200;
    int iv_thresholds[] = {15000, 30000, 50000, 65000, 78000};
    int bytes_found = 0;

    for (int step = 0; step < 50; step++) {
        int ivs = (int)((double)(step+1)/50 * total_ivs);
        int weak = (int)((double)(step+1)/50 * total_weak);

        /* Progress bar */
        printf("\r  " BCYN "IVs:" RST " %6d/85000 ", ivs);
        print_progress_bar(ivs, total_ivs, 30, CYN);
        printf("\033[1A"); /* Move cursor up */

        /* Check key byte recovery */
        for (int t = bytes_found; t < 5; t++) {
            if (ivs >= iv_thresholds[t]) {
                printf("\n" BGRN "  [+] Key byte %d/5 recovered: 0x%s" RST "\n", t+1, wep_key[t]);
                bytes_found++;
            }
        }

        if (step % 10 == 0 && step > 0) {
            printf("  " DIM "Collected %d IVs (%d weak)..." RST "\n", ivs, weak);
        }
        msleep(80);
    }

    /* Ensure all bytes found */
    for (int t = bytes_found; t < 5; t++) {
        printf(BGRN "  [+] Key byte %d/5 recovered: 0x%s" RST "\n", t+1, wep_key[t]);
    }

    msleep(400);
    printf("\n");
    printf(BMAG BOLD "  ════════════════════════════════════════════════\n");
    printf("   KEY FOUND! [ " BCYN "AB:CD:EF:12:34" BMAG " ]\n");
    printf("   Decrypted in %.1f seconds (simulated)\n", 6.0 + (rand()%40)/10.0);
    printf("  ════════════════════════════════════════════════\n" RST);
    printf("\n" BRED "  ⚠ WEP is completely broken. NEVER use WEP in production!" RST "\n");

    printf("\n  " DIM "Press Enter to return..." RST);
    getchar(); getchar();
}

/* ── WPA2 Dictionary Attack ── */
void run_wpa_simulation(void) {
    CLEAR_SCREEN();
    print_box_top("WPA2 Dictionary / PMKID Attack Simulator");

    const char *passwords[] = {
        "password","123456","12345678","qwerty","abc123",
        "monkey","master","dragon","letmein","login",
        "princess","admin","welcome","shadow","sunshine",
        "trustno1","iloveyou","batman","football","charlie",
        "password1","password12","password123","hello123","test123",
        "p@ssw0rd","wifi1234","internet","wireless","network123",
        "home1234","Summer2023","Summer2024!","MyWifi123","Router123"
    };
    int num_passwords = sizeof(passwords)/sizeof(passwords[0]);

    /* Choose attack type */
    printf(CYN "  ║" RST "  Attack Methods:\n");
    printf(CYN "  ║" RST "    " BGRN "[1]" RST " Dictionary Attack\n");
    printf(CYN "  ║" RST "    " BGRN "[2]" RST " PMKID Attack (Clientless)\n");
    print_box_bottom();
    printf("\n  " BCYN "▶" RST " Select attack [1-2]: ");
    int attack_type = 1;
    scanf("%d", &attack_type);

    /* Choose password strength */
    printf("\n  " BCYN "Target password strength:" RST "\n");
    printf("    " BGRN "[1]" RST " Weak:   " BYEL "password123" RST "\n");
    printf("    " BGRN "[2]" RST " Medium: " BYEL "Summer2024!" RST "\n");
    printf("    " BGRN "[3]" RST " Strong: " BYEL "X#9kL$mN2pQ!vR7w" RST "\n");
    printf("  " BCYN "▶" RST " Select [1-3]: ");
    int pwd_choice = 1;
    scanf("%d", &pwd_choice);

    const char *target;
    if (pwd_choice == 2) target = "Summer2024!";
    else if (pwd_choice == 3) target = "X#9kL$mN2pQ!vR7w";
    else target = "password123";

    char bssid[18]; random_mac(bssid);
    printf("\n");
    print_separator();

    /* Phase 1 — Capture */
    printf(BGRN "  $" RST " airmon-ng start wlan0\n");
    msleep(400);
    printf(BGRN "  [+]" RST " Monitor mode enabled on " BCYN "wlan0mon" RST "\n");
    msleep(300);

    if (attack_type == 2) {
        printf(BGRN "  $" RST " hcxdumptool -i wlan0mon --enable_status=1\n");
        msleep(800);
        printf(BCYN "  [i]" RST " [DemoNetwork] %s - Requesting PMKID...\n", bssid);
        msleep(1000);
        printf(BGRN "  [+]" RST " PMKID captured from %s!\n", bssid);
        printf(BGRN "  [+]" RST " Handshake Status: " BGRN "✅ PMKID Captured" RST "\n");
        msleep(300);
        printf(BGRN "  $" RST " hcxpcapngtool -o hash.22000 capture.pcapng\n");
        printf(BCYN "  [i]" RST " Converted PMKID to hashcat format (mode 22000)\n");
        printf(BGRN "  $" RST " hashcat -m 22000 hash.22000 wordlist.txt\n");
    } else {
        printf(BGRN "  $" RST " airodump-ng -c 6 --bssid %s -w capture wlan0mon\n", bssid);
        msleep(600);
        printf(BCYN "  [i]" RST " Target: " BWHT "DemoNetwork" RST " (%s) CH:6 WPA2-PSK\n", bssid);
        msleep(500);
        printf(BGRN "  $" RST " aireplay-ng -0 3 -a %s wlan0mon\n", bssid);
        printf(BYEL "  [!]" RST " Sending deauthentication frames...\n");
        msleep(800);
        printf(BCYN "  [i]" RST " Client reconnecting...\n");
        msleep(600);
        printf(BGRN "  [+]" RST " 🤝 WPA handshake captured!\n");
        printf(BGRN "  [+]" RST " Handshake Status: " BGRN "✅ Captured" RST "\n");
        msleep(300);
        printf(BGRN "  $" RST " aircrack-ng -w wordlist.txt capture-01.cap\n");
    }

    msleep(300);
    printf(BCYN "\n  [i]" RST " Starting dictionary attack...\n\n");

    /* Phase 2 — Dictionary attack */
    int found = 0;
    int speed = 850 + rand()%400;

    for (int i = 0; i < num_passwords; i++) {
        printf("\r  " DIM "Testing:" RST " %-24s " DIM "[%d/%d] %d keys/sec" RST,
               passwords[i], i+1, num_passwords, speed);
        fflush(stdout);

        if (strcmp(passwords[i], target) == 0) {
            found = 1;
            msleep(200);
            break;
        }
        msleep(40);
    }

    /* If not found in common list and target is weak, add it */
    if (!found && strcmp(target, "X#9kL$mN2pQ!vR7w") != 0) {
        for (int i = num_passwords; i < num_passwords + 20; i++) {
            char filler[32];
            sprintf(filler, "word%d", rand()%9999);
            printf("\r  " DIM "Testing:" RST " %-24s " DIM "[%d/%d] %d keys/sec" RST,
                   filler, i+1, num_passwords+20, speed);
            fflush(stdout);
            msleep(40);
        }
        /* Now "find" it */
        printf("\r  " DIM "Testing:" RST " %-24s " DIM "[found!]" RST, target);
        fflush(stdout);
        found = 1;
        msleep(200);
    }

    printf("\n\n");
    if (found) {
        char mk[48], tk[48];
        random_hex(mk, 16);
        random_hex(tk, 16);
        printf(BMAG BOLD "  ══════════════════════════════════════════════════\n");
        printf("   KEY FOUND! [ " BCYN "%s" BMAG " ]\n", target);
        printf(RST BGRN "   Master Key:    %s\n", mk);
        printf("   Transient Key: %s\n" RST, tk);
        printf(BMAG BOLD "  ══════════════════════════════════════════════════\n" RST);
    } else {
        printf(BRED "  Password not found in dictionary." RST "\n");
        printf(BYEL "  Try a larger wordlist or brute force approach." RST "\n");
    }

    if (strcmp(target, "X#9kL$mN2pQ!vR7w") == 0 && !found) {
        printf(BGRN "\n  ✅ Strong passwords resist dictionary attacks!" RST "\n");
    } else if (found) {
        printf(BRED "\n  ⚠ Weak/common passwords are easily cracked. Use strong passphrases!" RST "\n");
    }

    printf("\n  " DIM "Press Enter to return..." RST);
    getchar(); getchar();
}

/* ── Network Scanner ── */
void run_network_scanner(void) {
    CLEAR_SCREEN();
    print_box_top("Wireless Network Scanner (airodump-ng)");
    print_box_bottom();
    printf("\n");

    AccessPoint aps[] = {
        {"4A:2B:8C:D1:E5:F3",-42,0,0, 6,"WPA2","CCMP","PSK","HomeNetwork_5G"},
        {"00:1A:2B:3C:4D:5E",-55,0,0, 1,"WEP", "WEP", "SKA","OldRouter_WEP"},
        {"7C:8D:9E:AF:B0:C1",-48,0,0,11,"WPA2","CCMP","PSK","CoffeeShop_WiFi"},
        {"D2:E3:F4:05:16:27",-67,0,0, 6,"WPA", "TKIP","PSK","Guest_Network"},
        {"38:49:5A:6B:7C:8D",-35,0,0, 3,"WPA3","GCMP-256","SAE","SecureOffice"},
        {"9E:AF:B0:C1:D2:E3",-72,0,0, 9,"OPN", "---", "OPN","FreeWiFi_Public"},
        {"F4:05:16:27:38:49",-58,0,0, 1,"WPA2","CCMP","MGT","CorpNet-Enterprise"},
        {"5A:6B:7C:8D:9E:AF",-81,0,0,11,"WPA2","CCMP","PSK","Neighbor_WiFi"},
    };
    int num_aps = sizeof(aps)/sizeof(aps[0]);

    Client clients[] = {
        {"AA:BB:CC:11:22:33",-38,"54e-24", 0,0,"HomeNetwork_5G"},
        {"DD:EE:FF:44:55:66",-52,"54e-54e",0,0,"CoffeeShop_WiFi"},
        {"11:22:33:AA:BB:CC",-64,"11e-11", 0,0,"OldRouter_WEP"},
        {"77:88:99:DD:EE:FF",-45,"54e-54e",0,0,"SecureOffice"},
        {"CC:DD:EE:22:33:44",-71,"24e-24", 0,0,"Guest_Network"},
    };
    int num_clients = sizeof(clients)/sizeof(clients[0]);

    int channels[] = {1,3,6,9,11};
    int aps_shown = 0, clients_shown = 0;

    printf(BCYN "  [i]" RST " Interface: " BWHT "wlan0mon" RST "  |  Scanning...\n\n");

    for (int sec = 1; sec <= 20; sec++) {
        int ch = channels[sec % 5];

        /* Update beacons/data */
        for (int a = 0; a < aps_shown; a++) {
            aps[a].beacons += rand()%20 + 5;
            aps[a].data += rand()%10;
        }
        for (int c = 0; c < clients_shown; c++) {
            clients[c].frames += rand()%30 + 1;
            if (rand()%100 > 70) clients[c].lost++;
        }

        /* Add new AP every 2 seconds */
        if (sec % 2 == 0 && aps_shown < num_aps) aps_shown++;
        if (sec % 3 == 0 && clients_shown < num_clients) clients_shown++;

        /* Redraw */
        printf("\033[2J\033[H"); /* Clear screen */
        printf(BCYN "  [i]" RST " Interface: " BWHT "wlan0mon" RST
               "  |  CH: " BYEL "%2d" RST
               "  |  Elapsed: " BWHT "%02d:%02d" RST
               "  |  APs: " BGRN "%d" RST "\n\n", ch, sec/60, sec%60, aps_shown);

        /* AP Table header */
        printf(BOLD BWHT "  %-18s %4s %7s %6s %3s %-5s %-9s %-4s %s\n" RST,
               "BSSID","PWR","Beacons","#Data","CH","ENC","CIPHER","AUTH","ESSID");
        print_separator();

        for (int a = 0; a < aps_shown; a++) {
            const char *enc_color = CYN;
            if (strcmp(aps[a].enc,"WEP")==0) enc_color = BRED;
            else if (strcmp(aps[a].enc,"OPN")==0) enc_color = BRED;
            else if (strcmp(aps[a].enc,"WPA3")==0) enc_color = BGRN;

            printf("  %-18s %4d %7d %6d %3d %s%-5s" RST " %-9s %-4s %s\n",
                   aps[a].bssid, aps[a].pwr, aps[a].beacons,
                   aps[a].data, aps[a].ch, enc_color, aps[a].enc,
                   aps[a].cipher, aps[a].auth, aps[a].essid);
        }

        if (clients_shown > 0) {
            printf(BOLD BWHT "\n  %-18s %4s %-8s %5s %6s %s\n" RST,
                   "STATION","PWR","Rate","Lost","Frames","Probes");
            print_separator();
            for (int c = 0; c < clients_shown; c++) {
                printf("  %-18s %4d %-8s %5d %6d %s\n",
                       clients[c].mac, clients[c].pwr, clients[c].rate,
                       clients[c].lost, clients[c].frames, clients[c].probes);
            }
        }

        msleep(600);
    }

    printf(BGRN "\n  [+] Scan Complete." RST "\n");
    printf("\n  " DIM "Press Enter to return..." RST);
    getchar(); getchar();
}

/* ── Full Audit Workflow ── */
void run_audit_workflow(void) {
    CLEAR_SCREEN();
    print_box_top("Full Wireless Audit Workflow");
    print_box_bottom();
    printf("\n");

    const char *steps[] = {
        "Monitor Mode",
        "Network Discovery",
        "Target & Capture",
        "Deauthentication",
        "Key Recovery"
    };
    const char *cmds[] = {
        "airmon-ng start wlan0",
        "airodump-ng wlan0mon",
        "airodump-ng -c 6 --bssid AA:BB:CC:DD:EE:FF -w capture wlan0mon",
        "aireplay-ng -0 5 -a AA:BB:CC:DD:EE:FF wlan0mon",
        "aircrack-ng -w wordlist.txt capture-01.cap"
    };
    const char *msgs[] = {
        "Enabling monitor mode on wlan0...",
        "Scanning 2.4GHz and 5GHz bands...",
        "Locking on target AP, capturing packets...",
        "Injecting deauth frames to force reconnection...",
        "Running dictionary attack on captured handshake..."
    };
    int durations[] = {1500, 2000, 2500, 2000, 3000};

    for (int i = 0; i < 5; i++) {
        printf(BCYN "  ┌──" RST BOLD " Step %d/5: %s\n" RST, i+1, steps[i]);
        printf(BGRN "  │ $" RST " %s\n", cmds[i]);
        printf(BYEL "  │ " RST "%s\n", msgs[i]);

        /* Animated dots */
        for (int d = 0; d < 5; d++) {
            printf("\r  " BYEL "│ " RST DIM);
            for (int dd = 0; dd <= d; dd++) printf("●");
            for (int dd = d+1; dd < 5; dd++) printf("○");
            printf(RST);
            fflush(stdout);
            msleep(durations[i]/5);
        }

        printf("\r  " BGRN "│ ✓ Complete                    " RST "\n");
        printf(BCYN "  └──────────────────────────────────" RST "\n\n");
    }

    printf(BMAG BOLD "\n  ════════════════════════════════════════\n");
    printf("   AUDIT COMPLETE — All 5 phases finished\n");
    printf("  ════════════════════════════════════════\n" RST);

    printf("\n  " DIM "Press Enter to return..." RST);
    getchar(); getchar();
}

/* ── Protocol Comparison Table ── */
void show_protocol_comparison(void) {
    CLEAR_SCREEN();
    print_box_top("Wireless Security Protocol Comparison");
    print_box_bottom();
    printf("\n");

    printf(BOLD BWHT "  %-16s %-12s %-12s %-14s %-12s\n" RST,
           "Feature", "WEP", "WPA", "WPA2", "WPA3");
    print_separator();
    printf("  %-16s %-12s %-12s %-14s %-12s\n", "Year",       "1999","2003","2004","2018");
    printf("  %-16s " BRED "%-12s" RST " %-12s %-14s " BGRN "%-12s" RST "\n",
           "Encryption", "RC4","RC4+TKIP","AES-CCMP","AES-GCMP-256");
    printf("  %-16s %-12s %-12s %-14s %-12s\n", "Key Size",   "40/104 bit","128 bit","128 bit","192/256 bit");
    printf("  %-16s %-12s %-12s %-14s %-12s\n", "IV Size",    "24 bit","48 bit","48 bit","N/A (SAE)");
    printf("  %-16s %-12s %-12s %-14s %-12s\n", "Integrity",  "CRC-32","MICHAEL","CBC-MAC","GCMP");
    printf("  %-16s %-12s %-12s %-14s %-12s\n", "Auth",       "Open/SK","PSK/802.1X","PSK/802.1X","SAE/802.1X");
    printf("  %-16s " BRED "%-12s" RST BYEL " %-12s" RST " %-14s " BGRN "%-12s" RST "\n",
           "Crack Time", "Minutes","Hours","Days-Years","Extremely Hard");

    printf("\n");
    print_separator();
    printf(BCYN "\n  Security Strength:\n\n" RST);
    printf("  " BRED "WEP  " RST); print_progress_bar(15, 100, 40, RED);
    printf("  " BYEL "WPA  " RST); print_progress_bar(50, 100, 40, YEL);
    printf("  " BCYN "WPA2 " RST); print_progress_bar(80, 100, 40, CYN);
    printf("  " BGRN "WPA3 " RST); print_progress_bar(95, 100, 40, GRN);

    printf("\n  " DIM "Press Enter to return..." RST);
    getchar(); getchar();
}

/* ── Tools & Defenses ── */
void show_tools_and_defenses(void) {
    CLEAR_SCREEN();
    print_box_top("Audit Tools & Countermeasures");
    print_box_bottom();
    printf("\n");

    printf(BOLD BCYN "  ── Professional Audit Tools ──\n\n" RST);

    const char *tools[][3] = {
        {"Aircrack-ng Suite", "Monitor, attack, test & crack Wi-Fi security",     "WEP WPA Monitoring"},
        {"Hashcat",           "GPU-accelerated password recovery, 300+ hashes",   "GPU WPA2 BruteForce"},
        {"Wireshark",         "Deep inspection of wireless frames & handshakes",  "Analysis Protocol Capture"},
        {"Wifite2",           "Automated wireless attack tool",                   "Automated Python All-in-one"},
        {"Kismet",            "Passive wireless network detector & IDS",          "IDS Passive Detection"},
        {"Bettercap",         "MITM, evil twin & deauth in one framework",        "MITM EvilTwin Deauth"},
    };

    for (int i = 0; i < 6; i++) {
        printf(BWHT "  ◆ " BOLD "%s" RST "\n", tools[i][0]);
        printf("    " DIM "%s" RST "\n", tools[i][1]);
        printf("    " BCYN "[%s]" RST "\n\n", tools[i][2]);
    }

    print_separator();
    printf(BOLD BCYN "\n  ── Defense & Countermeasures ──\n\n" RST);

    printf(BGRN "  ✓" RST BOLD " Use WPA3-SAE" RST " — Forward secrecy, resists offline attacks\n");
    printf(BGRN "  ✓" RST BOLD " Strong Passphrases" RST " — 15+ chars, mixed case/numbers/symbols\n");
    printf(BGRN "  ✓" RST BOLD " 802.1X / RADIUS" RST " — Enterprise auth eliminates PSK risk\n");
    printf(BGRN "  ✓" RST BOLD " WIDS/WIPS" RST " — Detect deauth attacks & rogue APs\n\n");
    printf(BRED "  ✗" RST BOLD " Never Use WEP" RST " — Completely broken, cracked in minutes\n");
    printf(BRED "  ✗" RST BOLD " Avoid Common Passwords" RST " — Dictionary words cracked instantly\n");

    printf("\n  " DIM "Press Enter to return..." RST);
    getchar(); getchar();
}

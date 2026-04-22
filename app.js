/* ============================================
   WIRELESS AUDIT PRO — APPLICATION LOGIC
   ============================================ */

// ============================================
// PARTICLE BACKGROUND
// ============================================
const canvas = document.getElementById('particleCanvas');
const ctx = canvas.getContext('2d');
let particles = [];
let mouse = { x: 0, y: 0 };

function resizeCanvas() {
    canvas.width = window.innerWidth;
    canvas.height = window.innerHeight;
}

class Particle {
    constructor() {
        this.reset();
    }
    reset() {
        this.x = Math.random() * canvas.width;
        this.y = Math.random() * canvas.height;
        this.size = Math.random() * 1.5 + 0.5;
        this.speedX = (Math.random() - 0.5) * 0.3;
        this.speedY = (Math.random() - 0.5) * 0.3;
        this.opacity = Math.random() * 0.4 + 0.1;
    }
    update() {
        this.x += this.speedX;
        this.y += this.speedY;
        if (this.x < 0 || this.x > canvas.width) this.speedX *= -1;
        if (this.y < 0 || this.y > canvas.height) this.speedY *= -1;
    }
    draw() {
        ctx.beginPath();
        ctx.arc(this.x, this.y, this.size, 0, Math.PI * 2);
        ctx.fillStyle = `rgba(6, 182, 212, ${this.opacity})`;
        ctx.fill();
    }
}

function initParticles() {
    particles = [];
    const count = Math.min(80, Math.floor((canvas.width * canvas.height) / 15000));
    for (let i = 0; i < count; i++) {
        particles.push(new Particle());
    }
}

function drawConnections() {
    for (let i = 0; i < particles.length; i++) {
        for (let j = i + 1; j < particles.length; j++) {
            const dx = particles[i].x - particles[j].x;
            const dy = particles[i].y - particles[j].y;
            const dist = Math.sqrt(dx * dx + dy * dy);
            if (dist < 120) {
                ctx.beginPath();
                ctx.strokeStyle = `rgba(6, 182, 212, ${0.06 * (1 - dist / 120)})`;
                ctx.lineWidth = 0.5;
                ctx.moveTo(particles[i].x, particles[i].y);
                ctx.lineTo(particles[j].x, particles[j].y);
                ctx.stroke();
            }
        }
    }
}

function animateParticles() {
    ctx.clearRect(0, 0, canvas.width, canvas.height);
    particles.forEach(p => { p.update(); p.draw(); });
    drawConnections();
    requestAnimationFrame(animateParticles);
}

resizeCanvas();
initParticles();
animateParticles();
window.addEventListener('resize', () => { resizeCanvas(); initParticles(); });

// ============================================
// NAVIGATION
// ============================================
const navbar = document.getElementById('navbar');
const navToggle = document.getElementById('navToggle');
const navLinks = document.querySelector('.nav-links');
const allNavLinks = document.querySelectorAll('.nav-link');

window.addEventListener('scroll', () => {
    navbar.classList.toggle('scrolled', window.scrollY > 50);
    updateActiveNav();
});

navToggle.addEventListener('click', () => {
    navLinks.classList.toggle('open');
});

allNavLinks.forEach(link => {
    link.addEventListener('click', () => {
        navLinks.classList.remove('open');
    });
});

function updateActiveNav() {
    const sections = document.querySelectorAll('.section, .hero');
    let current = '';
    sections.forEach(section => {
        const top = section.offsetTop - 120;
        if (window.scrollY >= top) current = section.id;
    });
    allNavLinks.forEach(link => {
        link.classList.toggle('active', link.dataset.section === current);
    });
}

// ============================================
// SCROLL REVEAL
// ============================================
const revealElements = document.querySelectorAll('.timeline-item, .tool-card, .workflow-step, .defense-item');

const revealObserver = new IntersectionObserver((entries) => {
    entries.forEach(entry => {
        if (entry.isIntersecting) {
            entry.target.classList.add('visible');
        }
    });
}, { threshold: 0.1, rootMargin: '0px 0px -50px 0px' });

revealElements.forEach(el => revealObserver.observe(el));

// ============================================
// HERO STAT COUNTER
// ============================================
const statValues = document.querySelectorAll('.stat-value[data-target]');

const statObserver = new IntersectionObserver((entries) => {
    entries.forEach(entry => {
        if (entry.isIntersecting) {
            const target = parseInt(entry.target.dataset.target);
            animateCounter(entry.target, target);
            statObserver.unobserve(entry.target);
        }
    });
}, { threshold: 0.5 });

statValues.forEach(el => statObserver.observe(el));

function animateCounter(el, target) {
    let current = 0;
    const step = target / 40;
    const timer = setInterval(() => {
        current += step;
        if (current >= target) {
            current = target;
            clearInterval(timer);
        }
        el.textContent = Math.floor(current);
    }, 40);
}

// ============================================
// UTILITY FUNCTIONS
// ============================================
function randomMAC() {
    return Array.from({ length: 6 }, () =>
        Math.floor(Math.random() * 256).toString(16).padStart(2, '0').toUpperCase()
    ).join(':');
}

function randomHex(len) {
    return Array.from({ length: len }, () =>
        Math.floor(Math.random() * 256).toString(16).padStart(2, '0').toUpperCase()
    ).join(':');
}

function addTerminalLine(containerId, text, cls = '') {
    const body = document.getElementById(containerId);
    const line = document.createElement('div');
    line.className = 'term-line';
    line.innerHTML = cls ? `<span class="${cls}">${text}</span>` : text;
    body.appendChild(line);
    body.scrollTop = body.scrollHeight;
}

function sleep(ms) {
    return new Promise(resolve => setTimeout(resolve, ms));
}

// ============================================
// WEP SIMULATION
// ============================================
let wepRunning = false;
const wepKeyBytes = ['AB', 'CD', 'EF', '12', '34'];

async function startWepSimulation() {
    if (wepRunning) return;
    wepRunning = true;

    const btn = document.getElementById('startWepSim');
    btn.disabled = true;
    btn.innerHTML = `<svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="6" y="4" width="4" height="16"/><rect x="14" y="4" width="4" height="16"/></svg> Running...`;

    const termBody = document.getElementById('wepTerminalBody');
    termBody.innerHTML = '';

    // Reset displays
    document.getElementById('ivCount').textContent = '0';
    document.getElementById('weakIvCount').textContent = '0';
    document.getElementById('ivBar').style.width = '0%';
    document.getElementById('weakIvBar').style.width = '0%';
    const keyByteEls = document.querySelectorAll('.key-byte');
    keyByteEls.forEach(el => { el.textContent = '??'; el.className = 'key-byte pending'; });

    addTerminalLine('wepTerminalBody', '$ airmon-ng start wlan0', 'cmd');
    await sleep(600);
    addTerminalLine('wepTerminalBody', 'Monitor mode enabled on wlan0mon', 'success');
    await sleep(400);
    addTerminalLine('wepTerminalBody', '$ airodump-ng --encrypt WEP wlan0mon', 'cmd');
    await sleep(800);
    addTerminalLine('wepTerminalBody', `Found WEP network: DemoWEP (BSSID: ${randomMAC()})`, 'info');
    await sleep(400);
    addTerminalLine('wepTerminalBody', '$ aireplay-ng -3 -b AA:BB:CC:DD:EE:FF wlan0mon', 'cmd');
    addTerminalLine('wepTerminalBody', 'ARP request replay attack started...', 'warning');
    await sleep(500);
    addTerminalLine('wepTerminalBody', '');
    addTerminalLine('wepTerminalBody', 'Collecting IVs... (PTW attack requires ~40,000-85,000 IVs)', 'info');

    const totalIVs = 85000;
    const totalWeakIVs = 3200;
    let ivs = 0;
    let weakIvs = 0;
    let bytesFound = 0;
    const ivThresholds = [15000, 30000, 50000, 65000, 78000];

    for (let step = 0; step < 100; step++) {
        ivs = Math.min(totalIVs, Math.floor(totalIVs * ((step + 1) / 100)));
        weakIvs = Math.min(totalWeakIVs, Math.floor(totalWeakIVs * ((step + 1) / 100)));

        document.getElementById('ivCount').textContent = ivs.toLocaleString();
        document.getElementById('weakIvCount').textContent = weakIvs.toLocaleString();
        document.getElementById('ivBar').style.width = `${(ivs / totalIVs) * 100}%`;
        document.getElementById('weakIvBar').style.width = `${(weakIvs / totalWeakIVs) * 100}%`;

        // Check if we should crack a byte
        for (let t = bytesFound; t < ivThresholds.length; t++) {
            if (ivs >= ivThresholds[t] && bytesFound === t) {
                keyByteEls[t].className = 'key-byte cracking';
                await sleep(300);
                keyByteEls[t].textContent = wepKeyBytes[t];
                keyByteEls[t].className = 'key-byte cracked';
                bytesFound++;
                addTerminalLine('wepTerminalBody', `  [+] Key byte ${bytesFound}/5 recovered: 0x${wepKeyBytes[t]}`, 'success');
            }
        }

        if (step % 20 === 0 && step > 0) {
            addTerminalLine('wepTerminalBody', `  Collected ${ivs.toLocaleString()} IVs (${weakIvs} weak)...`, '');
        }

        await sleep(60);
    }

    // Final byte
    if (bytesFound < 5) {
        for (let t = bytesFound; t < 5; t++) {
            keyByteEls[t].className = 'key-byte cracking';
            await sleep(200);
            keyByteEls[t].textContent = wepKeyBytes[t];
            keyByteEls[t].className = 'key-byte cracked';
            bytesFound++;
            addTerminalLine('wepTerminalBody', `  [+] Key byte ${bytesFound}/5 recovered: 0x${wepKeyBytes[t]}`, 'success');
        }
    }

    await sleep(500);
    addTerminalLine('wepTerminalBody', '');
    addTerminalLine('wepTerminalBody', '═══════════════════════════════════════════', 'highlight');
    addTerminalLine('wepTerminalBody', `  KEY FOUND! [ ${wepKeyBytes.join(':')} ]`, 'highlight');
    addTerminalLine('wepTerminalBody', `  Decrypted in ${(6 + Math.random() * 4).toFixed(1)} seconds (simulated)`, 'success');
    addTerminalLine('wepTerminalBody', '═══════════════════════════════════════════', 'highlight');
    addTerminalLine('wepTerminalBody', '');
    addTerminalLine('wepTerminalBody', '⚠ WEP is completely broken. NEVER use WEP in production!', 'error');

    btn.disabled = false;
    btn.innerHTML = `<svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M1 4v6h6"/><path d="M3.51 15a9 9 0 1 0 2.13-9.36L1 10"/></svg> Restart`;
    wepRunning = false;
}

// ============================================
// WPA HANDSHAKE ANIMATION
// ============================================
let hsAnimating = false;

async function animateHandshake() {
    if (hsAnimating) return;
    hsAnimating = true;

    const msgs = [
        document.getElementById('hsMsg1'),
        document.getElementById('hsMsg2'),
        document.getElementById('hsMsg3'),
        document.getElementById('hsMsg4')
    ];

    // Reset
    msgs.forEach(m => m.classList.remove('active'));

    for (let i = 0; i < msgs.length; i++) {
        await sleep(800);
        msgs[i].classList.add('active');
        msgs[i].style.transform = 'scale(1.02)';
        await sleep(200);
        msgs[i].style.transform = 'scale(1)';
    }

    hsAnimating = false;
}

// ============================================
// WPA SIMULATION
// ============================================
let wpaRunning = false;

const commonPasswords = [
    'password', '123456', '12345678', 'qwerty', 'abc123',
    'monkey', 'master', 'dragon', 'letmein', 'login',
    'princess', 'admin', 'welcome', 'shadow', 'sunshine',
    'trustno1', 'iloveyou', 'batman', 'football', 'charlie',
    'donald', 'michael', 'starwars', 'summer', 'computer',
    'corvette', 'george', 'chelsea', 'freedom', 'diamond',
    'password1', 'password12', 'password123', 'hello123', 'test123',
    'p@ssw0rd', 'wifi1234', 'internet', 'wireless', 'network123',
    'home1234', 'Summer2023', 'Summer2023!', 'Summer2024', 'Summer2024!',
    'Winter2024', 'Spring2024', 'Fall2024!', 'MyWifi123', 'Router123'
];

async function startWpaSimulation() {
    if (wpaRunning) return;
    wpaRunning = true;

    const btn = document.getElementById('startWpaSim');
    btn.disabled = true;
    btn.innerHTML = `<svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="6" y="4" width="4" height="16"/><rect x="14" y="4" width="4" height="16"/></svg> Running...`;

    const ssid = document.getElementById('wpaSSID').value || 'DemoNetwork';
    const targetPwd = document.getElementById('wpaPassword').value;
    const attackType = document.getElementById('wpaAttack').value;

    const termBody = document.getElementById('wpaTerminalBody');
    termBody.innerHTML = '';

    document.getElementById('hsStatus').textContent = '⏳ Waiting';
    document.getElementById('hsStatus').style.color = '';
    document.getElementById('pwdCount').textContent = '0';
    document.getElementById('pwdBar').style.width = '0%';
    document.getElementById('currentPwd').textContent = '—';
    document.getElementById('pwdSpeed').textContent = '0 keys/sec';

    const bssid = randomMAC();

    // Phase 1: Setup
    addTerminalLine('wpaTerminalBody', '$ airmon-ng start wlan0', 'cmd');
    await sleep(500);
    addTerminalLine('wpaTerminalBody', 'Monitor mode enabled on wlan0mon', 'success');
    await sleep(300);

    if (attackType === 'pmkid') {
        // PMKID Attack (clientless)
        addTerminalLine('wpaTerminalBody', '$ hcxdumptool -i wlan0mon --enable_status=1', 'cmd');
        await sleep(800);
        addTerminalLine('wpaTerminalBody', `[${ssid}] ${bssid} - Requesting PMKID...`, 'info');
        await sleep(1200);
        addTerminalLine('wpaTerminalBody', `[+] PMKID captured from ${bssid}!`, 'success');

        document.getElementById('hsStatus').textContent = '✅ PMKID Captured';
        document.getElementById('hsStatus').style.color = '#10b981';
        await sleep(400);

        addTerminalLine('wpaTerminalBody', '$ hcxpcapngtool -o hash.22000 capture.pcapng', 'cmd');
        await sleep(400);
        addTerminalLine('wpaTerminalBody', 'Converted PMKID to hashcat format (mode 22000)', 'info');
        addTerminalLine('wpaTerminalBody', '$ hashcat -m 22000 hash.22000 wordlist.txt', 'cmd');
        await sleep(300);
    } else {
        // Standard handshake capture
        addTerminalLine('wpaTerminalBody', `$ airodump-ng -c 6 --bssid ${bssid} -w capture wlan0mon`, 'cmd');
        await sleep(800);
        addTerminalLine('wpaTerminalBody', `Target: ${ssid} (${bssid}) CH:6 WPA2-PSK`, 'info');
        await sleep(600);

        // Deauth
        addTerminalLine('wpaTerminalBody', `$ aireplay-ng -0 3 -a ${bssid} wlan0mon`, 'cmd');
        await sleep(400);
        addTerminalLine('wpaTerminalBody', 'Sending deauthentication frames...', 'warning');
        document.getElementById('hsStatus').textContent = '📡 Deauth Sent';
        document.getElementById('hsStatus').style.color = '#f97316';
        await sleep(1000);

        addTerminalLine('wpaTerminalBody', 'Client reconnecting...', 'info');
        await sleep(800);
        addTerminalLine('wpaTerminalBody', '🤝 WPA handshake captured!', 'success');
        document.getElementById('hsStatus').textContent = '✅ Handshake Captured';
        document.getElementById('hsStatus').style.color = '#10b981';
        await sleep(400);

        addTerminalLine('wpaTerminalBody', `$ aircrack-ng -w wordlist.txt capture-01.cap`, 'cmd');
        await sleep(300);
    }

    addTerminalLine('wpaTerminalBody', '', '');
    addTerminalLine('wpaTerminalBody', 'Starting dictionary attack...', 'info');
    await sleep(300);

    // Phase 2: Dictionary / Brute Force attack
    let passwords;
    let totalPasswords;

    if (attackType === 'bruteforce') {
        // Generate PIN candidates
        totalPasswords = 200;
        passwords = Array.from({ length: totalPasswords }, (_, i) =>
            String(Math.floor(Math.random() * 10000)).padStart(4, '0')
        );
        // Ensure target is in there
        if (!passwords.includes(targetPwd)) {
            passwords[passwords.length - Math.floor(Math.random() * 10) - 1] = targetPwd;
        }
    } else {
        // Dictionary
        passwords = [...commonPasswords];
        // Add more filler
        for (let i = 0; i < 30; i++) {
            passwords.push(`word${Math.floor(Math.random() * 9999)}`);
        }
        // Ensure target is in the list near the end
        const idx = passwords.indexOf(targetPwd);
        if (idx !== -1) passwords.splice(idx, 1);
        const insertPos = passwords.length - Math.floor(Math.random() * 5) - 1;
        passwords.splice(insertPos, 0, targetPwd);
        totalPasswords = passwords.length;
    }

    let found = false;
    const speed = 850 + Math.floor(Math.random() * 400);

    for (let i = 0; i < passwords.length; i++) {
        const pwd = passwords[i];
        document.getElementById('pwdCount').textContent = (i + 1).toLocaleString();
        document.getElementById('pwdBar').style.width = `${((i + 1) / totalPasswords) * 100}%`;
        document.getElementById('currentPwd').textContent = pwd;
        document.getElementById('pwdSpeed').textContent = `${speed} keys/sec`;

        if (i % 15 === 0) {
            addTerminalLine('wpaTerminalBody', `  Testing: ${pwd} ... [${i + 1}/${totalPasswords}]`, '');
        }

        if (pwd === targetPwd) {
            found = true;
            await sleep(300);
            break;
        }

        await sleep(40);
    }

    await sleep(500);
    addTerminalLine('wpaTerminalBody', '');

    if (found) {
        addTerminalLine('wpaTerminalBody', '═══════════════════════════════════════════════════', 'highlight');
        addTerminalLine('wpaTerminalBody', `  KEY FOUND! [ ${targetPwd} ]`, 'highlight');
        addTerminalLine('wpaTerminalBody', `  Master Key: ${randomHex(8)}`, 'success');
        addTerminalLine('wpaTerminalBody', `              ${randomHex(8)}`, 'success');
        addTerminalLine('wpaTerminalBody', `  Transient Key: ${randomHex(8)}`, 'info');
        addTerminalLine('wpaTerminalBody', `                 ${randomHex(8)}`, 'info');
        addTerminalLine('wpaTerminalBody', '═══════════════════════════════════════════════════', 'highlight');

        document.getElementById('currentPwd').textContent = targetPwd;
        document.getElementById('currentPwd').style.color = '#10b981';
        document.getElementById('pwdBar').querySelector('.metric-fill').style.background = 'linear-gradient(135deg, #10b981, #06b6d4)';
    } else {
        addTerminalLine('wpaTerminalBody', '  Password not found in dictionary.', 'error');
        addTerminalLine('wpaTerminalBody', '  Try a larger wordlist or brute force approach.', 'warning');
    }

    addTerminalLine('wpaTerminalBody', '');
    if (targetPwd === 'X#9kL$mN2pQ!vR7w') {
        addTerminalLine('wpaTerminalBody', '✅ Strong passwords resist dictionary attacks effectively!', 'success');
    } else {
        addTerminalLine('wpaTerminalBody', '⚠ Weak/common passwords are easily cracked. Use strong passphrases!', 'error');
    }

    btn.disabled = false;
    btn.innerHTML = `<svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M1 4v6h6"/><path d="M3.51 15a9 9 0 1 0 2.13-9.36L1 10"/></svg> Restart`;
    wpaRunning = false;
}

// ============================================
// NETWORK SCANNER
// ============================================
let scanning = false;
let scanInterval = null;
let scanSeconds = 0;

const simulatedAPs = [
    { bssid: '4A:2B:8C:D1:E5:F3', pwr: -42, ch: 6, enc: 'WPA2', encClass: 'enc-wpa2', cipher: 'CCMP', auth: 'PSK', essid: 'HomeNetwork_5G' },
    { bssid: '00:1A:2B:3C:4D:5E', pwr: -55, ch: 1, enc: 'WEP', encClass: 'enc-wep', cipher: 'WEP', auth: 'SKA', essid: 'OldRouter_WEP' },
    { bssid: '7C:8D:9E:AF:B0:C1', pwr: -48, ch: 11, enc: 'WPA2', encClass: 'enc-wpa2', cipher: 'CCMP', auth: 'PSK', essid: 'CoffeeShop_WiFi' },
    { bssid: 'D2:E3:F4:05:16:27', pwr: -67, ch: 6, enc: 'WPA', encClass: 'enc-wpa', cipher: 'TKIP', auth: 'PSK', essid: 'Guest_Network' },
    { bssid: '38:49:5A:6B:7C:8D', pwr: -35, ch: 3, enc: 'WPA3', encClass: 'enc-wpa3', cipher: 'GCMP-256', auth: 'SAE', essid: 'SecureOffice' },
    { bssid: '9E:AF:B0:C1:D2:E3', pwr: -72, ch: 9, enc: 'OPN', encClass: 'enc-open', cipher: '—', auth: 'OPN', essid: 'FreeWiFi_Public' },
    { bssid: 'F4:05:16:27:38:49', pwr: -58, ch: 1, enc: 'WPA2', encClass: 'enc-wpa2', cipher: 'CCMP', auth: 'MGT', essid: 'CorpNet-Enterprise' },
    { bssid: '5A:6B:7C:8D:9E:AF', pwr: -81, ch: 11, enc: 'WPA2', encClass: 'enc-wpa2', cipher: 'CCMP', auth: 'PSK', essid: 'Neighbor_WiFi' },
];

const simulatedClients = [
    { mac: 'AA:BB:CC:11:22:33', pwr: -38, rate: '54e-24', lost: 0, frames: 0, probes: 'HomeNetwork_5G' },
    { mac: 'DD:EE:FF:44:55:66', pwr: -52, rate: '54e-54e', lost: 0, frames: 0, probes: 'CoffeeShop_WiFi' },
    { mac: '11:22:33:AA:BB:CC', pwr: -64, rate: '11e-11', lost: 0, frames: 0, probes: 'OldRouter_WEP, FreeWiFi_Public' },
    { mac: '77:88:99:DD:EE:FF', pwr: -45, rate: '54e-54e', lost: 0, frames: 0, probes: 'SecureOffice' },
    { mac: 'CC:DD:EE:22:33:44', pwr: -71, rate: '24e-24', lost: 0, frames: 0, probes: 'Guest_Network' },
];

function startScan() {
    if (scanning) {
        stopScan();
        return;
    }
    scanning = true;
    scanSeconds = 0;
    document.getElementById('scannerStatus').textContent = 'Scanning...';
    document.getElementById('apTableBody').innerHTML = '';
    document.getElementById('clientTableBody').innerHTML = '';

    let apIndex = 0;
    let clientIndex = 0;

    scanInterval = setInterval(() => {
        scanSeconds++;
        const mins = Math.floor(scanSeconds / 60).toString().padStart(2, '0');
        const secs = (scanSeconds % 60).toString().padStart(2, '0');
        document.getElementById('scanTime').textContent = `${mins}:${secs}`;

        // Hop channels
        const ch = [1, 3, 6, 9, 11][scanSeconds % 5];
        document.getElementById('scanChannel').textContent = ch;

        // Add APs gradually
        if (apIndex < simulatedAPs.length && scanSeconds % 2 === 0) {
            const ap = simulatedAPs[apIndex];
            ap.beacons = Math.floor(Math.random() * 500) + 50;
            ap.data = Math.floor(Math.random() * 200);
            addAPRow(ap);
            apIndex++;
        }

        // Add clients gradually
        if (clientIndex < simulatedClients.length && scanSeconds % 3 === 0) {
            const client = simulatedClients[clientIndex];
            client.frames = Math.floor(Math.random() * 1000) + 10;
            addClientRow(client);
            clientIndex++;
        }

        // Update existing rows dynamically
        updateScannerData();

        if (scanSeconds >= 30) stopScan();
    }, 1000);
}

function stopScan() {
    scanning = false;
    clearInterval(scanInterval);
    document.getElementById('scannerStatus').textContent = 'Scan Complete';
}

function addAPRow(ap) {
    const tbody = document.getElementById('apTableBody');
    const tr = document.createElement('tr');
    tr.dataset.bssid = ap.bssid;
    tr.innerHTML = `
        <td>${ap.bssid}</td>
        <td>${ap.pwr}</td>
        <td class="beacon-count">${ap.beacons}</td>
        <td class="data-count">${ap.data}</td>
        <td>${ap.ch}</td>
        <td class="${ap.encClass}">${ap.enc}</td>
        <td>${ap.cipher}</td>
        <td>${ap.auth}</td>
        <td>${ap.essid}</td>
    `;
    tr.style.animation = 'fadeIn 0.3s ease';
    tbody.appendChild(tr);
}

function addClientRow(client) {
    const tbody = document.getElementById('clientTableBody');
    const tr = document.createElement('tr');
    tr.dataset.mac = client.mac;
    tr.innerHTML = `
        <td>${client.mac}</td>
        <td>${client.pwr}</td>
        <td>${client.rate}</td>
        <td class="lost-count">${client.lost}</td>
        <td class="frame-count">${client.frames}</td>
        <td>${client.probes}</td>
    `;
    tr.style.animation = 'fadeIn 0.3s ease';
    tbody.appendChild(tr);
}

function updateScannerData() {
    // Increment beacon and data counts
    document.querySelectorAll('#apTableBody tr').forEach(tr => {
        const beaconCell = tr.querySelector('.beacon-count');
        const dataCell = tr.querySelector('.data-count');
        if (beaconCell) beaconCell.textContent = parseInt(beaconCell.textContent) + Math.floor(Math.random() * 20 + 5);
        if (dataCell) dataCell.textContent = parseInt(dataCell.textContent) + Math.floor(Math.random() * 10);
    });

    document.querySelectorAll('#clientTableBody tr').forEach(tr => {
        const frameCell = tr.querySelector('.frame-count');
        const lostCell = tr.querySelector('.lost-count');
        if (frameCell) frameCell.textContent = parseInt(frameCell.textContent) + Math.floor(Math.random() * 30 + 1);
        if (lostCell && Math.random() > 0.7) lostCell.textContent = parseInt(lostCell.textContent) + 1;
    });
}

// ============================================
// AUDIT WORKFLOW SIMULATION
// ============================================
let auditRunning = false;

async function runAuditWorkflow() {
    if (auditRunning) return;
    auditRunning = true;

    const steps = ['step1', 'step2', 'step3', 'step4', 'step5'];
    const connectors = document.querySelectorAll('.workflow-connector');

    // Reset
    steps.forEach(id => {
        const el = document.getElementById(id);
        el.classList.remove('active', 'completed');
        document.getElementById(id + 'Status').textContent = 'Pending';
        document.getElementById(id + 'Status').className = 'step-status';
    });
    connectors.forEach(c => c.classList.remove('lit'));

    const messages = [
        'Enabling monitor mode on wlan0...',
        'Scanning 2.4GHz and 5GHz bands...',
        'Locking on target AP, capturing packets...',
        'Injecting deauth frames to force reconnection...',
        'Running dictionary attack on captured handshake...'
    ];

    const durations = [1500, 2000, 2500, 2000, 3000];

    for (let i = 0; i < steps.length; i++) {
        const el = document.getElementById(steps[i]);
        const status = document.getElementById(steps[i] + 'Status');

        el.classList.add('active');
        status.textContent = messages[i];
        status.className = 'step-status running';

        // Scroll into view
        el.scrollIntoView({ behavior: 'smooth', block: 'center' });

        await sleep(durations[i]);

        el.classList.remove('active');
        el.classList.add('completed');
        status.textContent = '✓ Complete';
        status.className = 'step-status done';

        if (i < connectors.length) {
            connectors[i].classList.add('lit');
        }

        await sleep(400);
    }

    auditRunning = false;
}

// ============================================
// CSS ANIMATION KEYFRAMES (added via JS)
// ============================================
const styleSheet = document.createElement('style');
styleSheet.textContent = `
    @keyframes fadeIn {
        from { opacity: 0; transform: translateY(5px); }
        to { opacity: 1; transform: translateY(0); }
    }
`;
document.head.appendChild(styleSheet);

// ============================================
// Initialize handshake messages as partially visible
// ============================================
document.addEventListener('DOMContentLoaded', () => {
    // Auto-activate handshake messages on scroll
    const hsSection = document.getElementById('wpa');
    const hsObserver = new IntersectionObserver((entries) => {
        if (entries[0].isIntersecting) {
            setTimeout(() => animateHandshake(), 500);
            hsObserver.unobserve(hsSection);
        }
    }, { threshold: 0.3 });
    hsObserver.observe(hsSection);
});

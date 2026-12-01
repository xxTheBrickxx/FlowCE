/* cemu_headless.c - a headless CEmu (core v2.0) for the personal edition's emulator tests, speaking the
 * line protocol of upstream's tools/emu/cemu.py (whose own runner lived outside the repo). One command per
 * stdin line, one reply line ("OK ..." or "ERR ...") per command; core and calculator messages on stderr.
 *   run MS | key NAME HOLDMS | screenshot PATH.bmp | screen-hash | send-file ram|archive|auto PATH
 *   reset | save-state PATH | peek HEXADDR N | poke HEXADDR HEX | pc | trace (the last instructions, stderr)
 * Built by tools/personal/emu/build.sh with CEmu's core and trace_patch.py's ring of instruction addresses.
 * usage: cemu_headless --rom FILE | --image FILE.ce */
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "core/cemu.h"
#include "core/mem.h"
#include "core/cpu.h"
#include "core/asic.h"

void cemu_trace_dump(const char *why); /* (trace_patch.py, core/cpu.c) */

void gui_console_clear(void) {}
void gui_console_printf(const char *f, ...) { va_list a; va_start(a, f); vfprintf(stderr, f, a); va_end(a); fflush(stderr); }
void gui_console_err_printf(const char *f, ...) { va_list a; va_start(a, f); vfprintf(stderr, f, a); va_end(a); fflush(stderr); }
asic_rev_t gui_handle_reset(const boot_ver_t *b, asic_rev_t l, asic_rev_t d, bool *p) { (void)b; (void)l; (void)d; (void)p; return ASIC_REV_AUTO; }

static const struct { const char *n; int x, y; } KEYS[] = {
    {"graph",0,1},{"trace",1,1},{"zoom",2,1},{"window",3,1},{"y=",4,1},{"2nd",5,1},{"mode",6,1},{"del",7,1},
    {"on",0,2},{"sto",1,2},{"ln",2,2},{"log",3,2},{"^2",4,2},{"sq",4,2},{"-1",5,2},{"inv",5,2},{"math",6,2},{"alpha",7,2},
    {"0",0,3},{"1",1,3},{"4",2,3},{"7",3,3},{",",4,3},{"comma",4,3},{"sin",5,3},{"apps",6,3},{"xton",7,3},
    {".",0,4},{"2",1,4},{"5",2,4},{"8",3,4},{"(",4,4},{"cos",5,4},{"prgm",6,4},{"stat",7,4},
    {"(-)",0,5},{"3",1,5},{"6",2,5},{"9",3,5},{")",4,5},{"tan",5,5},{"vars",6,5},
    {"enter",0,6},{"+",1,6},{"-",2,6},{"*",3,6},{"/",4,6},{"^",5,6},{"clear",6,6},
    {"down",0,7},{"left",1,7},{"right",2,7},{"up",3,7},
    {"f1",4,1},{"f2",3,1},{"f3",2,1},{"f4",1,1},{"f5",0,1},
};
static uint32_t frame[LCD_WIDTH * LCD_HEIGHT * 2];
static volatile int xfer_done, xfer_seen;
static bool xfer_progress(void *ctx, int value, int total) { /* (CEmu's USB transfer: value of total) */
    (void)ctx; xfer_seen = 1;
    if (total > 0 && value >= total) xfer_done = 1;
    return false; /* (true would cancel) */
}

static void ok(const char *f, ...) { va_list a; va_start(a, f); fputs("OK", stdout); if (*f) { putchar(' '); vprintf(f, a); } putchar('\n'); fflush(stdout); va_end(a); }
static void err(const char *m) { printf("ERR %s\n", m); fflush(stdout); }

static void grab(void) { memset(frame, 0, sizeof frame); emu_lcd_drawframe(frame); }
static int bmp(const char *path) {
    FILE *f = fopen(path, "wb"); if (!f) return 0;
    const int w = LCD_WIDTH, h = LCD_HEIGHT, row = w * 3, size = 54 + row * h;
    unsigned char hd[54] = {'B','M'};
    #define P32(o,v) do { hd[o]=(v)&255; hd[o+1]=((v)>>8)&255; hd[o+2]=((v)>>16)&255; hd[o+3]=((v)>>24)&255; } while (0)
    P32(2, size); P32(10, 54); P32(14, 40); P32(18, w); P32(22, h); hd[26] = 1; hd[28] = 24; P32(34, row * h);
    fwrite(hd, 1, 54, f);
    grab();
    for (int y = h - 1; y >= 0; --y)
        for (int x = 0; x < w; ++x) {
            const unsigned char *p = (const unsigned char *)&frame[y * w + x]; /* RGBA8888 in memory: R G B A */
            const unsigned char px[3] = {p[2], p[1], p[0]};
            fwrite(px, 1, 3, f);
        }
    fclose(f);
    return 1;
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: cemu_headless --rom FILE | --image FILE\n"); return 2; }
    const emu_state_t s = emu_load(!strcmp(argv[1], "--image") ? EMU_DATA_IMAGE : EMU_DATA_ROM, argv[2]);
    if (s != EMU_STATE_VALID) { printf("LOAD_FAILED %d\n", (int)s); return 1; }
    emu_set_run_rate(1000); /* emu_run(n): n ms (after emu_load, as CEmu's autotester does) */
    printf("CEMU_HEADLESS_READY\n"); fflush(stdout);
    char line[4096];
    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\r\n")] = 0;
        char c[64] = "", a[2048] = "", b[2048] = "";
        sscanf(line, "%63s %2047s %2047s", c, a, b);
        if (!strcmp(c, "run")) { emu_run(strtoull(a, 0, 10)); ok(""); }
        else if (!strcmp(c, "key")) {
            int i, n = sizeof KEYS / sizeof *KEYS;
            for (i = 0; i < n && strcmp(KEYS[i].n, a); ++i) {}
            if (i == n) { err("unknown key"); continue; }
            emu_keypad_event(KEYS[i].y, KEYS[i].x, true); emu_run(*b ? atoi(b) : 80); emu_keypad_event(KEYS[i].y, KEYS[i].x, false);
            ok("");
        }
        else if (!strcmp(c, "screenshot")) { if (bmp(a)) ok(""); else err("write"); }
        else if (!strcmp(c, "screen-hash")) {
            grab(); uint64_t hsh = 1469598103934665603ull;
            const unsigned char *p = (const unsigned char *)frame;
            for (size_t i = 0; i < LCD_WIDTH * LCD_HEIGHT * 4; ++i) { hsh ^= p[i]; hsh *= 1099511628211ull; }
            ok("%016llx", (unsigned long long)hsh);
        }
        else if (!strcmp(c, "send-file")) { /* send-file LOC PATH[|PATH...]: one USB transfer, run until it ends */
            const int loc = !strcmp(a, "ram") ? LINK_RAM : !strcmp(a, "archive") ? LINK_ARCH : LINK_FILE;
            const char *files[256]; int n = 0;
            for (char *t = strtok(b, "|"); t && n < 256; t = strtok(0, "|")) files[n++] = t;
            xfer_done = xfer_seen = 0;
            const int r = emu_send_variables(files, n, loc, xfer_progress, 0);
            if (r != LINK_GOOD) { char m[64]; snprintf(m, sizeof m, "send failed %d", r); err(m); continue; }
            int ms = 0;
            while (!xfer_done && ms < 600000) { emu_run(50); ms += 50; }
            emu_run(300);
            if (xfer_done) ok("%d files in %d ms", n, ms); else err("transfer did not finish");
        }
        else if (!strcmp(c, "reset")) { emu_reset(); ok(""); }
        else if (!strcmp(c, "save-state")) { if (emu_save(EMU_DATA_IMAGE, a)) ok(""); else err("save"); }
        else if (!strcmp(c, "peek")) {
            const uint32_t ad = strtoul(a, 0, 16); int n = atoi(b); if (n < 1) n = 1; if (n > 512) n = 512;
            char hx[1100]; for (int i = 0; i < n; ++i) sprintf(hx + 2 * i, "%02x", mem_peek_byte(ad + i));
            ok("%s", hx);
        }
        else if (!strcmp(c, "poke")) {
            const uint32_t ad = strtoul(a, 0, 16);
            for (size_t i = 0; 2 * i + 1 < strlen(b); ++i) { unsigned v; sscanf(b + 2 * i, "%2x", &v); mem_poke_byte(ad + i, (uint8_t)v); }
            ok("");
        }
        else if (!strcmp(c, "pc")) ok("%06x", (unsigned)cpu.registers.PC);
        else if (!strcmp(c, "trace")) { cemu_trace_dump("on request"); ok(""); }
        else if (!strcmp(c, "quit")) { ok(""); break; }
        else err("unknown command");
    }
    return 0;
}

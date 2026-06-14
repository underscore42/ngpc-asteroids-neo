/* save.c — Flash high score save
 * Framework's GetSavedData checks for MAGIC_NB = 0xCAFEBABE as first u32.
 * Our save buffer must start with that exact value or reads return zeros.
 */
#include "save.h"

/* Framework magic: 0xCAFEBABE as u32 = low u16 0xBABE, high u16 0xCAFE */
#define MAGIC_LO 0xBABE
#define MAGIC_HI 0xCAFE
static u16 save_buf[16];

void load_high_scores(void) {
    u8 i;
    for (i = 0; i < 10; i++) WaitVsync();

    GetSavedData((void*)save_buf);
    /* Framework fills save_buf if magic matches, zeros if not */
    /* Our data starts at offset 2 (after the 4-byte magic) */
    if (save_buf[0] == MAGIC_LO && save_buf[1] == MAGIC_HI) {
        /* Valid save — scores at save_buf[2..6] */
        high_scores[0] = save_buf[2];
        high_scores[1] = save_buf[3];
        high_scores[2] = save_buf[4];
        high_scores[3] = save_buf[5];
        high_scores[4] = save_buf[6];
    } else {
        /* No valid save or first run */
        high_scores[0] = 1000;
        high_scores[1] = 800;
        high_scores[2] = 600;
        high_scores[3] = 400;
        high_scores[4] = 200;
    }
}

void save_high_scores(void) {
    u8 i;
    /* First u32 must be 0xCAFEBABE for framework to recognize it */
    save_buf[0] = MAGIC_LO;
    save_buf[1] = MAGIC_HI;
    save_buf[2] = high_scores[0];
    save_buf[3] = high_scores[1];
    save_buf[4] = high_scores[2];
    save_buf[5] = high_scores[3];
    save_buf[6] = high_scores[4];
    for (i = 7; i < 16; i++) save_buf[i] = 0;

    WaitVsync();
    Flash((void*)save_buf);
    WaitVsync();
    WaitVsync();
}

void insert_high_score(u16 s) {
    u8 i, j;
    for (i = 0; i < 5; i++) {
        if (s > high_scores[i]) {
            j = 4;
            while (j > i) { high_scores[j] = high_scores[j-1]; j--; }
            high_scores[i] = s; return;
        }
    }
}

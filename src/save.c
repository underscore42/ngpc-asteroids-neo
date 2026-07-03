/* save.c — High score save using flash.c module (SaveGame/LoadGame)
 * Uses gamedata[256] global buffer declared in flash.c
 * Save address: 0x1FA000 (block 0x21 for 16Mb carts)
 */
#include "save.h"
#include "flash.h"

/* gamedata[] is extern u32[256] in flash.h */

#define SCORE_MAGIC_HI  0xA542
#define SCORE_MAGIC_LO  0x1337

void load_high_scores(void) {
    u16 *gd;
    u8 i;
    for (i = 0; i < 5; i++) WaitVsync();

    if (existsGameData()) {
        LoadGame();
        /* gamedata[0] = MAGIC_NB (0xCAFEBABE), our data starts at [1] */
        gd = (u16*)&gamedata[1];
        if (gd[0] == SCORE_MAGIC_HI && gd[1] == SCORE_MAGIC_LO) {
            high_scores[0] = gd[2];
            high_scores[1] = gd[3];
            high_scores[2] = gd[4];
            high_scores[3] = gd[5];
            high_scores[4] = gd[6];
            return;
        }
    }

    /* No valid save */
    high_scores[0] = 1000;
    high_scores[1] = 800;
    high_scores[2] = 600;
    high_scores[3] = 400;
    high_scores[4] = 200;
}

void save_high_scores(void) {
    u16 *gd;
    u8 i;

    /* Init gamedata buffer — sets gamedata[0] = MAGIC_NB, rest = 0 */
    InitFlash();

    /* Write our data after the magic */
    gd = (u16*)&gamedata[1];
    gd[0] = SCORE_MAGIC_HI;
    gd[1] = SCORE_MAGIC_LO;
    gd[2] = high_scores[0];
    gd[3] = high_scores[1];
    gd[4] = high_scores[2];
    gd[5] = high_scores[3];
    gd[6] = high_scores[4];

    WaitVsync();
    SaveGame((void*)gamedata);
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

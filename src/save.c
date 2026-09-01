/* save.c — Flash high score save
 *
 * PATCHED: two fixes that made save/restore impossible before:
 *  1. GetSavedData() rejects flash whose first u32 != MAGIC_NB (0xCAFEBABE)
 *     and returns an empty buffer. Words [0..1] must be 0xBABE, 0xCAFE
 *     (little-endian). Our own marker moves to word [2].
 *  2. The patched library Flash()/GetSavedData() move 512 bytes (BC=1 /
 *     256 bytes does not persist on real hardware). save_buf MUST be
 *     u16[256] — the old u16[8] would let GetSavedData corrupt 496 bytes
 *     of RAM past the buffer.
 */
#include "save.h"

#define SAVE_MAGIC     0xA502   /* game marker + layout version 2 */
#define SAVE_BUF_WORDS 256      /* 512 bytes — must match library Flash() */

static u16 save_buf[SAVE_BUF_WORDS];

void load_high_scores(void) {
    GetSavedData((void*)save_buf);
    /* The "no save" path also fills the library magic, so only the
     * secondary marker proves a real save. */
    if (save_buf[0] == 0xBABE && save_buf[1] == 0xCAFE
        && save_buf[2] == SAVE_MAGIC) {
        high_scores[0] = save_buf[3];
        high_scores[1] = save_buf[4];
        high_scores[2] = save_buf[5];
        high_scores[3] = save_buf[6];
        high_scores[4] = save_buf[7];
    } else {
        high_scores[0] = 1000;
        high_scores[1] = 800;
        high_scores[2] = 600;
        high_scores[3] = 400;
        high_scores[4] = 200;
    }
}

void save_high_scores(void) {
    u16 w;
    for (w = 0; w < SAVE_BUF_WORDS; w++) save_buf[w] = 0;
    /* w must be u16: a u8 index wraps 255->0 and never reaches 256 */

    save_buf[0] = 0xBABE;   /* library MAGIC_NB, low word  */
    save_buf[1] = 0xCAFE;   /* library MAGIC_NB, high word */
    save_buf[2] = SAVE_MAGIC;
    save_buf[3] = high_scores[0];
    save_buf[4] = high_scores[1];
    save_buf[5] = high_scores[2];
    save_buf[6] = high_scores[3];
    save_buf[7] = high_scores[4];
    Flash((void*)save_buf);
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

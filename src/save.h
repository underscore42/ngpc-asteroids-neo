/* save.h — Flash high score persistence */
#ifndef SAVE_H
#define SAVE_H

#include "game.h"

void load_high_scores(void);
void save_high_scores(void);
void insert_high_score(u16 s);

#endif

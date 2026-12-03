#ifndef SAVE_H
#define SAVE_H

#include "game.h"
#include "player.h"

void save_save_player(Player *p, GameTime *t, const char *filename);
Player* save_load_player(const char *filename, GameTime *t);

#endif // SAVE_H
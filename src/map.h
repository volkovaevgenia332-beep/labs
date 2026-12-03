#ifndef MAP_H
#define MAP_H

#include "game.h"
#include "player.h"
#include "entity.h"
#include <time.h>

typedef struct {
    char **grid;
    int width, height;
    int distance; // Дальность от дома 
    int hero_x, hero_y, camp_x, camp_y;
    
    // Поля для портала 
    int portal_active, portal_x, portal_y;
    
    int edge_transitions;
    Entity *entities;
    int entity_count;
    time_t card_start_time; // Время входа на карту 
} Map;

typedef struct {
    int x, y, crossed_edge, valid;
} MoveResult;

Map* map_generate(int distance);
void map_destroy(Map *m);
void map_display(const Map *m);
MoveResult map_calc_next_position(int hero_x, int hero_y, int width, int height, char move);
void action_adventure(Player *p, GameTime *t, const char item_names[MAX_ITEMS][MAX_NAME_LEN]);

#endif // MAP_Hs
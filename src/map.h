#ifndef MAP_H
#define MAP_H

#include "game.h"
#include "player.h"
#include "entity.h"

typedef struct {
    char **grid;
    int width, height, floor;
    int hero_x, hero_y, camp_x, camp_y;
    int portal_active, portal_x, portal_y;
    int edge_transitions;
    Entity *entities;
    int entity_count;
    time_t floor_start_time; // [ЛР7] Время входа на этаж
} Map;

typedef struct {
    int x, y, crossed_edge, valid;
} MoveResult;

Map* map_generate(int floor);
void map_destroy(Map *m);
void map_display(const Map *m);
MoveResult map_calc_next_position(int hero_x, int hero_y, int width, int height, char move);
void action_adventure(Player *p, GameTime *t, const char item_names[MAX_ITEMS][MAX_NAME_LEN]);

#endif // MAP_H
#ifndef ENTITY_H
#define ENTITY_H

#include "game.h"

typedef enum {
    ENT_TREE, ENT_ROCK, ENT_HEAL, ENT_MONSTER, ENT_ANIMAL
} EntityType;

typedef struct {
    EntityType type;
    char symbol;
    int x, y;
    int hp, max_hp;
    int attack;
    int drop_item_id;
    int is_alive;
    int crit_chance;
    int dodge_chance;
} Entity;

Entity* entity_get_at(Entity *entities, int count, int x, int y);
void entity_kill(Entity *e);

#endif // ENTITY_H
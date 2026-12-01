#ifndef PLAYER_H
#define PLAYER_H

#include "game.h"
#include <time.h>

typedef struct {
    int id;
    int hunger_restore;
    int stamina_restore;
} Food;

// [ЛР7] Новая структура статистики
typedef struct {
    int total_steps;
    int resources_gathered;
    int monsters_killed;
    int max_floor_reached;
    int max_damage_dealt;
    int max_damage_taken;
    double best_floor_time;
    double total_playtime;
    unsigned long checksum; // [Вариант 4]
} Stats;

typedef struct {
    char name[MAX_NAME_LEN];
    int hp, max_hp;
    int stamina, max_stamina;
    int gold, hunger;
    int attack, defense, crit_chance;
    int x, y;
    int inventory[INVENTORY_SIZE];
    
    Stats stats;              // Вложенная структура
    time_t session_start_time; // Время старта сессии
} Player;


extern Food food_db[MAX_ITEMS];

Player* player_create(void);
void player_destroy(Player *p);
void player_print_card(const Player *p, GameTime t, const char item_names[MAX_ITEMS][MAX_NAME_LEN]);
void player_update_hunger(Player *p, int hours_passed, int step_number);
void player_eat(Player *p, const char item_names[MAX_ITEMS][MAX_NAME_LEN]);
void print_inventory(const int inv[], const char names[MAX_ITEMS][MAX_NAME_LEN], int size);
void action_put_item(int inv[], const char names[MAX_ITEMS][MAX_NAME_LEN], int size);
void action_drop_item(int inv[], int size);
void action_favorite_resource(const int inv[], const char names[MAX_ITEMS][MAX_NAME_LEN], int size);
void action_search_by_name(const int inv[], const char names[MAX_ITEMS][MAX_NAME_LEN], int size);

void player_print_stats(const Player *p);

#endif // PLAYER_H


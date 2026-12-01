#ifndef UTILS_H
#define UTILS_H

#include "game.h"

int  get_safe_int(void);
void get_safe_string(char *buffer, int max_len);
void load_item_catalogue(char names[MAX_ITEMS][MAX_NAME_LEN]);
void action_show_time(GameTime t);
void action_work(GameTime *t);
void action_save_to_diary(const char *farmer_name, GameTime t, const int inv[], const char names[MAX_ITEMS][MAX_NAME_LEN], int size);
void action_check_recipes(const int inv[], const char names[MAX_ITEMS][MAX_NAME_LEN], int size);
void action_save_adventure_report(GameTime t, int floor, int resources, int monsters);

#endif // UTILS_H
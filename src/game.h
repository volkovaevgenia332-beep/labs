#ifndef GAME_H
#define GAME_H

#include <time.h> // Для работы с реальным временем

#define INVENTORY_SIZE   10
#define MAX_ITEMS        13
#define MAX_NAME_LEN     32
#define HOURS_IN_DAY     24
#define NIGHT_HOUR       2

#define MIN_MAP_SIZE     5
#define MAX_MAP_SIZE     30
#define PORTAL_THRESHOLD 3

#define START_HP         100
#define MAX_HP           100
#define START_STAMINA    50
#define MAX_STAMINA      50
#define START_GOLD       50
#define START_HUNGER     100
#define MAX_HUNGER       100
#define HUNGER_LOW       20

#define STEP_STAMINA_COST        1
#define FLOOR_STAMINA_COST       5
#define FLOOR_TIME_COST          1
#define HUNGER_PER_HOUR          2
#define HUNGER_PER_5_STEPS       3
#define HUNGER_STEP_INTERVAL     5
#define STARVE_HP_LOSS           1


#define BASE_GOLD_REWARD         10

#define ITEM_EMPTY        0
#define ITEM_WOOD         1
#define ITEM_STONE        2
#define ITEM_SEEDS        3
#define ITEM_IRON         4
#define ITEM_GOLD         5
#define ITEM_POTION       6
#define ITEM_LEATHER      7
#define ITEM_DIAMOND      8
#define ITEM_CLOTH        9
#define ITEM_BREAD        10
#define ITEM_APPLE        11
#define ITEM_SOUP         12

#define CELL_EMPTY        '.'
#define CELL_TREE         'T'
#define CELL_STONE        'R'
#define CELL_CAMP         '^'
#define CELL_PORTAL       'P'

#define STEPS_PER_HOUR 10 // Шагов для наступления нового часа в походе
#define SLEEP_DAYS 1      // Сколько дней проходит во сне


typedef enum { DIR_NONE = 0, DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT, DIR_QUIT } Direction;
typedef enum { MENU_EXIT = 0, MENU_CREATE_PLAYER, MENU_SHOW_CARD, MENU_TIME_MANAGE, MENU_INVENTORY, MENU_PUT_ITEM, MENU_DROP_ITEM, MENU_FAVORITE, MENU_SEARCH, MENU_SAVE_DIARY, MENU_CHECK_RECIPES, MENU_ADVENTURE, MENU_QUIT } MenuItem;
typedef enum { TIME_SHOW = 1, TIME_WAIT, TIME_SLEEP, TIME_BACK } TimeAction;

typedef struct {
    int day;
    int hour;
} GameTime;

#endif // GAME_H
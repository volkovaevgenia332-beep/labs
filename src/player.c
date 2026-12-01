#include "player.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Food food_db[MAX_ITEMS] = {
    [ITEM_BREAD] = {ITEM_BREAD, 30, 0},
    [ITEM_APPLE] = {ITEM_APPLE, 15, 5},
    [ITEM_SOUP]  = {ITEM_SOUP,  50, 10}
};

Player* player_create(void) {
    Player *p = (Player*)malloc(sizeof(Player));
    if (p == NULL) { printf("[Ошибка]: Не удалось выделить память.\n"); return NULL; }
    printf("Введите имя вашего персонажа: ");
    get_safe_string(p->name, MAX_NAME_LEN);
    p->hp = START_HP; p->max_hp = MAX_HP;
    p->stamina = START_STAMINA; p->max_stamina = MAX_STAMINA;
    p->gold = START_GOLD; p->hunger = START_HUNGER; p->x = 0; p->y = 0;
    p->attack = 5; p->defense = 2; p->crit_chance = 15;
    int start_inv[INVENTORY_SIZE] = {ITEM_WOOD, ITEM_STONE, ITEM_BREAD, ITEM_APPLE, ITEM_SEEDS, ITEM_BREAD, ITEM_SOUP, ITEM_IRON, ITEM_POTION, ITEM_EMPTY};
    for (int i = 0; i < INVENTORY_SIZE; i++) p->inventory[i] = start_inv[i];
    // Инициализация статистики
    p->stats.total_steps = 0;
    p->stats.resources_gathered = 0;
    p->stats.monsters_killed = 0;
    p->stats.max_floor_reached = 0;
    p->stats.max_damage_dealt = 0;
    p->stats.max_damage_taken = 0;
    p->stats.best_floor_time = 999999.0;
    p->stats.total_playtime = 0.0;
    p->stats.checksum = 0;
    p->session_start_time = time(NULL);
    printf("[Успех]: Персонаж '%s' создан по адресу %p\n", p->name, (void*)p);
    return p;
}

void player_destroy(Player *p) {
    if (p != NULL) {
        // Считаем общее время игры
        time_t end_time = time(NULL);
        p->stats.total_playtime += difftime(end_time, p->session_start_time);
        
        // Выводим сообщение и очищаем память
        printf("Память структуры по адресу %p освобождена\n", (void*)p);
        free(p);
    }
}

void player_print_card(const Player *p, GameTime t, const char item_names[MAX_ITEMS][MAX_NAME_LEN]) {
    printf("\n=== КАРТОЧКА ПЕРСОНАЖА ===\n Имя: %s\n HP: %d/%d\n Выносливость: %d/%d\n Сытость: %d/%d\n Золото: %d\n Время: День %d, %02d:00\n--- ИНВЕНТАРЬ ---\n", p->name, p->hp, p->max_hp, p->stamina, p->max_stamina, p->hunger, MAX_HUNGER, p->gold, t.day, t.hour);
    for (int i = 0; i < INVENTORY_SIZE; i++) printf("  [%d] %s\n", i, item_names[p->inventory[i]]);
    printf("==========================\n");
}

void player_update_hunger(Player *p, int hours_passed, int step_number) {
    if (hours_passed > 0) p->hunger -= hours_passed * HUNGER_PER_HOUR;
    if (step_number > 0 && step_number % HUNGER_STEP_INTERVAL == 0) p->hunger -= HUNGER_PER_5_STEPS;
    if (p->hunger < 0) p->hunger = 0;
    if (p->hunger < HUNGER_LOW && step_number > 0) {
        p->hp -= STARVE_HP_LOSS; if (p->hp < 0) p->hp = 0;
        printf("[ВНИМАНИЕ]: Вы голодаете! Потеряно %d HP.\n", STARVE_HP_LOSS);
    }
}

void player_eat(Player *p, const char item_names[MAX_ITEMS][MAX_NAME_LEN]) {
    printf("\n--- ВАШ РАЦИОН ---\n");
    int has_food = 0;
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        int id = p->inventory[i];
        if (id == ITEM_BREAD || id == ITEM_APPLE || id == ITEM_SOUP) { printf("  Слот %d: %s\n", i, item_names[id]); has_food = 1; }
    }
    if (!has_food) { printf("У вас нет еды!\n"); return; }
    printf("Введите индекс слота для еды: "); int slot = get_safe_int();
    if (slot < 0 || slot >= INVENTORY_SIZE) return;
    int id = p->inventory[slot];
    if (id == ITEM_BREAD || id == ITEM_APPLE || id == ITEM_SOUP) {
        p->hunger += food_db[id].hunger_restore; p->stamina += food_db[id].stamina_restore;
        if (p->hunger > MAX_HUNGER) p->hunger = MAX_HUNGER;
        if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;
        printf("Вы съели %s! +%d сытости.\n", item_names[id], food_db[id].hunger_restore);
        p->inventory[slot] = ITEM_EMPTY;
    } else printf("Это не еда!\n");
}

void print_inventory(const int inv[], const char names[MAX_ITEMS][MAX_NAME_LEN], int size) {
    printf("=== ИНВЕНТАРЬ ===\n");
    for (int i = 0; i < size; i++) printf("Слот %d: [%d] - %s\n", i, inv[i], names[inv[i]]);
}

void action_put_item(int inv[], const char names[MAX_ITEMS][MAX_NAME_LEN], int size) {
    printf("Индекс слота (0-%d): ", size - 1); int slot = get_safe_int(); if (slot < 0 || slot >= size) return;
    printf("ID предмета: "); int id = get_safe_int();
    if (id >= 0 && id < MAX_ITEMS) { inv[slot] = id; printf("Добавлено.\n"); }
}

void action_drop_item(int inv[], int size) {
    printf("Индекс слота для очистки: "); int slot = get_safe_int();
    if (slot >= 0 && slot < size) { inv[slot] = ITEM_EMPTY; printf("Очищено.\n"); }
}

void action_favorite_resource(const int inv[], const char names[MAX_ITEMS][MAX_NAME_LEN], int size) {
    int counts[MAX_ITEMS] = {0};
    for (int i = 0; i < size; i++) if (inv[i] != ITEM_EMPTY) counts[inv[i]]++;
    int max = 0, fav = -1;
    for (int id = 1; id < MAX_ITEMS; id++) if (counts[id] > max) { max = counts[id]; fav = id; }
    if (fav != -1) printf("Любимый ресурс: %s (%d шт.)\n", names[fav], max);
    else printf("Рюкзак пуст.\n");
}

void action_search_by_name(const int inv[], const char names[MAX_ITEMS][MAX_NAME_LEN], int size) {
    char search[MAX_NAME_LEN]; printf("Название: "); get_safe_string(search, MAX_NAME_LEN);
    int target = -1;
    for (int i = 0; i < MAX_ITEMS; i++) if (strcmp(names[i], search) == 0) { target = i; break; }
    if (target == -1 || target == ITEM_EMPTY) { printf("Не найдено.\n"); return; }
    printf("Найдено в слотах: ");
    for (int i = 0; i < size; i++) if (inv[i] == target) printf("%d ", i);
    printf("\n");
}


// Вывод статистики
void player_print_stats(const Player *p) {
    printf("\n===================================\n");
    printf("       СТАТИСТИКА ПЕРСОНАЖА\n");
    printf("===================================\n");
    printf(" Имя: %s\n", p->name);
    printf(" Сделано шагов: %d\n", p->stats.total_steps);
    printf(" Добыто ресурсов: %d\n", p->stats.resources_gathered);
    printf(" Побеждено монстров: %d\n", p->stats.monsters_killed);
    printf(" Максимальный этаж: %d\n", p->stats.max_floor_reached);
    printf(" Макс. нанесенный урон: %d\n", p->stats.max_damage_dealt);
    printf(" Макс. полученный урон: %d\n", p->stats.max_damage_taken);
    printf(" Рекорд прохождения этажа: %.0f сек.\n", p->stats.best_floor_time);
    printf(" Общее время в игре: %.0f сек. (%.1f мин.)\n", 
           p->stats.total_playtime, p->stats.total_playtime / 60.0);
    printf("===================================\n\n");
}
#include "save.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// [ВАРИАНТ 4] Функция вычисления контрольной суммы
unsigned long calculate_checksum(Player *p, GameTime *t) {
    unsigned long hash = 5381;
    // Хэшируем имя
    for (int i = 0; p->name[i] != '\0'; i++) {
        hash = ((hash << 5) + hash) + p->name[i];
    }
    // Хэшируем основные статы и время
    hash = ((hash << 5) + hash) + p->gold;
    hash = ((hash << 5) + hash) + p->hp;
    hash = ((hash << 5) + hash) + p->stamina;
    hash = ((hash << 5) + hash) + t->day;
    hash = ((hash << 5) + hash) + t->hour;
    return hash;
}

// Сохранение игры
void save_save_player(Player *p, GameTime *t, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        printf("[Ошибка]: Не удалось открыть файл %s для записи.\n", filename);
        return;
    }

    // Записываем основные данные
    fprintf(f, "%s\n", p->name);
    fprintf(f, "%d %d %d %d %d %d %d %d\n", p->hp, p->max_hp, p->stamina, p->max_stamina, p->gold, p->hunger, p->attack, p->defense);
    fprintf(f, "%d %d\n", t->day, t->hour);
    
    // Записываем инвентарь
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        fprintf(f, "%d ", p->inventory[i]);
    }
    fprintf(f, "\n");

    // Записываем статистику (ИСПОЛЬЗУЕМ НОВЫЕ ПОЛЯ!)
    fprintf(f, "%d %d %d %d %d %d %.2f %.2f\n", 
            p->stats.total_steps, p->stats.resources_gathered, p->stats.monsters_killed,
            p->stats.max_distance, p->stats.max_damage_dealt, p->stats.max_damage_taken,
            p->stats.best_card_time, p->stats.total_playtime);

    // [ВАРИАНТ 4] Вычисляем и записываем хэш последней строкой
    unsigned long checksum = calculate_checksum(p, t);
    fprintf(f, "%lu\n", checksum);

    fclose(f);
    printf("[Успех]: Игра сохранена в файл %s\n", filename);
}

// Загрузка игры
Player* save_load_player(const char *filename, GameTime *t) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("[Ошибка]: Файл сохранения %s не найден.\n", filename);
        return NULL;
    }

    Player *p = (Player*)malloc(sizeof(Player));
    if (!p) { fclose(f); return NULL; }

    // Читаем имя
    if (fscanf(f, "%31s", p->name) != 1) { free(p); fclose(f); return NULL; }
    
    // Читаем статы
    fscanf(f, "%d %d %d %d %d %d %d %d", &p->hp, &p->max_hp, &p->stamina, &p->max_stamina, &p->gold, &p->hunger, &p->attack, &p->defense);
    
    // Читаем время
    fscanf(f, "%d %d", &t->day, &t->hour);
    
    // Читаем инвентарь
    for (int i = 0; i < INVENTORY_SIZE; i++) fscanf(f, "%d", &p->inventory[i]);
    
    // Читаем статистику (ИСПОЛЬЗУЕМ НОВЫЕ ПОЛЯ!)
    fscanf(f, "%d %d %d %d %d %d %lf %lf", 
           &p->stats.total_steps, &p->stats.resources_gathered, &p->stats.monsters_killed,
           &p->stats.max_distance, &p->stats.max_damage_dealt, &p->stats.max_damage_taken,
           &p->stats.best_card_time, &p->stats.total_playtime);

    // [ВАРИАНТ 4] Читаем хэш из файла
    unsigned long saved_checksum = 0;
    if (fscanf(f, "%lu", &saved_checksum) != 1) {
        printf("[Ошибка]: Файл поврежден (нет контрольной суммы).\n");
        free(p); fclose(f); return NULL;
    }
    fclose(f);

    // [ВАРИАНТ 4] Сверяем хэши
    unsigned long current_checksum = calculate_checksum(p, t);
    if (saved_checksum != current_checksum) {
        printf("\n[ВНИМАНИЕ!] Файл сохранения был изменён читером!\n");
        printf("Загрузка отменена. Ваши статы не будут применены.\n");
        free(p);
        return NULL; // Возвращаем NULL, чтобы main понял, что загрузка провалилась
    }

    p->session_start_time = time(NULL);
    printf("[Успех]: Данные успешно загружены и проверены!\n");
    return p;
}
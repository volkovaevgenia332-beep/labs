#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int get_safe_int(void) {
    int value;
    while (scanf("%d", &value) != 1) {
        printf("Ошибка! Введено не число: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');
    return value;
}

void get_safe_string(char *buffer, int max_len) {
    fgets(buffer, max_len, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
}

void load_item_catalogue(char names[MAX_ITEMS][MAX_NAME_LEN]) {
    FILE *file = fopen("data/items.txt", "r");
    if (file == NULL) {
        printf("[Предупреждение]: Файл data/items.txt не найден! Загружены имена по умолчанию.\n");
        strcpy(names[0], "Пусто"); strcpy(names[1], "Дерево"); strcpy(names[2], "Камень");
        strcpy(names[3], "Семена_пшеницы"); strcpy(names[4], "Железо"); strcpy(names[5], "Золото");
        strcpy(names[6], "Зелье"); strcpy(names[7], "Кожа"); strcpy(names[8], "Алмаз");
        strcpy(names[9], "Ткань"); strcpy(names[10], "Хлеб"); strcpy(names[11], "Яблоко"); strcpy(names[12], "Похлёбка");
        return;
    }
    int id;
    char temp_name[MAX_NAME_LEN];
    while (fscanf(file, "%d %31s", &id, temp_name) == 2) {
        if (id >= 0 && id < MAX_ITEMS) {
            strncpy(names[id], temp_name, MAX_NAME_LEN - 1);
            names[id][MAX_NAME_LEN - 1] = '\0';
        }
    }
    fclose(file);
    printf("[Успех]: Каталог предметов загружен из data/items.txt.\n");
}

void action_show_time(GameTime t) { printf("Текущее время: День %d, %02d:00\n", t.day, t.hour); }

void action_work(GameTime *t) {
    printf("Сколько часов вы хотите поработать? ");
    int hours = get_safe_int();
    if (hours < 0) { printf("Ошибка: время не может быть отрицательным.\n"); return; }
    t->hour += hours;
    t->day += t->hour / HOURS_IN_DAY;
    t->hour = t->hour % HOURS_IN_DAY;
    printf("Вы успешно поработали! Время перемотано.\n");
}

void action_save_to_diary(const char *farmer_name, GameTime t, const int inv[], const char names[MAX_ITEMS][MAX_NAME_LEN], int size) {
    FILE *file = fopen("data/diary.txt", "a");
    if (file == NULL) { printf("Ошибка: не удалось открыть data/diary.txt.\n"); return; }
    fprintf(file, "=== ЗАПИСЬ В ДНЕВНИКЕ ===\nФермер: %s\nВремя: День %d, %02d:00\nСодержимое рюкзака:\n", farmer_name, t.day, t.hour);
    for (int i = 0; i < size; i++) fprintf(file, "  Слот %d: %s\n", i, names[inv[i]]);
    fprintf(file, "-------------------------\n\n");
    fclose(file);
    printf("[Успех]: Запись сохранена в data/diary.txt!\n");
}

void action_check_recipes(const int inv[], const char names[MAX_ITEMS][MAX_NAME_LEN], int size) {
    FILE *fin = fopen("data/input.txt", "r");
    FILE *fout = fopen("data/output.txt", "w");
    if (!fin || !fout) { printf("Ошибка файлов рецептов.\n"); if(fin) fclose(fin); if(fout) fclose(fout); return; }
    int player_resources[MAX_ITEMS] = {0};
    for (int i = 0; i < size; i++) player_resources[inv[i]]++;
    char line[128];
    while (fgets(line, sizeof(line), fin)) {
        line[strcspn(line, "\n")] = '\0';
        if (strlen(line) == 0) continue;
        char recipe_name[MAX_NAME_LEN] = {0}; int required_ids[MAX_ITEMS] = {0};
        char *token = strtok(line, ":");
        if (token) strncpy(recipe_name, token, MAX_NAME_LEN - 1);
        token = strtok(NULL, " ");
        while (token) { int id = atoi(token); if (id >= 0 && id < MAX_ITEMS) required_ids[id]++; token = strtok(NULL, " "); }
        int has_enough = 1; char missing_report[128] = "";
        for (int id = 0; id < MAX_ITEMS; id++) {
            if (required_ids[id] > player_resources[id]) { has_enough = 0; strcat(missing_report, names[id]); strcat(missing_report, " "); }
        }
        if (has_enough) fprintf(fout, "Рецепт '%s': [ДОСТУПНО]\n", recipe_name);
        else fprintf(fout, "Рецепт '%s': [НЕ ХВАТАЕТ] (Нужно: %s)\n", recipe_name, missing_report);
    }
    fclose(fin); fclose(fout);
    printf("[Успех]: Отчет сохранен в data/output.txt!\n");
}

void action_save_adventure_report(GameTime t, int floor, int resources, int monsters) {
    FILE *file = fopen("data/diary.txt", "a");
    if (file == NULL) return;
    fprintf(file, "=== ОТЧЕТ О ПОХОДЕ ===\nВремя: День %d, %02d:00\nЭтаж: %d\nДобыто ресурсов: %d\nУбито монстров: %d\n----------------------\n\n", t.day, t.hour, floor, resources, monsters);
    fclose(file);
}
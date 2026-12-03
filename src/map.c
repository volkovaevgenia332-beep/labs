#include "map.h"
#include "utils.h"
#include "entity.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Математика по модулю (тор)
int wrap_forward(int coord, int size) { 
    return (coord + 1) % size; 
}

int wrap_backward(int coord, int size) { 
    return (coord - 1 + size) % size; 
}

MoveResult map_calc_next_position(int hero_x, int hero_y, int width, int height, char move) {
    MoveResult res = { hero_x, hero_y, 0, 1 };
    switch (move) {
        case 'W': res.y = wrap_backward(hero_y, height); res.crossed_edge = (hero_y == 0); break;
        case 'S': res.y = wrap_forward(hero_y, height); res.crossed_edge = (hero_y == height - 1); break;
        case 'A': res.x = wrap_backward(hero_x, width); res.crossed_edge = (hero_x == 0); break;
        case 'D': res.x = wrap_forward(hero_x, width); res.crossed_edge = (hero_x == width - 1); break;
        default: res.valid = 0; break;
    }
    return res;
}

Map* map_generate(int distance) {
    Map *m = (Map*)malloc(sizeof(Map));
    if (!m) return NULL;

    m->width = MIN_MAP_SIZE + rand() % (MAX_MAP_SIZE - MIN_MAP_SIZE + 1);
    m->height = MIN_MAP_SIZE + rand() % (MAX_MAP_SIZE - MIN_MAP_SIZE + 1);
    m->distance = distance;
    m->edge_transitions = 0;
    m->card_start_time = time(NULL); 

    m->grid = (char**)malloc(m->height * sizeof(char*));
    for (int i = 0; i < m->height; i++) {
        m->grid[i] = (char*)malloc(m->width * sizeof(char));
        for (int j = 0; j < m->width; j++) m->grid[i][j] = CELL_EMPTY;
    }

    m->camp_x = rand() % m->width;
    m->camp_y = rand() % m->height;
    m->grid[m->camp_y][m->camp_x] = CELL_CAMP;

    do {
        m->hero_x = rand() % m->width;
        m->hero_y = rand() % m->height;
    } while (m->hero_x == m->camp_x && m->hero_y == m->camp_y);

    int max_entities = m->width * m->height;
    m->entities = (Entity*)malloc(max_entities * sizeof(Entity));
    m->entity_count = 0;

    int mult = distance; 
    if (mult < 1) mult = 1;

    for (int y = 0; y < m->height; y++) {
        for (int x = 0; x < m->width; x++) {
            if ((x == m->hero_x && y == m->hero_y) || (x == m->camp_x && y == m->camp_y)) continue;

            int r = rand() % 100;
            Entity e;
            
            if (r < 15) { 
                e = (Entity){ENT_TREE, CELL_TREE, x, y, 5 * mult, 5 * mult, 0, ITEM_WOOD, 1, 0, 0};
                m->grid[y][x] = CELL_TREE;
            } else if (r < 25) { 
                e = (Entity){ENT_ROCK, CELL_STONE, x, y, 10 * mult, 10 * mult, 0, ITEM_STONE, 1, 0, 0};
                m->grid[y][x] = CELL_STONE;
            } else if (r < 30) { 
                e = (Entity){ENT_HEAL, '+', x, y, 1, 1, 0, ITEM_EMPTY, 1, 0, 0};
                m->grid[y][x] = '+';
            } else if (r < 33) { 
                e = (Entity){ENT_MONSTER, 'M', x, y, 10 * mult, 10 * mult, 3 * mult, ITEM_EMPTY, 1, 5, 10};
                m->grid[y][x] = 'M';
            } else if (r < 35) { 
                e = (Entity){ENT_ANIMAL, 'r', x, y, 1, 1, 0, ITEM_GOLD, 1, 0, 50};
                m->grid[y][x] = 'r';
            } else {
                continue; 
            }
            
            m->entities[m->entity_count++] = e;
        }
    }
    return m;
}

void map_destroy(Map *m) {
    if (!m) return;
    for (int i = 0; i < m->height; i++) free(m->grid[i]);
    free(m->grid);
    if (m->entities) { printf("Память массива сущностей по адресу %p освобождена\n", (void*)m->entities); free(m->entities); }
    printf("Память структуры карты по адресу %p освобождена\n", (void*)m);
    free(m);
}

void map_display(const Map *m) {
    for (int y = 0; y < m->height; y++) {
        for (int x = 0; x < m->width; x++) {
            if (x == m->hero_x && y == m->hero_y) printf("@ ");
            else printf("%c ", m->grid[y][x]);
        }
        printf("\n");
    }
}

void map_update_entities(Map *m, int hero_x, int hero_y) {
    for (int i = 0; i < m->entity_count; i++) {
        Entity *e = &m->entities[i];
        if (!e->is_alive) continue;

        if (e->type == ENT_ANIMAL) {
            int dist_x = abs(e->x - hero_x), dist_y = abs(e->y - hero_y);
            if (dist_x <= 3 && dist_y <= 3) {
                int new_x = e->x, new_y = e->y;
                if (dist_x > dist_y) new_x += (e->x > hero_x) ? 1 : -1; 
                else new_y += (e->y > hero_y) ? 1 : -1;
                if (new_x >= 0 && new_x < m->width && new_y >= 0 && new_y < m->height) {
                    if (m->grid[new_y][new_x] == CELL_EMPTY) {
                        m->grid[e->y][e->x] = CELL_EMPTY; e->x = new_x; e->y = new_y; m->grid[e->y][e->x] = e->symbol; 
                    }
                }
            }
        } else if (e->type == ENT_MONSTER) {
            int dir = rand() % 4, nx = e->x, ny = e->y;
            if (dir == 0) ny--; else if (dir == 1) ny++; else if (dir == 2) nx--; else if (dir == 3) nx++;
            if (nx >= 0 && nx < m->width && ny >= 0 && ny < m->height) {
                if (m->grid[ny][nx] == CELL_EMPTY) {
                    m->grid[e->y][e->x] = CELL_EMPTY; e->x = nx; e->y = ny; m->grid[e->y][e->x] = e->symbol;
                }
            }
        }
    }
}

// Вспомогательная функция для открытия портала
static void map_open_portal(Map *m) {
    for (int y = 0; y < m->height; y++) {
        for (int x = 0; x < m->width; x++) {
            if (m->grid[y][x] != CELL_EMPTY || (x == m->hero_x && y == m->hero_y)) continue;
            m->portal_x = x;
            m->portal_y = y;
            m->grid[y][x] = CELL_PORTAL;
            m->portal_active = 1;
            return;
        }
    }
}

static void advance_time(GameTime *t, int hours) {
    t->hour += hours;
    t->day += t->hour / HOURS_IN_DAY;
    t->hour %= HOURS_IN_DAY;
}

void action_adventure(Player *p, GameTime *t, const char item_names[MAX_ITEMS][MAX_NAME_LEN]) {
    if (p->stamina <= 0) { printf("Ошибка: нет выносливости!\n"); return; }
    if (t->hour == NIGHT_HOUR) { printf("Ошибка: ночью все спят!\n"); return; }

    Map *m = map_generate(1);
    if (!m) { printf("Не удалось создать карту.\n"); return; }
    int in_adventure = 1, steps = 0, total_resources_gathered = 0, total_monsters_killed = 0;
    char last_event[128] = "Вы вошли в лес...";

    while (in_adventure) {
        printf("\033[2J\033[H"); 
        printf("\n--------------------------------------------------\n");
        printf("HP: %d/%d | Сила: %d | Вын: %d/%d | Сытость: %d\n", p->hp, p->max_hp, p->attack, p->stamina, p->max_stamina, p->hunger);
        printf("Золото: %d | Дальность: %d | Время: %02d:00\n", p->gold, m->distance, t->hour);
        printf("--------------------------------------------------\n");
        map_display(m);
        printf("[Событие]: %s\n", last_event);
        printf("Управление (W,A,S,D - шаг, E - поесть, Q - выход): ");

        char move = getchar();
        if (move != '\n' && move != EOF) while (getchar() != '\n');
        if (move >= 'a' && move <= 'z') move -= 32;

        if (move == 'Q') {
            if (m->hero_x == m->camp_x && m->hero_y == m->camp_y) { printf("Вы вернулись на ферму!\n"); in_adventure = 0; }
            else snprintf(last_event, sizeof(last_event), "Выйти можно только на костре (^).");
            continue;
        }

        if (move == 'E') { player_eat(p, item_names); snprintf(last_event, sizeof(last_event), "Вы перекусили."); continue; }

        MoveResult r = map_calc_next_position(m->hero_x, m->hero_y, m->width, m->height, move);
        if (!r.valid) { snprintf(last_event, sizeof(last_event), "Неверная команда!"); continue; }

        Entity *target = entity_get_at(m->entities, m->entity_count, r.x, r.y);

        if (target) {
            if (p->stamina < 2) { snprintf(last_event, sizeof(last_event), "Не хватает сил!"); continue; }
            p->stamina -= 2;

            if (target->type == ENT_TREE || target->type == ENT_ROCK) {
                target->hp -= p->attack;
                if (p->attack > p->stats.max_damage_dealt) p->stats.max_damage_dealt = p->attack;
                snprintf(last_event, sizeof(last_event), "Удар %c на %d урона! HP: %d", target->symbol, p->attack, target->hp);
                if (target->hp <= 0) {
                    entity_kill(target); m->grid[target->y][target->x] = CELL_EMPTY; total_resources_gathered++;
                    p->stats.resources_gathered++;
                    int slot = -1; for (int i = 0; i < INVENTORY_SIZE; i++) if (p->inventory[i] == ITEM_EMPTY) { slot = i; break; }
                    if (slot != -1) { p->inventory[slot] = target->drop_item_id; snprintf(last_event, sizeof(last_event), "Добыто: %s!", item_names[target->drop_item_id]); }
                    else snprintf(last_event, sizeof(last_event), "Рюкзак полон!");
                }
            } else if (target->type == ENT_HEAL) {
                entity_kill(target); m->grid[target->y][target->x] = CELL_EMPTY;
                p->hp += 20; if (p->hp > p->max_hp) p->hp = p->max_hp;
                p->stamina += 10; if (p->stamina > p->max_stamina) p->stamina = p->max_stamina;
                snprintf(last_event, sizeof(last_event), "Ягоды! +20 HP, +10 Вын.");
            } else if (target->type == ENT_MONSTER) {
                int dmg = p->attack - (target->dodge_chance > 0 ? (target->dodge_chance / 10) : 0); 
                if (dmg < 1) dmg = 1; target->hp -= dmg;
                if (dmg > p->stats.max_damage_dealt) p->stats.max_damage_dealt = dmg;
                if (target->hp <= 0) {
                    entity_kill(target); m->grid[target->y][target->x] = CELL_EMPTY; total_monsters_killed++;
                    p->stats.monsters_killed++;
                    p->gold += 10 * m->distance; snprintf(last_event, sizeof(last_event), "Монстр убит! +%d золота.", 10 * m->distance);
                } else {
                    int enemy_dmg = target->attack - (p->defense / 2); if (enemy_dmg < 1) enemy_dmg = 1; p->hp -= enemy_dmg;
                    if (enemy_dmg > p->stats.max_damage_taken) p->stats.max_damage_taken = enemy_dmg;
                    snprintf(last_event, sizeof(last_event), "Бой! Вы: %d, Вам: %d.", dmg, enemy_dmg);
                }
            } else if (target->type == ENT_ANIMAL) {
                if (rand() % 100 < target->dodge_chance) snprintf(last_event, sizeof(last_event), "Кролик убежал!");
                else { entity_kill(target); m->grid[target->y][target->x] = CELL_EMPTY; p->gold += 50; snprintf(last_event, sizeof(last_event), "Поймали дичь! +50 золота."); }
            }
        } else {
            // Клетка пуста — просто идем (ТУТ РАБОТАЕТ МАТЕМАТИКА ПО МОДУЛЮ)
            m->hero_x = r.x;
            m->hero_y = r.y;
            p->stamina -= STEP_STAMINA_COST;
            steps++;
            p->stats.total_steps++;
            if (steps % STEPS_PER_HOUR == 0) advance_time(t, 1);
            player_update_hunger(p, 0, steps);
            snprintf(last_event, sizeof(last_event), "Вы сделали шаг.");

            // Обработка перехода через край
            if (r.crossed_edge) {
                m->edge_transitions++;
                snprintf(last_event, sizeof(last_event), "Вы телепортировались через край! (%d/3)", m->edge_transitions);
                
                if (m->edge_transitions >= 3 && !m->portal_active) {
                    map_open_portal(m);
                    snprintf(last_event, sizeof(last_event), "Вы заблудились! Открылся портал (P).");
                }
            }

            // Вход в портал (ТОЛЬКО ЗДЕСЬ ГЕНЕРИРУЕТСЯ НОВАЯ КАРТА)
            if (m->portal_active && m->hero_x == m->portal_x && m->hero_y == m->portal_y) {
                if (p->stamina <= FLOOR_STAMINA_COST || p->hp <= 0) {
                    snprintf(last_event, sizeof(last_event), "Не хватает сил для перехода.");
                } else {
                    time_t end_time = time(NULL);
                    double elapsed = difftime(end_time, m->card_start_time);
                    if (elapsed < p->stats.best_card_time) p->stats.best_card_time = elapsed;
                    
                    int next_distance = m->distance + 1;
                    if (next_distance > p->stats.max_distance) p->stats.max_distance = next_distance;

                    printf("\n[Вы вошли в портал! Генерируется новая карта...]\n");
                    map_destroy(m);
                    m = map_generate(next_distance);
                    
                    if (!m) { printf("Ошибка генерации карты!\n"); in_adventure = 0; break; }
                    
                    p->stamina -= FLOOR_STAMINA_COST;
                    advance_time(t, FLOOR_TIME_COST);
                    player_update_hunger(p, FLOOR_TIME_COST, 0);
                    continue;
                }
            }
        }

        map_update_entities(m, m->hero_x, m->hero_y);

        if (p->hp <= 0 || p->stamina <= 0) {
            printf("\n[ОБМОРОК! Вы потеряли сознание...]\n");
            p->gold /= 2;
            printf("Спасатели забрали половину золота. Поход окончен.\n");
            in_adventure = 0;
        }
    }
    action_save_adventure_report(*t, m->distance, total_resources_gathered, total_monsters_killed);
    map_destroy(m); 
}
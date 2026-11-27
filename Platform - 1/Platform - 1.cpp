#include <iostream>
#include <vector>
#include <string>
#include <windows.h>
#include <cstdlib>
#include <ctime>

using namespace std;

// ─────────────────────────────────────────────
// СТРУКТУРЫ И ENUM
// ─────────────────────────────────────────────

struct Location {
    int id;
    string name;
    string desc;
    vector<int> connections;
};

enum DoorState { CLOSED, OPEN };
struct Door {
    int id;
    string name;
    DoorState state;
    bool hasLock;
    int requiredKeyId;
};

struct Item {
    int id;
    string name;
    string type;
};

struct GameState {
    bool killedMonsterNorth = false;
    bool merchantAngry = false;
    bool guardDefeated = false;
    int currentLoc = 0;
};

struct Player {
    int hp = 10;
    int maxHp = 10;
    int hunger = 0;
    int turnsSinceEat = 0;
    int gold = 15;
    int currentLoc;
};

// NPC Стражник (FSM)
enum GuardState { PATROL, SUSPICION, ATTACK, RETURN };
struct Guard {
    int currentLoc = 0;
    int pointA = 0;
    int pointB = 1;
    bool movingToB = true;
    GuardState state = PATROL;
    int turnsInState = 0;
    int hp = 5;
};

// ─────────────────────────────────────────────
// ГЛОБАЛЬНЫЕ ПЕРЕМЕННЫЕ
// ─────────────────────────────────────────────
vector<Location> world;
vector<Door> doors;
vector<Item> inventory;
Player player;
GameState game;
Guard guardNPC;

// ─────────────────────────────────────────────
// ИНИЦИАЛИЗАЦИЯ
// ─────────────────────────────────────────────
void InitWorld() {
    world.push_back({ 0, "Райские Врата", "Сияющий вход в высшие сферы. Золотые облака и мраморные арки.",{ 1, 2 } });
    world.push_back({ 1, "Сад Эдема", "Пышный рай с реками молока и меда.",{ 0, 3 } });
    world.push_back({ 2, "Зал Хроник", "Огромная библиотека с парящими свитками.",{ 0, 4 } });
    world.push_back({ 3, "Озеро Слёз", "Мерцающее озеро, где очищаются печали.",{ 1, 5 } });
    world.push_back({ 4, "Кузница Ангелов", "Здесь звучит стук молотов.",{ 2, 6 } });
    world.push_back({ 5, "Лес Забвения", "Туманный лес потерянных душ.",{ 3, 7 } });
    world.push_back({ 6, "Небесная Обитель", "Святилище чистого света.",{ 4, 8 } });
    world.push_back({ 7, "Провал Титанов", "Глубокая бездна с закованными титанами.",{ 5, 9 } });
    world.push_back({ 8, "Звездный Мост", "Мост из звездной пыли.",{ 6, 9 } });
    world.push_back({ 9, "Тронный Зал", "Конечная цель вознесшихся.",{ 8 } });

    doors.push_back({ 0, "Дверь в Зал Хроник", CLOSED, true, 0 });
    doors.push_back({ 1, "Врата в Лес Забвения", CLOSED, true, 1 });
    doors.push_back({ 2, "Врата Творца", OPEN, false, -1 });

    inventory.push_back({ 0, "Ключ от Хроник", "key" });
    inventory.push_back({ 1, "Ключ от Леса", "key" });
    inventory.push_back({ 2, "Райский плод", "food" });

    guardNPC.currentLoc = 0;
    guardNPC.state = PATROL;
}

// ─────────────────────────────────────────────
// ФУНКЦИИ ОТОБРАЖЕНИЯ
// ─────────────────────────────────────────────

// Показывает локацию и её описание. Вызывается ТОЛЬКО при входе или по команде.
void ShowCurrentLocation() {
    Location& current = world[player.currentLoc];
    cout << "\n========================================\n";
    cout << "ЛОКАЦИЯ: " << current.name << "\n";
    cout << "========================================\n";
    cout << current.desc << "\n\n";
}

// Выводит только статус игрока в одну строку
void ShowStatus() {
    cout << "[HP: " << player.hp << "/" << player.maxHp << "] ";
    cout << "[Голод: " << player.hunger << "/10] ";
    cout << "[Золото: " << player.gold << "]\n";
}

// ─────────────────────────────────────────────
// ЛОГИКА ВЗАИМОДЕЙСТВИЙ
// ─────────────────────────────────────────────

void OpenShop() {
    if (game.merchantAngry) {
        cout << "[!] Торговец обижен и не хочет с вами разговаривать.\n";
        return;
    }
    cout << "\n--- ЛАВКА ТОРГОВЦА ---\n";
    cout << "1. Купить зелье HP (5 золота)\n";
    cout << "2. Купить еду (3 золота)\n";
    cout << "0. Уйти\n";
    cout << "Золото: " << player.gold << "\nВыбор: ";
    int choice; cin >> choice;
    if (choice == 1 && player.gold >= 5) {
        player.gold -= 5;
        inventory.push_back({ 3, "Зелье HP", "potion" });
        cout << ">> Куплено зелье HP.\n";
    }
    else if (choice == 2 && player.gold >= 3) {
        player.gold -= 3;
        inventory.push_back({ 2, "Райский плод", "food" });
        cout << ">> Куплена еда.\n";
    }
    else if (choice != 0) {
        cout << ">> Недостаточно золота или отмена.\n";
    }
}

void TalkToMerchant() {
    if (game.merchantAngry) {
        cout << "Торговец: \"Я с тобой не разговариваю.\"\n";
        return;
    }

    cout << "\nТорговец: \"Чего надо?\"\n";
    cout << "A) Хочу купить зелья.\n";
    cout << "B) Где здесь проход на север?\n";
    cout << "C) Проваливай, старик.\n";
    cout << "Выбор (A/B/C): ";

    char choice; cin >> choice;

    if (choice == 'A' || choice == 'a') {
        OpenShop();
    }
    else if (choice == 'B' || choice == 'b') {
        if (game.killedMonsterNorth) {
            cout << "Торговец: \"Слухи о тебе ходят. Бесплатно скажу: проход за старой башней.\"\n";
            cout << "[!] Вы узнали проход на север!\n";
        }
        else {
            cout << "Торговец: \"Не знаю ничего. Купи чего-нибудь.\"\n";
        }
    }
    else if (choice == 'C' || choice == 'c') {
        cout << "Торговец: \"Ах ты так! Пошел вон, и не возвращайся!\"\n";
        game.merchantAngry = true;
        cout << "[!] Магазин закрыт навсегда.\n";
    }
}

void StartCombat() {
    cout << "\n=== БОЙ СО СТРАЖНИКОМ ===\n";
    while (player.hp > 0 && guardNPC.hp > 0) {
        cout << "\nВаше HP: " << player.hp << " | HP Стражника: " << guardNPC.hp << "\n";
        cout << "1. Атаковать\n2. Защищаться\n3. Бежать\nВыбор: ";
        int action; cin >> action;

        if (action == 1) {
            int dmg = rand() % 3 + 1;
            guardNPC.hp -= dmg;
            cout << ">> Вы нанесли " << dmg << " урона стражнику!\n";
            if (guardNPC.hp <= 0) break;

            int guardDmg = rand() % 2 + 1;
            player.hp -= guardDmg;
            cout << ">> Стражник нанес вам " << guardDmg << " урона!\n";
        }
        else if (action == 2) {
            cout << ">> Вы защищаетесь.\n";
            if (rand() % 2 == 0) {
                cout << ">> Стражник промахнулся!\n";
            }
            else {
                player.hp -= 1;
                cout << ">> Стражник нанес вам 1 урон сквозь защиту.\n";
            }
        }
        else if (action == 3) {
            if (rand() % 2 == 0) {
                cout << ">> Вы успешно сбежали!\n";
                return;
            }
            else {
                cout << ">> Побег не удался! Стражник атакует.\n";
                player.hp -= 2;
            }
        }

        if (player.hp <= 0) {
            cout << ">> Вы погибли в бою...\n";
            exit(0);
        }
    }

    if (guardNPC.hp <= 0) {
        cout << ">> Вы победили стражника!\n";
        game.guardDefeated = true;
        player.gold += 5;
        cout << ">> Получено 5 золота.\n";
    }
}

// ─────────────────────────────────────────────
// ОБНОВЛЕНИЕ NPC И МИРА
// ─────────────────────────────────────────────
void UpdateGuard() {
    if (game.guardDefeated) return;

    if (guardNPC.state == ATTACK) {
        if (player.currentLoc == guardNPC.currentLoc) {
            cout << ">> [Стражник атакует! Начинается бой!]\n";
            StartCombat();
            guardNPC.state = RETURN;
            return;
        }
        else {
            guardNPC.state = RETURN;
        }
    }

    switch (guardNPC.state) {
    case PATROL: {
        int nextTarget = guardNPC.movingToB ? guardNPC.pointB : guardNPC.pointA;
        if (guardNPC.currentLoc == nextTarget) {
            guardNPC.movingToB = !guardNPC.movingToB;
            nextTarget = guardNPC.movingToB ? guardNPC.pointB : guardNPC.pointA;
        }
        guardNPC.currentLoc = nextTarget;

        if (player.currentLoc == guardNPC.currentLoc) {
            guardNPC.state = SUSPICION;
            guardNPC.turnsInState = 0;
            cout << ">> [Стражник заметил вас!]\n";
        }
        break;
    }
    case SUSPICION: {
        guardNPC.turnsInState++;
        if (player.currentLoc == guardNPC.currentLoc) {
            guardNPC.state = ATTACK;
            guardNPC.turnsInState = 0;
            cout << ">> [Стражник перешел в Атаку!]\n";
        }
        else if (guardNPC.turnsInState > 3) {
            guardNPC.state = RETURN;
        }
        break;
    }
    case RETURN: {
        guardNPC.currentLoc = guardNPC.pointA;
        guardNPC.state = PATROL;
        cout << ">> [Стражник вернулся на пост.]\n";
        break;
    }
    }
}

void ProcessTurn() {
    player.turnsSinceEat++;
    if (player.turnsSinceEat >= 10) {
        player.hunger = 10;
        player.hp -= 1;
        cout << ">> [ГОЛОД] Вы теряете 1 HP.\n";
        if (player.hp <= 0) exit(0);
    }
    else {
        player.hunger = player.turnsSinceEat;
    }
    UpdateGuard();
}

// Вывод меню перемещения (без дублирования описания локации)
void ShowTravelOptions() {
    Location& current = world[player.currentLoc];
    cout << "Куда идти?\n";
    for (int nextId : current.connections) {
        int doorIdx = -1;
        if (nextId == 2) doorIdx = 0;
        if (nextId == 5) doorIdx = 1;
        if (nextId == 9) doorIdx = 2;

        string doorStatus = "";
        if (doorIdx != -1) {
            doorStatus = (doors[doorIdx].state == OPEN) ? " [Открыто]" : " [Заперто]";
        }
        cout << " -> [" << nextId << "] " << world[nextId].name << doorStatus << "\n";
    }
}

// ─────────────────────────────────────────────
// ГЛАВНЫЙ ЦИКЛ
// ─────────────────────────────────────────────
void GameLoop() {
    // При старте игры показываем локацию один раз
    ShowCurrentLocation();

    while (true) {
        ShowStatus();
        cout << "\nДействия:\n";
        cout << "1. Идти\n";
        cout << "2. Взаимодействовать (Торговец / Дверь)\n";
        cout << "3. Инвентарь\n";
        cout << "4. Осмотреться\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";

        int action; cin >> action;

        if (action == 0) break;

        if (action == 1) {
            ShowTravelOptions();
            cout << "Введите ID локации: ";
            int choice; cin >> choice;
            bool found = false;
            for (int nextId : world[player.currentLoc].connections) {
                if (nextId == choice) {
                    found = true;
                    int doorIdx = -1;
                    if (choice == 2) doorIdx = 0;
                    if (choice == 5) doorIdx = 1;
                    if (choice == 9) doorIdx = 2;

                    if (doorIdx != -1 && doors[doorIdx].state == CLOSED) {
                        cout << "\n[!] Дверь заперта.\n";
                        break;
                    }
                    player.currentLoc = choice;
                    ProcessTurn();
                    // Показываем новую локацию только при переходе!
                    ShowCurrentLocation();
                    break;
                }
            }
            if (!found) cout << "\n[!] Нет пути в эту локацию.\n";
        }
        else if (action == 2) {
            if (player.currentLoc == 0) {
                cout << "1. Поговорить с торговцем\n2. Открыть дверь\nВыбор: ";
                int sub; cin >> sub;
                if (sub == 1) {
                    TalkToMerchant();
                    ProcessTurn();
                }
                else if (sub == 2) {
                    cout << "ID двери (0 или 1): "; int d; cin >> d;
                    if (d == 0 || d == 1) {
                        bool opened = false;
                        for (int i = 0; i < (int)inventory.size(); i++) {
                            if (inventory[i].type == "key" && inventory[i].id == doors[d].requiredKeyId) {
                                doors[d].state = OPEN;
                                cout << ">> Дверь открыта!\n";
                                opened = true;
                                ProcessTurn();
                                break;
                            }
                        }
                        if (!opened) cout << ">> Заперто. Нужен ключ.\n";
                    }
                }
            }
            else {
                cout << ">> Здесь не с кем говорить и нечего открывать.\n";
            }
        }
        else if (action == 3) {
            cout << "\nИнвентарь:\n";
            if (inventory.empty()) cout << " (пусто)\n";
            for (int i = 0; i < (int)inventory.size(); i++)
                cout << i << ". " << inventory[i].name << "\n";

            cout << "Использовать предмет? (введите номер или -1 для отмены): ";
            int invId; cin >> invId;
            if (invId >= 0 && invId < (int)inventory.size()) {
                if (inventory[invId].type == "food" || inventory[invId].type == "potion") {
                    player.hunger = 0;
                    player.turnsSinceEat = 0;
                    cout << ">> Вы использовали " << inventory[invId].name << ". Сытость восстановлена.\n";
                    if (player.hp < player.maxHp) player.hp += 2; // Зелья/еда лечат
                    inventory.erase(inventory.begin() + invId);
                    ProcessTurn();
                }
                else {
                    cout << ">> Этот предмет нельзя использовать сейчас.\n";
                }
            }
        }
        else if (action == 4) {
            ShowCurrentLocation();
        }
    }
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    srand(time(0));
    InitWorld();
    GameLoop();
    return 0;
}
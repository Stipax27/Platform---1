#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Обьявление данных
struct Cell {
    int number;
    string name;
    string desc;
    string branch;
    int level;
    int price;
};

vector<Cell> tree;
vector<bool> bought;   // куплена ли способность
vector<bool> open_;    // можно ли её купить

int money = 15;
// Инициализация данных
void TreeInit() {
    tree.push_back({ 1,"damage bust","Increases damage after evasion", "base",1, 1 });

    tree.push_back({ 2,"Additional health","Adds 10 HP to the hero", "HP",2, 1 });
    tree.push_back({ 3,"Skillful Parry","You gracefully parry the enemy's attack and turn their own damage back against them.", "Dodge",2, 1 });
    tree.push_back({ 4,"Compressed air domain","Creates an air sphere that knocks enemies off their feet", "Mag",2, 1 });
    tree.push_back({ 5,"A_kettlebell in_one's_trousers","Increased damage dealt to enemies", "Dmg",2, 1 });

    tree.push_back({ 6,"Vampiric Aura","When dealing damage to enemies, a portion of that damage heals the hero.", "HP",3, 1 });
    tree.push_back({ 7,"Death Pact","If a hero takes a critical hit, they do not die; instead, they recover 30% of their health.", "HP",3, 1 });

    tree.push_back({ 8,"Baast's Dash","After the dash, a phantom of a panther travels along the dash path, dealing damage to enemies.", "Dodge",3, 1 });
    tree.push_back({ 9,"The Hyena's Masochism","If an enemy hits the hero, the next attack against the hero has a 50% chance to miss.", "Dodge",3, 1 });

    tree.push_back({ 10,"Singularity","Creates a region of strong gravity", "Mag",3, 1 });
    tree.push_back({ 11,"Merlin's beard","Absorbs hero-buffing magic from enemies", "Mag",3, 1 });

    tree.push_back({ 12,"A Winning Charge","A charging strike that deals colossal damage", "Dmg",3, 1 });
    tree.push_back({ 13,"Traumatic brain injury","A powerful blow that leaves enemies concussed", "Dmg",3, 1 });

    tree.push_back({ 14,"Juggernaut","For each enemy under a crowd-control effect, you gain health equal to 2.5%", "HP",4, 2 });
    tree.push_back({ 15,"Breakthrough of Death","Killing an enemy after taking fatal damage restores 100% of your health and grants temporary invisibility", "HP+Dodge",4, 2 });
    tree.push_back({ 16,"Gravitational Wound","Upon taking damage, a small flash occurs that draws in enemies.", "Mag+Dodge",4, 2 });
    tree.push_back({ 17,"Astral Explosion","A charged strike knocks the astral body out of an enemy, who then takes damage.", "Mag+Dmg",4, 2 });
    tree.push_back({ 18,"Lithospheric fault","A combo of ground-based strikes that launch enemies into the air and deal massive damage.", "Dmg",3, 2 });

    bought.assign(tree.size(), false);
    open_.assign(tree.size(), false);
    open_[0] = true;   // первая способность открыта сразу
}

// Проверка: доступна ли способность i для покупки?
// Уровень 1 открыт всегда.
// Иначе ищем купленную способность уровня i-1 с общей частью ветки.
bool IsOpen(int i) {
    if (tree[i].level == 1) return true;

    for (int j = 0; j < (int)tree.size(); j++) {
        if (!bought[j]) continue;                          // пропускаем некупленные
        if (tree[j].level != tree[i].level - 1) continue;  // нужен строго предыдущий уровень

        // Полное совпадение названия ветки
        if (tree[j].branch == tree[i].branch) return true;

        // Для составных веток вида "HP+Dodge" достаточно совпадения любой части
        if (tree[i].branch.find("HP") != string::npos && tree[j].branch.find("HP") != string::npos) return true;
        if (tree[i].branch.find("Dodge") != string::npos && tree[j].branch.find("Dodge") != string::npos) return true;
        if (tree[i].branch.find("Mag") != string::npos && tree[j].branch.find("Mag") != string::npos) return true;
        if (tree[i].branch.find("Dmg") != string::npos && tree[j].branch.find("Dmg") != string::npos) return true;
        if (tree[i].branch.find("base") != string::npos && tree[j].branch.find("base") != string::npos) return true;
    }
    return false;
}
// Таблица Древа
void ShowTree() {
    cout << "\n============================== SKILL TREE ==============================\n";
    cout << "Money: " << money << "\n";
    cout << "  # | Status   | Name                           | Branch   | Lvl | Price\n";
    cout << "----+----------+--------------------------------+----------+-----+------\n";

    for (int i = 0; i < (int)tree.size(); i++) {
        string st;
        if (bought[i])       st = "[BOUGHT]";   // уже куплена
        else if (IsOpen(i))  st = "[OPEN]  ";   // можно купить
        else                 st = "[LOCKED]";   // закрыта

        cout << setw(2) << right << tree[i].number << " | "
            << setw(8) << left << st
            << " | "
            << setw(30) << left << tree[i].name.substr(0, 29) // Обрезаем, если имя слишком длинное
            << " | "
            << setw(8) << left << tree[i].branch
            << " | "
            << setw(3) << right << tree[i].level
            << " | "
            << setw(5) << right << tree[i].price << "\n";
    }
    cout << "=========================================================================\n";
}
// Логика древа
void TreeSystem() {
    int choice;
    while (true) {
        cout << "\n1. Show tree\n2. Buy ability\n3. Show description\n4. Gain +2 coins\n0. Exit\nChoice: ";
        cin >> choice;

        if (choice == 0) break;   // выход из меню

        if (choice == 1) {
            // Показать всё дерево
            ShowTree();
        }
        else if (choice == 2) {
            // Покупка способности
            ShowTree();
            cout << "Ability number: ";
            int n; cin >> n;
            int i = n - 1;

            if (n < 1 || n >(int)tree.size()) {
                cout << "! No ability with that number.\n"; // нет такого номера
            }
            else if (bought[i]) {
                cout << "! Already purchased.\n"; // уже куплено
            }
            else if (!IsOpen(i)) {
                cout << "! Locked. Buy an ability of the previous level in this branch first.\n"; // закрыто
            }
            else if (money < tree[i].price) {
                cout << "! Not enough money (need " << tree[i].price << ").\n"; // не хватает денег
            }
            else {
                //списываем деньги и отмечаем покупку
                money -= tree[i].price;
                bought[i] = true;
                cout << ">> Purchased: " << tree[i].name << "\n";
                cout << ">> " << tree[i].desc << "\n";
                cout << ">> Money left: " << money << "\n";
            }
        }
        else if (choice == 3) { // Просмотр описания

            cout << "Ability number: ";
            int n; cin >> n;
            if (n < 1 || n >(int)tree.size()) {
                cout << "! No ability with that number.\n";
            }
            else {
                int i = n - 1;
                cout << "\n" << tree[i].name << " (#" << tree[i].number << ")\n";
                cout << "Branch: " << tree[i].branch << " | Level: " << tree[i].level
                    << " | Price: " << tree[i].price << "\n";
                cout << tree[i].desc << "\n";
            }
        }
        else if (choice == 4) {
            // Тестовая награда для проверки прогресса
            money += 2;
            cout << ">> +2 coins. Now: " << money << "\n";
        }
        else {
            cout << "! Invalid option.\n";   // неверный пункт меню
        }
    }
}

int main() {
    srand(time(0));
    TreeInit();       // загружаем базу способностей
    TreeSystem();     // запускаем меню
    return 0;
}
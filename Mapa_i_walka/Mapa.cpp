#include "Mapa.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <memory>
#include <random>

namespace {
    int roll_die(int sides) {
        if (sides <= 0) return 0;
        static std::mt19937 rng{ std::random_device{}() };
        std::uniform_int_distribution<int> dist(1, sides);
        return dist(rng);
    }

    int stat_mod(int stat) {
        return (stat - 10) / 2;
    }
}

bool Entity::is_alive() const {
    return hp > 0;
}

int Entity::get_hp() const {
    return hp;
}

int Entity::get_max_hp() const {
    return max_hp;
}

int Entity::take_damage(int amount) {
    if (amount <= 0 || hp <= 0) return 0;
    int actual = std::min(hp, amount);
    hp -= actual;
    return actual;
}

int Entity::heal(int amount) {
    if (amount <= 0 || hp <= 0) return 0;
    int space = max_hp - hp;
    if (space <= 0) return 0;
    int actual = std::min(space, amount);
    hp += actual;
    return actual;
}

int Entity::attack(Entity& target, std::ostream* log) {
    if (!is_alive()) {
        if (log) *log << name << " nie mozna zaatakowac (nie zyje).\n";
        return 0;
    }
    if (!target.is_alive()) {
        if (log) *log << target.name << " juz nie zyje.\n";
        return 0;
    }

    int d20 = roll_die(20);
    int atk_bonus = stat_mod(agility);
    int target_ac = 10 + stat_mod(target.agility) + (target.defense / 4);

    bool crit = (d20 == 20);
    bool fumble = (d20 == 1);
    bool hit = crit || (!fumble && (d20 + atk_bonus >= target_ac));

    if (log) {
        *log << name << " atakuje " << target.name
            << " | rzut 1k20: " << d20
            << (atk_bonus >= 0 ? " +" : " ") << atk_bonus
            << " (vs prog " << target_ac << ")";
    }

    if (!hit) {
        if (log) *log << " -> PUDLO!\n";
        return 0;
    }

    int dmg_die = roll_die(6);
    int str_bonus = stat_mod(strength);
    int raw_dmg = dmg_die + str_bonus;
    if (crit) raw_dmg += roll_die(6);

    int reduced = raw_dmg - target.defense;
    int final_dmg = std::max(1, reduced);
    int dealt = target.take_damage(final_dmg);

    if (log) {
        *log << (crit ? " -> KRYT!" : " -> TRAFIENIE!")
            << " Kosci: 1k6(" << dmg_die << ")"
            << (crit ? " + premia_kryt" : "")
            << (str_bonus >= 0 ? " +" : " ") << str_bonus
            << " - pancerz(" << target.defense << ")"
            << " = " << dealt << " obr. (HP " << target.name
            << ": " << target.hp << "/" << target.max_hp << ")\n";
    }

    return dealt;
}

Mapa::Mapa(int w, int h) : width(w), height(h), grid(h, std::vector<Tile>(w)) {}

int Mapa::get_width() const {
    return width;
}

int Mapa::get_height() const {
    return height;
}

bool Mapa::is_inside(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

// Sprawdzenie czy umieszczenie przedmiotu jest możliwe
bool Mapa::can_place_item(int x, int y) const {
    return is_inside(x, y) && grid[y][x].type != TileType::Wall;
}

// Sprawdzenie czy umieszczenie istoty jest możliwe
bool Mapa::can_place_entity(int x, int y) const {
    return is_inside(x, y) && grid[y][x].type != TileType::Wall && grid[y][x].entity == nullptr;
}

// Umieszczenie przedmiotu na podanym miejscu
bool Mapa::place_item(int x, int y, const Item& item) {
    if (can_place_item(x, y)) {
        grid[y][x].items.push_back(item);
        return true;
    }
    return false;
}

// Umieszczenie istoty na podanym miejscu
bool Mapa::place_entity(int x, int y, std::shared_ptr<Entity> entity) {
    if (can_place_entity(x, y)) {
        grid[y][x].entity = entity;
        return true;
    }
    return false;
}

// Usunięcie przedmiotu z podanego miejsca
bool Mapa::remove_item(int x, int y, const std::string & itemName) {
    if (!is_inside(x, y)) return false;
    auto& items = grid[y][x].items;
    auto it = std::remove_if(items.begin(), items.end(), [&itemName](const Item& i) {
        return i.name == itemName;
    });

    if (it != items.end()) {
        items.erase(it, items.end());
        return true;
    }
    return false;
}

// Usunięcie istoty z podanego miejsca
bool Mapa::remove_entity(int x, int y) {
    if (is_inside(x, y) && grid[y][x].entity != nullptr) {
        grid[y][x].entity = nullptr;
        return true;
    }
    return false;
}

// Przemieszczenie istoty z (fromX, fromY) na (toX, toY)
bool Mapa::move_entity(int fromX, int fromY, int toX, int toY) {
    if (!is_inside(fromX, fromY) || !is_inside(toX, toY)) return false;
    auto ent = grid[fromY][fromX].entity;
    if (ent == nullptr) return false;
    if (!can_place_entity(toX, toY)) return false;

    grid[fromY][fromX].entity = nullptr;
    grid[toY][toX].entity = ent;
    return true;
}

// Przemieszczenie konkretnego przedmiotu
bool Mapa::move_item(int fromX, int fromY, int toX, int toY, const std::string& itemName) {
    if (!is_inside(fromX, fromY) || !is_inside(toX, toY)) return false;
    if (!can_place_item(toX, toY)) return false;

    auto& srcItems = grid[fromY][fromX].items;
    auto it = std::find_if(srcItems.begin(), srcItems.end(), [&itemName](const Item& i) {
        return i.name == itemName;
    });
    if (it == srcItems.end()) return false;

    Item moved = *it;
    srcItems.erase(it);
    grid[toY][toX].items.push_back(moved);
    return true;
}

// Informacja o konkretnym polu
void Mapa::print_tile_info(int x, int y) const {
    if (!is_inside(x, y)) {
        std::cout << "Poza zakresem mapy (" << x << ", " << y << ").\n";
        return;
    }

    const auto& tile = grid[y][x];
    char tChar = static_cast<char>(tile.type);
    std::cout << "Informacja o polu (" << x << ", " << y << ") [Teren: " << tChar << "]\n";
    if (tile.entity != nullptr) {
        std::cout << "  Istota: " << tile.entity->name
            << " (Symbol: " << tile.entity->symbol
            << ", HP: " << tile.entity->hp << ")\n";
    }
    else std::cout << "  Istota: brak\n";

    if (!tile.items.empty()) {
        std::cout << "  Przedmioty (" << tile.items.size() << "):\n";
        for (const auto& item : tile.items) {
            std::cout << "    - " << item.name << " (Symbol: " << item.symbol << ")\n";
        }
    }
    else std::cout << "  Przedmioty: brak\n";
}

// Spis istot i przedmiotów na mapie w postaci raportu tekstowego
std::string Mapa::generate_report() const {
    std::ostringstream report;
    report << "Raport stanu mapy (" << width << "x" << height << ")\n";
        
    bool anyObject = false;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const auto& tile = grid[y][x];
            if (tile.entity != nullptr || !tile.items.empty()) {
                anyObject = true;
                report << "Wspolrzedne (" << x << ", " << y << "):\n";

                if (tile.entity != nullptr) {
                    report << " [Istota] " << tile.entity->name
                            << " (Symbol: " << tile.entity->symbol
                            << ", HP: " << tile.entity->hp << ")\n";
                }

                for (const auto& item : tile.items) {
                    report << " [Przedmiot] " << item.name
                            << " (Symbol: " << item.symbol << ")\n";
                }
            }
        }
    }
    if (!anyObject) report << "Brak istot i przedmiotow na mapie.\n";
        
    return report.str();
}

// Konstruowanie pustej mapy z zadanego typu pola
void Mapa::create_empty(int w, int h, TileType default_type) {
    if (w <= 0 || h <= 0) return;
    width = w;
    height = h;
    grid = std::vector<std::vector<Tile>>(height, std::vector<Tile>(width, Tile{ default_type, {}, nullptr }));
}

// Zamiana rodzaju podanego pola (scenografia)
bool Mapa::set_tile_type(int x, int y, TileType type) {
    if (!is_inside(x, y)) return false;
    grid[y][x].type = type;
    return true;
}

// Wczytywanie nowej mapy z pliku tekstowego
bool Mapa::load_from_file(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    std::string line;
    std::vector<std::string> lines;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) lines.push_back(line);
    }

    if (lines.empty()) return false;

    height = static_cast<int>(lines.size());
    width = 0;
    for (const auto& l : lines) {
        if (static_cast<int>(l.size()) > width) {
            width = static_cast<int>(l.size());
        }
    }

    grid.assign(height, std::vector<Tile>(width));
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            char c = (x < static_cast<int>(lines[y].size())) ? lines[y][x] : '.';
            if (c == '#') grid[y][x].type = TileType::Wall;
            else if (c == '+') grid[y][x].type = TileType::Door;
            else grid[y][x].type = TileType::Floor;
        }
    }
    return true;
}

void Mapa::display() const {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const auto& tile = grid[y][x];
            if (tile.entity != nullptr) std::cout << tile.entity->symbol;
            else if (!tile.items.empty()) std::cout << tile.items.back().symbol;
            else std::cout << static_cast<char>(tile.type);
        }
        std::cout << "\n";
    }
}

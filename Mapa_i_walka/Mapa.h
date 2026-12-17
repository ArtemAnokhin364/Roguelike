#pragma once

#include <vector>
#include <string>
#include <memory>
#include <iosfwd>

struct Item {
    std::string name;
    char symbol;
};

struct Entity {
    std::string name;
    char symbol;
    int hp;
    
    int max_hp = 100;
    int strength = 10;
    int agility = 10;
    int defense = 0;

    bool is_alive() const;
    int get_hp() const;
    int get_max_hp() const;

    int take_damage(int amount);
    int heal(int amount);

    // Rozpatruje jeden atak tej istoty na cel 'target'
    // Zwraca zadane obrażenia (0 w przypadku chybienia lub braku życia)
    int attack(Entity& target, std::ostream* log = nullptr);
};

enum class TileType {
    Floor = '.',
    Wall = '#',
    Door = '+'
};

struct Tile {
    TileType type = TileType::Floor;
    std::vector<Item> items;
    std::shared_ptr<Entity> entity = nullptr;

    bool is_walkable() const {
        return type != TileType::Wall && entity == nullptr;
    }
};

class Mapa {
private:
    int width;
    int height;
    std::vector<std::vector<Tile>> grid;

public:
    Mapa(int w = 10, int h = 10);

    int get_width() const;
    int get_height() const;

    bool is_inside(int x, int y) const;

    // Sprawdzenie czy umieszczenie przedmiotu jest możliwe
    bool can_place_item(int x, int y) const;

    // Sprawdzenie czy umieszczenie istoty jest możliwe
    bool can_place_entity(int x, int y) const;

    // Umieszczenie przedmiotu na podanym miejscu
    bool place_item(int x, int y, const Item& item);

    // Umieszczenie istoty na podanym miejscu
    bool place_entity(int x, int y, std::shared_ptr<Entity> entity);

    // Usunięcie przedmiotu z podanego miejsca
    bool remove_item(int x, int y, const std::string& itemName);

    // Usunięcie istoty z podanego miejsca
    bool remove_entity(int x, int y);

    // Przemieszczenie istoty z (fromX, fromY) na (toX, toY)
    bool move_entity(int fromX, int fromY, int toX, int toY);

    // Przemieszczenie konkretnego przedmiotu
    bool move_item(int fromX, int fromY, int toX, int toY, const std::string& itemName);

    // Informacja o konkretnym polu
    void print_tile_info(int x, int y) const;

    // Spis istot i przedmiotów na mapie w postaci raportu tekstowego
    std::string generate_report() const;

    // Konstruowanie pustej mapy z zadanego typu pola
    void create_empty(int w, int h, TileType default_type = TileType::Floor);

    // Zamiana rodzaju podanego pola (scenografia)
    bool set_tile_type(int x, int y, TileType type);

    // Wczytywanie nowej mapy z pliku tekstowego
    bool load_from_file(const std::string& filename);

    void display() const;
};

#include "Mapa.h"
#include "Tests.h"

#include <iostream>
#include <memory>

int main()
{
    run_automated_tests();
    run_combat_tests_and_reports();

    Mapa m;

    // Pusta mapa z podłogą, wstawienie ścian i drzwi
    m.create_empty(10, 5, TileType::Floor);
    for (int x = 0; x < 10; ++x) {
        m.set_tile_type(x, 0, TileType::Wall);
        m.set_tile_type(x, 4, TileType::Wall);
    }
    m.set_tile_type(4, 4, TileType::Door);
    m.place_entity(2, 2, std::make_shared<Entity>(Entity{ "Duch", '@', 100 }));
    m.place_item(5, 2, Item{ "Klucz", '?' });

    char mode;
    std::cout << "Uruchomic interaktywne menu? (t/n): ";
    if (std::cin >> mode && (mode == 't' || mode == 'T' || mode == 'y' || mode == 'Y')) run_interactive_menu(m);
    else {
        std::cout << "\nStan koncowy mapy:\n";
        m.display();
        std::cout << "\n" << m.generate_report();
    }

    return 0;
}

#include "Tests.h"
#include "MonsterLibrary.h"

#include <iostream>
#include <string>
#include <memory>
#include <cassert>
#include <sstream>
#include <iomanip>

std::string simulate_single_duel_report(Entity a, Entity b, int max_rounds) {
    std::ostringstream out;
    out << "Raport pojedynczego starcia: " << a.name << " vs " << b.name << " \n";
    out << "Start: " << a.name << " [HP " << a.hp << "/" << a.max_hp
        << ", STR " << a.strength << ", AGI " << a.agility << ", DEF " << a.defense << "] | "
        << b.name << " [HP " << b.hp << "/" << b.max_hp
        << ", STR " << b.strength << ", AGI " << b.agility << ", DEF " << b.defense << "]\n\n";

    int round = 0;
    while (a.is_alive() && b.is_alive() && round < max_rounds) {
        ++round;
        out << "Tura " << round << "\n";

        bool a_first = (a.agility >= b.agility);
        if (a_first) {
            a.attack(b, &out);
            if (b.is_alive()) b.attack(a, &out);
        }
        else {
            b.attack(a, &out);
            if (a.is_alive()) a.attack(b, &out);
        }
    }

    out << "\nWynik: ";
    if (a.is_alive() && !b.is_alive()) {
        out << "Wygrywa " << a.name << " (pozostalo " << a.hp << "/" << a.max_hp << " HP) w " << round << " turach.\n";
    }
    else if (b.is_alive() && !a.is_alive()) {
        out << "Wygrywa " << b.name << " (pozostalo " << b.hp << "/" << b.max_hp << " HP) w " << round << " turach.\n";
    }
    else {
        out << "Remis / limit tur (" << max_rounds << ") | "
            << a.name << ": " << a.hp << " HP, " << b.name << ": " << b.hp << " HP.\n";
    }
    return out.str();
}

std::string run_combat_benchmark(const std::string& matchup_name, Entity templateA, Entity templateB, int battles, int max_rounds) {
    int winsA = 0;
    int winsB = 0;
    int draws = 0;
    long long total_rounds = 0;
    long long sum_winner_hp = 0;

    for (int i = 0; i < battles; ++i) {
        Entity a = templateA;
        Entity b = templateB;
        int rounds = 0;

        while (a.is_alive() && b.is_alive() && rounds < max_rounds) {
            ++rounds;
            if (a.agility >= b.agility) {
                a.attack(b, nullptr);
                if (b.is_alive()) b.attack(a, nullptr);
            }
            else {
                b.attack(a, nullptr);
                if (a.is_alive()) a.attack(b, nullptr);
            }
        }

        total_rounds += rounds;
        if (a.is_alive() && !b.is_alive()) {
            ++winsA;
            sum_winner_hp += a.hp;
        }
        else if (b.is_alive() && !a.is_alive()) {
            ++winsB;
            sum_winner_hp += b.hp;
        }
        else {
            ++draws;
        }
    }

    double win_rate_a = (battles > 0) ? (100.0 * winsA / battles) : 0.0;
    double win_rate_b = (battles > 0) ? (100.0 * winsB / battles) : 0.0;
    double draw_rate = (battles > 0) ? (100.0 * draws / battles) : 0.0;
    double avg_rounds = (battles > 0) ? (static_cast<double>(total_rounds) / battles) : 0.0;
    int decisive = winsA + winsB;
    double avg_win_hp = (decisive > 0) ? (static_cast<double>(sum_winner_hp) / decisive) : 0.0;

    std::ostringstream out;
    out << std::fixed << std::setprecision(1);
    out << "[Symulacja: " << matchup_name << " | liczba walk: " << battles << "]\n"
        << " Zwyciestwa " << templateA.name << ": " << winsA << " (" << win_rate_a << "%)\n"
        << " Zwyciestwa " << templateB.name << ": " << winsB << " (" << win_rate_b << "%)\n"
        << " Remisy / limit tur:     " << draws << " (" << draw_rate << "%)\n"
        << " Srednia liczba tur:     " << avg_rounds << "\n"
        << " Srednie HP zwyciezcy:   " << avg_win_hp << "\n";
    return out.str();
}

void run_combat_tests_and_reports() {
    // 1. Asercje dla mechanik życia, ranienia, leczenia i ataku
    Entity fighter{ "Kowal", 'K', 100, 100, 16, 10, 4 };
    Entity dummy{ "Manekin", 'M', 50, 50, 8, 8, 0 };
    
    assert(fighter.is_alive());
    assert(fighter.get_hp() == 100);
    assert(fighter.get_max_hp() == 100);

    assert(fighter.take_damage(35) == 35);
    assert(fighter.get_hp() == 65);
    assert(fighter.is_alive());

    // Leczenie nie może przekroczyć max_hp
    assert(fighter.heal(999) == 35);
    assert(fighter.get_hp() == 100);

    // Zejście poniżej 0 ustawia HP na 0 i oznacza brak życia
    assert(dummy.take_damage(999) == 50);
    assert(dummy.get_hp() == 0);
    assert(!dummy.is_alive());
    assert(dummy.heal(20) == 0); // Martwej istoty nie leczymy w tym modelu

    // 2. Przykładowy raport tekstowy pojedynczego starcia
    Entity kowal{ "Kowal", 'K', 110, 110, 16, 10, 4 };
    Entity zjawa{ "Zla Zjawa", 'Z', 95, 95, 14, 14, 2 };
    std::cout << simulate_single_duel_report(kowal, zjawa, 25) << "\n";

    // 3. Porównanie różnych postaci w serii walk (ocena sensowności balansu)
    Entity zielarka{ "Zielarka", 'W', 85, 85, 10, 16, 1 };
    Entity kleryk{ "Kleryk", 'C', 100, 100, 13, 12, 3 };

    std::cout << run_combat_benchmark("Kowal vs Zla Zjawa", kowal, zjawa, 500, 30);
    std::cout << run_combat_benchmark("Zielarka vs Zla Zjawa", zielarka, zjawa, 500, 30);
    std::cout << run_combat_benchmark("Kleryk vs Zla Zjawa", kleryk, zjawa, 500, 30);

    Entity starter_hero{ "Bohater", '@', 100, 100, 12, 12, 2 };

    for (int tier = 1; tier <= 5; ++tier) {
        auto group = MonsterLibrary::get_by_level(tier);
        for (const auto& entry : group) {
            std::string label = "[CR " + std::to_string(tier) + "] " +
                starter_hero.name + " vs " + entry.stats.name;
            std::cout << run_combat_benchmark(label, starter_hero, entry.stats, 500, 30);
        }
    }
}

// Prezentacja możliwości klasy Mapa w testach automatycznych
void run_automated_tests() {
    std::cout << "Testy automatyczne klasy Mapa\n";

    Mapa m;
    m.create_empty(6, 4, TileType::Floor);
    assert(m.set_tile_type(3, 1, TileType::Wall));
    assert(!m.can_place_item(3, 1));
    assert(!m.can_place_entity(3, 1));

    auto hero = std::make_shared<Entity>(Entity{ "Bohater", '@', 120 });
    Item sword = { "Miecz", '/' };

    assert(m.place_entity(1, 1, hero));
    assert(!m.place_entity(1, 1, hero)); // Pole już zajęte
    assert(m.place_item(2, 1, sword));

    assert(m.move_entity(1, 1, 2, 1)); // wejście na pole z przedmiotem jest dozwolone
    assert(!m.move_entity(2, 1, 3, 1)); // wejście na ścianę zabronione
    assert(m.move_item(2, 1, 4, 2, "Miecz"));
    assert(m.remove_item(4, 2, "Miecz"));
    assert(m.remove_entity(2, 1));

    std::cout << "Wszystkie asertacje testowe przeszly pomyslnie!\n\n";
}

// Prosty interfejs tekstowy do interaktywnego testowania
void run_interactive_menu(Mapa& m) {
    int choice = -1;
    while (true) {
        std::cout << "\nInterfejs testowy mapy\n";
        m.display();
        std::cout << "1. Umiescic istote (x, y, nazwa, symbol, hp)\n";
        std::cout << "2. Przeniesc istote (fromX, fromY, toX, toY)\n";
        std::cout << "3. Umiescic przedmiot (x, y, nazwa, symbol)\n";
        std::cout << "4. Przeniesc przedmiot (fromX, fromY, toX, toY, nazwa)\n";
        std::cout << "5. Info o polu (x, y)\n";
        std::cout << "6. Pelny raport tekstowy\n";
        std::cout << "0. Wyjscie\n";
        std::cout << "Wybor: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Niepoprawne wejscie.\n";
            continue;
        }

        if (choice == 0) break;

        if (choice == 1) {
            int x, y, hp;
            std::string name;
            char sym;
            std::cin >> x >> y >> name >> sym >> hp;
            auto ent = std::make_shared<Entity>(Entity{ name, sym, hp });
            std::cout << (m.place_entity(x, y, ent) ? "Umieszczono istote.\n" : "Nie mozna umiescic istoty.\n");
        }
        else if (choice == 2) {
            int fx, fy, tx, ty;
            std::cin >> fx >> fy >> tx >> ty;
            std::cout << (m.move_entity(fx, fy, tx, ty) ? "Przeniesiono istote.\n" : "Nie udalo sie przeniesc istoty.\n");
        }
        else if (choice == 3) {
            int x, y;
            std::string name;
            char sym;
            std::cin >> x >> y >> name >> sym;
            std::cout << (m.place_item(x, y, Item{ name, sym }) ? "Umieszczono przedmiot.\n" : "Nie mozna umiescic przedmiotu.\n");
        }
        else if (choice == 4) {
            int fx, fy, tx, ty;
            std::string name;
            std::cin >> fx >> fy >> tx >> ty >> name;
            std::cout << (m.move_item(fx, fy, tx, ty, name) ? "Przeniesiono przedmiot.\n" : "Nie udalo sie przeniesc przedmiotu.\n");
        }
        else if (choice == 5) {
            int x, y;
            std::cin >> x >> y;
            m.print_tile_info(x, y);
        }
        else if (choice == 6) std::cout << "\n" << m.generate_report();
        else std::cout << "Nieznana opcja.\n";
    }
}

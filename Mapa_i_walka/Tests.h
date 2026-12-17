#pragma once

#include "Mapa.h"
#include <string>

// Prezentacja możliwości klasy Mapa w testach automatycznych
void run_automated_tests();

// Prosty interfejs tekstowy do interaktywnego testowania
void run_interactive_menu(Mapa& m);

std::string simulate_single_duel_report(Entity a, Entity b, int max_rounds = 20);
std::string run_combat_benchmark(const std::string& matchup_name, Entity templateA, Entity templateB, int battles = 500, int max_rounds = 30);
void run_combat_tests_and_reports();

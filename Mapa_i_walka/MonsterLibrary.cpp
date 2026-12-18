#include "MonsterLibrary.h"
#include <stdexcept>

const std::vector<MonsterEntry>& MonsterLibrary::get_all() {
	static const std::vector<MonsterEntry> monsters = {
		// Poziom 1: niegroźny samotnie, groźny w dużej grupie
		{ 1, "bledny_ognik", "Samotnie niegrozny; grozny w duzej grupie",
		Entity{ "Bledny Ognik", 'o', 25, 25, 5, 10, 0 } },
		{ 1, "szczur_piwniczny", "Slaby pojedynczo; grozny w licznej grupie",
		Entity{ "Szczur Piwniczny", 'r', 30, 30, 6, 11, 0 } },

		// Poziom 2: samotnie raczej przegrywa, ale zadaje znacząca krzywdę
		{ 2, "zblakany_wiesniak", "Raczej przegrywa 1:1, ale potrafi mocno zranic",
		Entity{ "Zblakany Wiesniak", 'v', 65, 65, 11, 9, 1 } },
		{ 2, "mglowy_szkodnik", "Zwykle ulega 1:1, zadaje odczuwalne obrazenia",
		Entity{ "Mglowy Szkodnik", 's', 60, 60, 12, 12, 1 } },

		// Poziom 3: równy początkującemu bohaterowi (~50% szans 1:1)
		{ 3, "zla_zjawa", "Rownorzedny przeciwnik (~50% szans 1:1)",
		Entity{ "Zla Zjawa", 'Z', 95, 95, 12, 12, 2 } },
		{ 3, "lesny_stalker", "Wyrownany pojedynek 1:1 z poczatkujacym bohaterem",
		Entity{ "Lesny Stalker", 'L', 90, 90, 13, 13, 2 } },

		// Poziom 4: ogromne zagrożenie, czasem do pokonania przy szczęściu / ostrożności
		{ 4, "upiorny_straznik", "Ogromne zagrozenie; rzadko do pokonania na starcie",
		Entity{ "Upiorny Straznik", 'G', 140, 140, 16, 11, 4 } },
		{ 4, "krwawy_pasterz", "Bardzo niebezpieczny; wymaga szczescia i ostroznosci",
		Entity{ "Krwawy Pasterz", 'P', 135, 135, 17, 10, 4 } },

		// Poziom 5: brak szans na starcie, do pokonania po rozwoju postaci
		{ 5, "wladca_mgly", "Brak szans na starcie; wymaga rozwoju postaci",
		Entity{ "Wladca Mgly", 'M', 240, 240, 22, 16, 7 } },
		{ 5, "nocny_koszmar", "Ekstremalne zagrozenie; dopiero po wzmocnieniu bohatera",
		Entity{ "Nocny Koszmar", 'N', 220, 220, 24, 15, 6 } }
	};
	return monsters;
}

std::vector<MonsterEntry> MonsterLibrary::get_by_level(int level) {
	std::vector<MonsterEntry> result;
	for (const auto& m : get_all()) {
		if (m.challenge_level == level) {
			result.push_back(m);
		}
	}
	return result;
}

Entity MonsterLibrary::spawn(const std::string& id) {
	for (const auto& m : get_all()) {
		if (m.id == id) return m.stats;
	}
	throw std::runtime_error("Nieznany identyfikator potwora: " + id);
}

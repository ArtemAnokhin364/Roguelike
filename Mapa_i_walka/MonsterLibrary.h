#pragma once
#include "Mapa.h"
#include <string>
#include <vector>

struct MonsterEntry {
	int challenge_level;		// 1 ... 5
	std::string id;
	std::string role_note;
	Entity stats;
};

class MonsterLibrary {
public:
	static const std::vector<MonsterEntry>& get_all();
	static std::vector<MonsterEntry> get_by_level(int level);
	static Entity spawn(const std::string& id);
};

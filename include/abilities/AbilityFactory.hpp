#ifndef ABILITIES_ABILITY_FACTORY_HPP
#define ABILITIES_ABILITY_FACTORY_HPP

#include <memory>
#include <string>
#include "abilities/IAbility.hpp"
#include "abilities/HealAbility.hpp"
#include "abilities/MeleeAbility.hpp"
#include "abilities/RangeAbility.hpp"
#include "abilities/TeleportAbility.hpp"

class World;

class AbilityFactory {
public:
	static std::shared_ptr<IAbility> Create(int type, World& world) {
		switch (type) {
			case 1: return std::make_shared<HealAbility>();
			case 2: return std::make_shared<MeleeAbility>(world);
			case 3: return std::make_shared<RangeAbility>(world);
			case 4: return std::make_shared<TeleportAbility>(world);
			default: return nullptr;
		}
	}
	
	static std::shared_ptr<IAbility> CreateByName(const std::string& name, World& world) {
		if (name == "Heal") return Create(1, world);
		if (name == "Melee Strike") return Create(2, world);
		if (name == "Range Attack") return Create(3, world);
		if (name == "Teleportation") return Create(4, world);
		return nullptr;
	}
};

#endif

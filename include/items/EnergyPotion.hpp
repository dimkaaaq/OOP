
#ifndef ITEMS_ENERGY_POTION_HPP
#define ITEMS_ENERGY_POTION_HPP

#include "items/IItem.hpp"

class EnergyPotion : public IItem {
public:
	static constexpr int kEnergyAmount = 40;
	static constexpr int kDuration = 3;
	
	void Use(Robot& target) override;
	ItemType GetType() const override { return ItemType::EnergyPotion; }
};

#endif

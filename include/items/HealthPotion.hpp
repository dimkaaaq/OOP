
#ifndef ITEMS_HEALTH_POTION_HPP
#define ITEMS_HEALTH_POTION_HPP

#include "items/IItem.hpp"

class HealthPotion : public IItem {
public:
	static constexpr int kHealAmount = 30;
	static constexpr int kDuration = 3;

	void Use(Robot& target) override;
	ItemType GetType() const override { return ItemType::HealthPotion; }
};

#endif

#ifndef ITEMS_ATTACK_POTION_HPP
#define ITEMS_ATTACK_POTION_HPP

#include "items/IItem.hpp"

class AttackPotion : public IItem {
public:
	static constexpr int kDuration = 3;

	void Use(Robot& target) override;
	ItemType GetType() const override { return ItemType::AttackPotion; }
};

#endif

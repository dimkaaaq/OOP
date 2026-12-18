
#ifndef ITEMS_IITEM_HPP
#define ITEMS_IITEM_HPP

class Robot;

enum class ItemType {
	HealthPotion,
	EnergyPotion,
	AttackPotion
};

class IItem {
public:
	virtual ~IItem() = default;
	virtual void Use(Robot& target) = 0;
	virtual ItemType GetType() const = 0;
};

#endif

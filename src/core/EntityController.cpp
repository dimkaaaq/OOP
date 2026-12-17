#include "core/EntityController.hpp"
#include <random>
#include "core/Field.hpp"
#include "core/Robot.hpp"
#include "core/World.hpp"
#include "core/Cell.hpp"

AbilityType EntityController::AbilityTypeForCommand(Commands command) {
	switch (command) {
		case Commands::Ability1: return AbilityType::Heal;
		case Commands::Ability2: return AbilityType::Melee;
		case Commands::Ability3: return AbilityType::Range;
		case Commands::Ability4: return AbilityType::Teleport;
		default: return AbilityType::Heal;
	}
}

bool EntityController::IsAbilityCommand(Commands command) {
	return command == Commands::Ability1 || command == Commands::Ability2 ||
			command == Commands::Ability3 || command == Commands::Ability4;
}

bool EntityController::IsMovementCommand(Commands command) {
	return command == Commands::Up || command == Commands::Down ||
			command == Commands::Left || command == Commands::Right;
}

EntityController::EntityController(World& world)
	: world_(world),
		vision_(world.GetField().GetWidth(), world.GetField().GetHeight()),
		rng_(std::random_device{}()) {}

void EntityController::ResetVision() {
	vision_.Reset();
}

void EntityController::SetVisionMap(const Vision& vision) {
	vision_ = vision;
}

void EntityController::UpdateVision() {
	Robot& player = world_.GetPlayer();
	if (player.IsAlive()) {
		vision_.Update(world_.GetX(&player), world_.GetY(&player), player.GetVision());
	}
}

TurnResult EntityController::PlayerTurn(const TurnCommand& turn_command) {
	message_.clear();
	world_.RemoveDeadEnemies();
	const Commands command = turn_command.type;

	if (command == Commands::ToggleView) return TurnResult::ViewChanged;
	if (command == Commands::SaveGame) return TurnResult::SaveRequested;
	if (command == Commands::LoadGame) return TurnResult::LoadRequested;
	if (command == Commands::ExitToMenu) return TurnResult::ExitRequested;
	if (command == Commands::Invalid) {
		message_ = "Неизвестная команда.";
		return TurnResult::NoAction;
	}

	Robot& player = world_.GetPlayer();
	const int health_before = player.GetHealth();
	player.ProcessStatusesStart();

	if (player.GetHealth() < health_before) {
		message_ = "Статус наносит урон: -" +
			std::to_string(health_before - player.GetHealth()) + " HP.";
	}

	TurnResult result = TurnResult::NoAction;

	if (!player.IsAlive()) {
		message_ = "Робот уничтожен действием статуса.";
		result = TurnResult::TurnTaken;
	} else if (command == Commands::Inventory) {
		result = HandleInventory(player, turn_command.item_index);
	} else if (IsAbilityCommand(command)) {
		result = UseAbilityByCommand(player, turn_command);
	} else if (IsMovementCommand(command)) {
		if (player.HasStatus(StatusType::Slow)) {
			message_ = "Замедление: перемещение недоступно.";
		} else if (TryMove(player, command)) {
			result = TurnResult::TurnTaken;
		}
	}

	player.ProcessStatusesEnd();
	return result;
}

TurnResult EntityController::HandleInventory(Robot& player, int item_index) {
	if (player.GetInventorySize() == 0) {
		message_ = "Инвентарь пуст.";
		return TurnResult::NoAction;
	}

	if (item_index < 0 || item_index >= player.GetInventorySize()) {
		message_ = "Неверный номер предмета.";
		return TurnResult::NoAction;
	}

	if (!player.UseItem(item_index)) return TurnResult::NoAction;

	message_ = "Предмет использован.";
	return TurnResult::TurnTaken;
}

TurnResult EntityController::UseAbilityByCommand(Robot& player, const TurnCommand& turn_command) {
	const Commands command = turn_command.type;
	if (!IsAbilityCommand(command)) return TurnResult::NoAction;

	const AbilityType type = AbilityTypeForCommand(command);
	const int index = player.FindAbilityIndex(type);

	if (index < 0) {
		message_ = "У вас нет этой способности.";
		return TurnResult::NoAction;
	}

	bool used = false;

	if (command == Commands::Ability3 || command == Commands::Ability4) {
		used = player.UseAbility(index, turn_command.target_dx, turn_command.target_dy);
	} else {
		used = player.UseAbility(index);
	}

	if (!used) {
		message_ = player.HasStatus(StatusType::Overload)
			? "Перегрузка заблокировала способность."
			: "Способность не сработала: проверьте энергию и цель.";

		return TurnResult::NoAction;
	}

	return TurnResult::TurnTaken;
}

void EntityController::EnemyTurn() {
	std::uniform_int_distribution<> chance(0, 9);

	for (Robot* enemy : world_.GetEnemies()) {
		if (!enemy->IsAlive()) continue;

		if (chance(rng_) <= 2 && enemy->GetAbilityCount() > 0) {
			const AbilityType ability_type = enemy->GetAbilityType(0);
			bool used = false;

			if (ability_type == AbilityType::Heal &&
				enemy->GetHealth() < enemy->GetMaxHealth()) {
				used = enemy->UseAbility(0);
			} else if (ability_type == AbilityType::Teleport) {
				std::uniform_int_distribution<> offset(-3, 3);
				used = enemy->UseAbility(0, offset(rng_), offset(rng_));
			}

			if (used) continue;
		}

		TryMove(*enemy, GetRandomDirection());
	}
}

void EntityController::RestoreEnergy() {
	Robot& player = world_.GetPlayer();

	if (player.IsAlive()) {
		player.RestoreEnergy(kEnergyRestoreAmount);
	}

	for (Robot* enemy : world_.GetEnemies()) {
		if (enemy->IsAlive()) {
			enemy->RestoreEnergy(kEnergyRestoreAmount);
		}
	}
}

bool EntityController::IsPlayerWin() const {
	for (const Robot* enemy : world_.GetEnemies()) {
		if (enemy->IsAlive()) return false;
	}

	return true;
}

bool EntityController::IsGameOver() const {
	return !world_.GetPlayer().IsAlive() || IsPlayerWin();
}

Commands EntityController::GetRandomDirection() {
	std::uniform_int_distribution<> distribution(0, 3);

	switch (distribution(rng_)) {
		case 0: return Commands::Up;
		case 1: return Commands::Down;
		case 2: return Commands::Left;
		default: return Commands::Right;
	}
}

bool EntityController::GetDelta(Commands direction, int& dx, int& dy) const {
	dx = 0;
	dy = 0;

	switch (direction) {
		case Commands::Up: dy = 1; return true;
		case Commands::Down: dy = -1; return true;
		case Commands::Left: dx = -1; return true;
		case Commands::Right: dx = 1; return true;
		default: return false;
	}
}

bool EntityController::CanStep(const Field& field, int x, int y, int steps_left, int& cost) const {
	if (!field.IsValidPosition(x, y) || !field.CanMoveTo(x, y)) return false;

	cost = field.GetCellPassability(x, y);
	return cost <= steps_left;
}

EntityController::StepResult EntityController::ApplyStep(
	Robot& robot, int x, int y, int cost, int& steps_left) {

	Robot* target = world_.GetRobotAt(x, y);

	if (target && target != &robot) {
		robot.Interact(*target, kHealAmount);
		return StepResult::Interacted;
	}

	world_.MoveRobot(&robot, x, y);
	steps_left -= cost;

	Cell& cell = world_.GetField().GetCellRef(x, y);
	const auto statuses = cell.GetStatuses();

	if (!statuses.empty()) {
		message_ = "Вы наступили на клетку с эффектом.";

		for (const auto& status : statuses) {
			robot.AddStatus(status->Clone());
		}

		cell.RemoveRandomStatus();
	}

	return StepResult::Moved;
}

bool EntityController::TryMove(Robot& robot, Commands direction) {
	if (robot.HasStatus(StatusType::Slow)) return false;

	int dx = 0;
	int dy = 0;

	if (!GetDelta(direction, dx, dy)) return false;

	const int start_x = world_.GetX(&robot);
	const int start_y = world_.GetY(&robot);

	int current_x = start_x;
	int current_y = start_y;
	int steps_left = robot.GetSpeed();

	const Field& field = world_.GetField();

	while (steps_left > 0) {
		const int next_x = current_x + dx;
		const int next_y = current_y + dy;
		int cost = 0;

		if (!CanStep(field, next_x, next_y, steps_left, cost)) break;

		if (ApplyStep(robot, next_x, next_y, cost, steps_left) == StepResult::Interacted) {
			return true;
		}

		current_x = next_x;
		current_y = next_y;
	}

	return world_.GetX(&robot) != start_x || world_.GetY(&robot) != start_y;
}

int EntityController::GetVision() const {
	return world_.GetPlayer().GetVision();
}

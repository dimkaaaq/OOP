#include "core/Cell.hpp"
#include <random>

Cell::Cell(bool passable, int passability)
	: passable_(passable), passability_(passability) {}

void Cell::AddStatus(std::shared_ptr<IStatus> status) {
	if (status) {
		statuses_.push_back(status);
	}
}

const std::vector<std::shared_ptr<IStatus>>& Cell::GetStatuses() const {
	return statuses_;
}

void Cell::RemoveRandomStatus() {
	if (statuses_.empty()) return;
	
	static thread_local std::mt19937 generator(std::random_device{}());
	std::uniform_int_distribution<size_t> distribution(0, statuses_.size() - 1);
	const size_t random_index = distribution(generator);
	statuses_.erase(statuses_.begin() + static_cast<std::ptrdiff_t>(random_index));
}

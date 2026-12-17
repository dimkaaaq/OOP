#include "core/Vision.hpp"
#include <algorithm>

Vision::Vision(int width, int height)
	: width_(width), height_(height),
		visible_(height, std::vector<bool>(width, false)),
		explored_(height, std::vector<bool>(width, false)) {}

void Vision::Reset() {
	for (auto& row : visible_) std::fill(row.begin(), row.end(), false);
	for (auto& row : explored_) std::fill(row.begin(), row.end(), false);
}

void Vision::Update(int px, int py, int radius) {
	for (auto& row : visible_) std::fill(row.begin(), row.end(), false);
	radius = std::max(0, radius);
	const long long radius_squared = static_cast<long long>(radius) * radius;

	for (int dx = -radius; dx <= radius; ++dx) {
		for (int dy = -radius; dy <= radius; ++dy) {
			if (static_cast<long long>(dx) * dx + static_cast<long long>(dy) * dy > radius_squared) continue;
			const int x = px + dx;
			const int y = py + dy;
			if (x < 0 || y < 0 || x >= width_ || y >= height_) continue;
			visible_[y][x] = true;
			explored_[y][x] = true;
		}
	}
}

bool Vision::IsVisible(int x, int y) const {
	return x >= 0 && y >= 0 && x < width_ && y < height_ && visible_[y][x];
}

bool Vision::IsExplored(int x, int y) const {
	return x >= 0 && y >= 0 && x < width_ && y < height_ && explored_[y][x];
}

void Vision::SetExplored(int x, int y, bool value) {
	if (x >= 0 && y >= 0 && x < width_ && y < height_) explored_[y][x] = value;
}

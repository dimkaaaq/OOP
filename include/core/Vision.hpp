#ifndef CORE_VISION_HPP
#define CORE_VISION_HPP

#include <vector>

class Vision {
public:
	Vision(int width, int height);
	void Update(int px, int py, int radius);
	void Reset();
	bool IsVisible(int x, int y) const;
	bool IsExplored(int x, int y) const;
	void SetExplored(int x, int y, bool value);
private:
	int width_;
	int height_;
	std::vector<std::vector<bool>> visible_;
	std::vector<std::vector<bool>> explored_;
};

#endif

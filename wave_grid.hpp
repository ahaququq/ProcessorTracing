#pragma once
#include <vector>

#include "types.hpp"
#include "math/vector_math.hpp"

class wave_grid {
private:
	struct spot {
		i32 value;
		i32 force;
		i32 velocity;
		i32 avg;
	};
	std::vector<spot> field;
	u32x2 size;
public:
	wave_grid(u32x2 _size);

	i32 max = 1;
	i32 min = -1;

	const spot& operator[](const u32x2& pos) const;
	      spot& operator[](const u32x2& pos);

	const spot& operator[](const f64x2& pos) const;
	      spot& operator[](const f64x2& pos);

	static wave_grid grid;

	void tick0();
	void tick1();
};

#include "raytracer.hpp"

#include "raylib.h"
#include "types.hpp"
#include "wave_grid.hpp"
#include "math/vector_math.hpp"

i32 width = 640;
i32 height = 640;

std::vector<color> render(i32 frame, i32 begin_x, i32 begin_y, i32 size_x, i32 size_y) {
	auto image = std::vector<color>(size_x * size_y);

	thread_local auto grid = wave_grid::grid;

	i32 i = 0;
	// for (i32 r = 0; r < 16; r++)
		for (auto &pixel : image) {
			pixel = {255, 127, 63, 255};
			i++;
			const i32 x = i % (size_x) + begin_x;
			const i32 y = i / (size_x) + begin_y;
			f64x2 pos = {
				x * 1.0 / width,
				y * 1.0 / height
			};
			const u8 positive = static_cast<u8>(
				std::max(std::min((+grid[pos].value - grid.min) * 255 / (grid.max - grid.min), 255), 0)
			);
			const u8 negative = static_cast<u8>(
				std::max(std::min((-grid[pos].value - grid.min) * 255 / (grid.max - grid.min), 255), 0)
			);
			pixel = {
				// static_cast<u8>(x * 255 / width),
				// static_cast<u8>(y * 255 / height),
				negative,
				positive,
				positive,
				255
			};
			// pixel = {255, 255, 255, 255};
		}

	return image;
}

#pragma once
#include <vector>

#include "raylib.h"
#include "types.hpp"

extern i32 width;
extern i32 height;

struct color {
	u8 r;
	u8 g;
	u8 b;
	u8 a;
};

std::vector<color> render(i32 frame, i32 begin_x, i32 begin_y, i32 size_x, i32 size_y);

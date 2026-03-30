#include "wave_grid.hpp"

#include <utility>

wave_grid::wave_grid(u32x2 _size): size(std::move(_size)) {
	field.resize(size.x() * size.y(), {});
	for (auto& pixel : field) {
		pixel = {static_cast<i32>(random() % 256 - 128), 0};
	}
}

const wave_grid::spot & wave_grid::operator[](const u32x2& pos) const {
	if (!pos.in(u32x2{0, 0}, size)) {
		throw std::range_error("Position out of bounds!");
	}
	return field[pos.x() + pos.y() * size.x()];
}

wave_grid::spot & wave_grid::operator[](const u32x2& pos) {
	if (!pos.in(u32x2{0, 0}, size)) {
		throw std::range_error("Position out of bounds!");
	}
	return field[pos.x() + pos.y() * size.x()];
}

const wave_grid::spot & wave_grid::operator[](const f64x2 &pos) const {
	return operator[](u32x2{
		std::min(static_cast<u32>(pos.x() * size.x()), size.x() - 1),
		std::min(static_cast<u32>(pos.y() * size.y()), size.y() - 1)
	});
}

wave_grid::spot & wave_grid::operator[](const f64x2 &pos) {
	return operator[](u32x2{
		std::min(static_cast<u32>(pos.x() * size.x()), size.x() - 1),
		std::min(static_cast<u32>(pos.y() * size.y()), size.y() - 1)
	});
}

wave_grid wave_grid::grid = {{128, 128}};

void wave_grid::tick0() {
	for (u32 x = 0; x < size.x(); x++) {
		for (u32 y = 0; y < size.y(); y++) {
			i32 left, right, top, bottom;
			auto& current = operator[](u32x2{x, y});
			const i32 middle = current.value;
			const i32 edge = 0;
			if (x == 0) left = edge; else left = operator[](u32x2{x - 1, y}).value;
			if (y == 0) top = edge; else top = operator[](u32x2{x, y - 1}).value;
			if (x == size.x() - 1) right = edge; else right = operator[](u32x2{x + 1, y}).value;
			if (y == size.y() - 1) bottom = edge; else bottom = operator[](u32x2{x, y + 1}).value;

			i32 avg = (left + right + top + bottom);

			i32 diff = -(middle * 4 - avg);
			current.avg = avg;

			i32 targetF = ((diff > 0) ? 1 : ((diff < 0) ? -1 : 0)) * 0 + diff / 32;

			current.force += (targetF - current.force);
			// current.force = targetF;
		}
	}
}

void wave_grid::tick1() {
	i32 tmax = std::max(1, max - 1);
	i32 tmin = std::min(-1, min + 1);
	tmax = 1;
	tmin = -1;

	for (u32 x = 0; x < size.x(); x++) {
		for (u32 y = 0; y < size.y(); y++) {
			auto& current = operator[](u32x2{x, y});
			current.velocity += current.force;
		}
	}

	for (u32 x = 0; x < size.x(); x++) {
		for (u32 y = 0; y < size.y(); y++) {
			auto& current = operator[](u32x2{x, y});
			current.value += current.velocity;
			if (current.value > tmax) tmax = current.value;
			if (current.value < tmin) tmin = current.value;
		}
	}

	i32 further = std::max(tmax, -tmin);

	max = further;
	min = -further;
}

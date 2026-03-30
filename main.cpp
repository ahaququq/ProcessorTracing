#include <cmath>
#include <iomanip>
#include <iostream>
#include <raylib.h>
#include <sstream>
#include <thread>

#include "raytracer.hpp"
#include "wave_grid.hpp"
#include "math/vector_math.hpp"

int main() {
	std::cout << "Starting..." << std::endl;

	InitWindow(width, height, "AirFrier");
	Texture2D texture_2d = LoadTextureFromImage(GenImageChecked(
		width,
		height,
		width / 32,
		width / 32,
		Color(0xff, 0x00, 0xff, 0xff),
		Color(0, 0, 0, 0xff)
	));
	SetWindowState(FLAG_WINDOW_RESIZABLE);

	i32 frame = 0;

	SetTraceLogLevel(LOG_WARNING);

	double avg_fps = 0.0;

	std::thread update{[]{
		while (!WindowShouldClose()) {
			wave_grid::grid.tick0();

			if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
				constexpr i32 target = 1 << 16;
				wave_grid::grid[f64x2{
								   GetMouseX() * 1.0 / width,
								   GetMouseY() * 1.0 / height
							   }].value = target;
			}

			wave_grid::grid.tick1();
		}
	}};

	while (!WindowShouldClose()) {

		auto new_height = GetRenderHeight();
		auto new_width = GetRenderWidth();

		if (new_width != width || new_height != height) {
			height = GetRenderHeight();
			width = GetRenderWidth();
			UnloadTexture(texture_2d);
			texture_2d = LoadTextureFromImage(GenImageColor(width, height, Color(0, 0, 0, 0)));
		}

		constexpr i32 parts = 16;
		i32 step = width / parts;
		std::array<std::vector<color>, parts> colors;
		std::array<std::thread, parts> threads;

		for (i32 i = 0; i < parts; i++) {
			threads[i] = std::thread([&col = colors[i], frame, i, step] {
				col = render(frame, i * step, 0, i == parts - 1 ? step : step + 1, height);
			});
		}
		for (i32 i = 0; i < parts; i++)
			threads[i].join();
		for (i32 i = 0; i < parts; i++) {
			UpdateTextureRec(texture_2d, Rectangle(i * step, 0, i == parts - 1 ? step : step + 1, height), colors[i].data());
		}

		BeginDrawing();
		UpdateTexture(texture_2d, {});
		DrawTexture(texture_2d, 0, 0, Color( 255, 255, 255, 255 ));
		const float frame_time = GetFrameTime();
		const double fps = 1.0 / frame_time;

		if (std::isnan(avg_fps)) avg_fps = 0.0;
		avg_fps -= (avg_fps - fps) / 20.0;

		std::stringstream stringstream;
		stringstream << std::fixed << std::setprecision(1) << avg_fps;

		std::stringstream stringstream2;
		auto cursor = wave_grid::grid[f64x2{GetMouseX() * 1.0 / width, GetMouseY() * 1.0 / height}];
		stringstream2 << "Val: " << cursor.value << "\nF: " << cursor.force << "\nAvg: " << cursor.avg << "\n";
		stringstream2 << "Min: " << wave_grid::grid.min << "\nMax: " << wave_grid::grid.max;

		DrawText(
			stringstream.str().c_str(),
			0, 0,
			32,
			Color(255, 127, 63, 255)
			);
		DrawText(
			stringstream2.str().c_str(),
			0, 32,
			32,
			Color(255, 127, 63, 255)
			);
		EndDrawing();

		// std::cout << 1.0 / GetFrameTime() << "\n";

		if (IsKeyPressed(KEY_F11)) ToggleFullscreen();
	}

	if (update.joinable()) update.join();

	CloseWindow();

	return 0;
}

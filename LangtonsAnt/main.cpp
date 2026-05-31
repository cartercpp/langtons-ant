#include <iostream>
#include <chrono>
#include <random>
#include <thread>
#include <stop_token>
#define NOMINMAX
#include <Windows.h>

enum class SQUARE{BLACK, WHITE};
enum class DIRECTION{NORTH, EAST, SOUTH, WEST};

struct Ant
{
	int m_row,
		m_column;
	DIRECTION m_direction;
};

int main()
{
	constexpr int rows = 240,
				  columns = 80; // change later

	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO info;
	GetConsoleCursorInfo(h, &info);
	info.bVisible = false;
	SetConsoleCursorInfo(h, &info);

	auto moveCursor = [&h](int row, int column) {
		COORD pos{ .X = static_cast<SHORT>(column), .Y = static_cast<SHORT>(row) };
		SetConsoleCursorPosition(h, pos);
	};

	std::jthread thr{ [&](std::stop_token st) {
		SQUARE squares[rows][columns];
		Ant ant;

		std::random_device rd;
		std::uniform_int_distribution<int> rowDist(0, rows - 1),
										   columnDist(0, columns - 1),
										   dist1(0, 3);

		ant.m_row = rowDist(rd);
		ant.m_column = columnDist(rd);
		ant.m_direction = static_cast<DIRECTION>(dist1(rd));

		for (int row = 0; row < rows; ++row)
			for (int column = 0; column < columns; ++column)
			{
				squares[row][column] = SQUARE::WHITE;
				moveCursor(row, column);
				SetConsoleTextAttribute(
					h,
					FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE
				);
				std::cout << 'O';
			}

		int step = 0;

		while (!st.stop_requested())
		{
			switch (squares[ant.m_row][ant.m_column])
			{
			case SQUARE::BLACK:
			{
				switch (ant.m_direction)
				{
				case DIRECTION::NORTH:
					ant.m_direction = DIRECTION::WEST;
					break;
				case DIRECTION::EAST:
					ant.m_direction = DIRECTION::NORTH;
					break;
				case DIRECTION::SOUTH:
					ant.m_direction = DIRECTION::EAST;
					break;
				case DIRECTION::WEST:
					ant.m_direction = DIRECTION::SOUTH;
					break;
				}

				squares[ant.m_row][ant.m_column] = SQUARE::WHITE;

				moveCursor(ant.m_row, ant.m_column);
				SetConsoleTextAttribute(h, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
				std::cout << 'O';

				break;
			}
			case SQUARE::WHITE:
			{
				switch (ant.m_direction)
				{
				case DIRECTION::NORTH:
					ant.m_direction = DIRECTION::EAST;
					break;
				case DIRECTION::EAST:
					ant.m_direction = DIRECTION::SOUTH;
					break;
				case DIRECTION::SOUTH:
					ant.m_direction = DIRECTION::WEST;
					break;
				case DIRECTION::WEST:
					ant.m_direction = DIRECTION::NORTH;
					break;
				}

				squares[ant.m_row][ant.m_column] = SQUARE::BLACK;

				moveCursor(ant.m_row, ant.m_column);
				SetConsoleTextAttribute(h, 0);
				std::cout << 'O';

				break;
			}
			}

			switch (ant.m_direction)
			{
			case DIRECTION::NORTH:
				ant.m_row = (ant.m_row - 1 + rows) % rows;
				break;
			case DIRECTION::EAST:
				ant.m_column = (ant.m_column + 1) % columns;
				break;
			case DIRECTION::SOUTH:
				ant.m_row = (ant.m_row + 1) % rows;
				break;
			case DIRECTION::WEST:
				ant.m_column = (ant.m_column - 1 + columns) % columns;
				break;
			}

			++step;
			if (step < 12000)
				std::this_thread::sleep_for(std::chrono::microseconds(1));
		}
	} };
	std::cin.get();
}
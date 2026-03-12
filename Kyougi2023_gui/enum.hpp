#pragma once

enum class Type {
	None,
	Move,
	Build,
	Destroy
};

enum class Territory {
	None,
	P1,
	P2,
	Both
};

enum class Structure {
	None,
	Pond,
	Castle,
};

enum class Wall {
	None,
	P1,
	P2
};

enum class Dir {
	None,
	UpLeft,
	Up,
	UpRight,
	Right,
	DownRight,
	Down,
	DownLeft,
	Left,
};

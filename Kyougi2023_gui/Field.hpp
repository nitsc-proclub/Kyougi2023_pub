#pragma once
#include "Cell.hpp"
#include "Answers.hpp"
class Field
{
private:
	Grid<Cell> m_field;
	int32 P1score, P2score;
public:
	Field();
	Grid<Cell> field();
	void loadmap(const JSON& data, Answers& answers, const JSON& bonus);
	void draw(const Point& gamepos, const Size& cellSize, const double fontsize);
};

inline Grid<Cell> Field::field()
{
	return m_field;
}

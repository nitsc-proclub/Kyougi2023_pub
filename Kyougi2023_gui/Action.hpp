#pragma once

#include "enum.hpp"
#include "Cell.hpp"
#include "Button.hpp"

/// @brief 1つの行動情報を保存するクラス
class Action
{
private:
	Array<Point> D;
	Array<String> assetName;

	SizeF arrowSize;
public:
	JSON json;
	int32 turn;
	Action(const JSON& actjson);
	void draw(const int8 id, const Grid<Cell>& field, const Point& pos, const Vec2& arrowpivot, const Vec2& buttonpivot, const ColorF& actColor);
	void mapdraw(const Grid<Cell>& field, const Array<Point>& masons, const ColorF& actColor);
};

#pragma once
#include "Action.hpp"
#include "Cell.hpp"

/// @brief 複数の行動情報を管理するクラス
class Answers
{
private:
	Array<Action> ans;
	Optional<int8> sel;
	int8 m_mason = 0;
	Array<Point> pos;
	HashTable<String, Array<Action>> Acts;

	JSON emptyAct(const int8 mason);
public:
	void init(const uint8 num);
	void addAct(const JSON& act);
	void clearAct();
	void setPos(const Array<Point>& positions);
	void draw(const Optional<size_t>& Lid, const Optional<size_t>& Rid, Grid<Cell>& field);
	void draw(const Optional<String>& Lmodel, const Optional<String>& Rmodel, Grid<Cell>& field);
	void sort(const int32 turn);
	JSON raw(const size_t id);
	JSON raw(const String& model);
	Array<Point>& masons();
};

inline void Answers::setPos(const Array<Point>& positions) {
	pos = positions;
}

/// @brief 行動情報取得
/// @param id 取得するデータのインデックス
/// @return 行動情報のjsonオブジェクト
inline JSON Answers::raw(const size_t id) {
	return ans[id].json;
}

inline JSON Answers::raw(const String& model)
{
	return Acts[model].front().json;
}

inline Array<Point>& Answers::masons()
{
	return pos;
}

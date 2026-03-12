#pragma once
#include "enum.hpp"
class Cell
{
private:
	RectF m_rect;
	Structure structure;
	Territory territory;
	Wall wall;
	int8 meister;
public:
	Cell();
	Cell(Structure s, Territory t, Wall w, int8 m);
	void setS(Structure s);
	void setT(Territory t);
	void setW(Wall w);
	void setM(int8 m);
	void setR(const RectF& rect);
	constexpr Structure s(void) const;
	constexpr Territory t(void) const;
	constexpr Wall w(void) const;
	constexpr int8 m(void) const;
	constexpr RectF rect(void) const;
};

inline Cell::Cell()
{
	structure = Structure::None;
	territory = Territory::None;
	wall = Wall::None;
	meister = 0;
	m_rect = RectF::Empty();
}

/// @brief 建造物
inline constexpr Structure Cell::s(void) const
{
	return this->structure;
}

/// @brief 陣地
inline constexpr Territory Cell::t(void) const
{
	return this->territory;
}

/// @brief 城壁
inline constexpr Wall Cell::w(void) const
{
	return this->wall;
}

inline constexpr int8 Cell::m(void) const
{
	return meister;
}

inline constexpr RectF Cell::rect(void) const
{
	return m_rect;
}

inline void Cell::setS(Structure s) {
	this->structure = s;
}

inline void Cell::setT(Territory t) {
	this->territory = t;
}

inline void Cell::setW(Wall w) {
	this->wall = w;
}

inline void Cell::setM(int8 m)
{
	this->meister = m;
}

inline void Cell::setR(const RectF& rect)
{
	this->m_rect = rect;
}

#include "stdafx.h"
#include "Field.hpp"

Field::Field() {
	m_field = Grid<Cell>(0, 0);
	P1score = P2score = 0;
}

void Field::draw(const Point& gamepos, const Size& cellSize, const double fontsize)
{
	Vec2 size((double)650 / m_field.size().x, (double)650 / m_field.size().x);
	for (auto y : step(m_field.size().y))
	{
		for (auto x : step(m_field.size().x))
		{			
			m_field[y][x].setR(RectF{ gamepos + (size * Size{x,y}) , size });
			ColorF inner, frame;
			switch (m_field[y][x].t())
			{
			case Territory::P1:
				inner = Palette::Crimson;
				break;
			case Territory::P2:
				inner = Palette::Royalblue;
				break;
			case Territory::Both:
				inner = Palette::Darkviolet;
				break;
			default:
				inner = Palette::Cornsilk;
			}
			switch (m_field[y][x].w())
			{
			case Wall::P1:
				frame = Palette::Darkred;
				break;
			case Wall::P2:
				frame = Palette::Darkblue;
				break;
			default:
				frame = Palette::Wheat;
			}

			m_field[y][x].rect().draw(inner).drawFrame(3.0 * (size.x / cellSize.x), 0, frame);

			switch (m_field[y][x].s())
			{
			case Structure::Pond:
				TextureAsset(U"Pond").scaled(0.2 * (size.x / cellSize.x)).drawAt(m_field[y][x].rect().center());
				break;
			case Structure::Castle:
				TextureAsset(U"Castle").scaled(0.2 * (size.x / cellSize.x)).drawAt(m_field[y][x].rect().center());
				break;
			default: break;
			}
			if (m_field[y][x].m() > 0)
			{
				//FontAsset(U"font")(field[y][x].m()).drawAt(cell.center(), Palette::Orange);
				FontAsset(U"font")(m_field[y][x].m()).drawAt(fontsize * (size.x / cellSize.x), m_field[y][x].rect().center(), Palette::Orange);
			}
			else if (m_field[y][x].m() < 0)
			{
				FontAsset(U"font")(-m_field[y][x].m()).drawAt(fontsize * (size.x / cellSize.x), m_field[y][x].rect().center(), Palette::Powderblue);
			}
		}
	}

	FontAsset(U"font")(P1score).draw(Vec2{320,665}, Palette::Red);
	FontAsset(U"font")(P2score).draw(Vec2{400,665}, Palette::Blue);
}

void Field::loadmap(const JSON& data, Answers& answers, const JSON& bonus)
{
	P1score = P2score = 0;

	if (m_field.size() == Size{0,0})
	{
		m_field = Grid<Cell>(data[U"width"].get<size_t>(), data[U"height"].get<size_t>());
	}
	
	Array<Point> masons(data[U"mason"].get<size_t>());

	for (auto y : step(m_field.size().y))
	{
		for (auto x : step(m_field.size().x))
		{
			m_field[y][x].setS(ToEnum<Structure>(data[U"structures"][y][x].get<int8>()));

			m_field[y][x].setM(data[U"masons"][y][x].get<int8>());

			if (data.hasElement(U"territories"))
			{
				m_field[y][x].setT(ToEnum<Territory>(data[U"territories"][y][x].get<int8>()));
				m_field[y][x].setW(ToEnum<Wall>(data[U"walls"][y][x].get<int8>()));

				if(m_field[y][x].t() == Territory::P1 || m_field[y][x].t() == Territory::Both)
				{
					P1score += bonus[U"territory"].get<int32>();
					if (m_field[y][x].s() == Structure::Castle)
					{
						P1score += bonus[U"castle"].get<int32>();
					}
				}

				if (m_field[y][x].t() == Territory::P2 || m_field[y][x].t() == Territory::Both)
				{
					P2score += bonus[U"territory"].get<int32>();
					if (m_field[y][x].s() == Structure::Castle)
					{
						P2score += bonus[U"castle"].get<int32>();
					}
				}

				if (m_field[y][x].w() == Wall::P1)
				{
					P1score += bonus[U"wall"].get<int32>();
				}

				if (m_field[y][x].w() == Wall::P2)
				{
					P2score += bonus[U"wall"].get<int32>();
				}
			}

			if (data[U"masons"][y][x].get<int8>() > 0)
			{
				masons[data[U"masons"][y][x].get<int8>() - 1] = Point{ x,y };
			}
		}
	}
	answers.setPos(masons);
}

#include "stdafx.h"
#include "Action.hpp"

Action::Action(const JSON& actjson) {
	json = actjson[U"actions"];
	turn = actjson[U"turn"].get<int32>();

	D =
	{
		{0,0},
		{-1,-1},
		{0,-1},
		{1,-1},
		{1,0},
		{1,1},
		{0,1},
		{-1,1},
		{-1,0}
	};

	assetName =
	{
		U"none",
		U"UpLeftArrow",
		U"UpArrow",
		U"UpRightArrow",
		U"RightArrow",
		U"DownRightArrow",
		U"DownArrow",
		U"DownLeftArrow",
		U"LeftArrow"
	};

	arrowSize = { 80,80 };
}

void Action::mapdraw(const Grid<Cell>& field, const Array<Point>& masons, const ColorF& actColor)
{
	const int32 len = 10;
	int32 i = 0;
	for (const auto mason : json)
	{
		if (InRange((masons[i] + D[mason.value[U"dir"].get<size_t>()]).x, 0, (int32)(field.width()) - 1)
			&& InRange((masons[i] + D[mason.value[U"dir"].get<size_t>()]).y, 0, (int32)(field.height()) - 1))
		{
			switch (ToEnum<Type>(mason.value[U"type"].get<int8>()))
			{
			case Type::Move:
				Line{ field[masons[i]].rect().center(), field[masons[i] + D[mason.value[U"dir"].get<size_t>()]].rect().center() }.drawArrow(3, { 10,10 }, actColor);
				break;
			case Type::Build:
				for (int s = 0; s < field[0][0].rect().w * 4.0; s += len * 2)
				{
					field[masons[i] + D[mason.value[U"dir"].get<size_t>()]].rect().outline(s, len).draw(5, actColor);
				}
				break;
			case Type::Destroy:
				auto distRect = field[masons[i] + D[mason.value[U"dir"].get<size_t>()]].rect();
				Line{ distRect.bl(), distRect.tr() }.draw(5, actColor);
				Line{ distRect.br(), distRect.tl() }.draw(5, actColor);
				break;
			}
		}
		i++;
	}
}

void Action::draw(const int8 id, const Grid<Cell>& field, const Point& pos, const Vec2& arrowpivot, const Vec2& buttonpivot, const ColorF& actColor)
{
	const Size buttonsize{ 120,40 };

	if (Button(RectF{buttonpivot,buttonsize}, U"滞在",  json[id - 1][U"type"].get<int8>() == FromEnum(Type::None)))
	{
		json[id - 1][U"type"] = FromEnum(Type::None);
		json[id - 1][U"dir"] = FromEnum(Dir::None);
	}

	if (Button(RectF{ buttonpivot + Vec2{140,0}, buttonsize }, U"移動", json[id - 1][U"type"].get<int8>() == FromEnum(Type::Move)))
	{
		json[id - 1][U"type"] = FromEnum(Type::Move);
	}

	if (Button(RectF{buttonpivot+Vec2{0,60},buttonsize}, U"建築", json[id - 1][U"type"].get<int8>() == FromEnum(Type::Build)))
	{
		json[id - 1][U"type"] = FromEnum(Type::Build);
	}

	if (Button(RectF{buttonpivot+Vec2{140,60},buttonsize}, U"解体", json[id - 1][U"type"].get<int8>() == FromEnum(Type::Destroy)))
	{
		json[id - 1][U"type"] = FromEnum(Type::Destroy);
	}

	if (json[id - 1][U"type"].get<int8>() != FromEnum(Type::None))
	{
		for (auto i : Range(1, 8))
		{
			Point dist = pos + D[i];
			if (InRange(dist.x, 0, field.size().x - 1) && InRange(dist.y, 0, field.size().y - 1))
			{
				bool valid = true;
				switch (ToEnum<Type>(json[id - 1][U"type"].get<int8>()))
				{
				case Type::Move:
					if (field[dist].m() != 0)					
						valid = false;
					
					if (field[dist].s() == Structure::Pond)					
						valid = false;
					
					break;
				case Type::Build:
					if (i & 1) valid = false;

					if (field[dist].s() == Structure::Castle)
						valid = false;

					if (field[dist].m() < 0)
						valid = false;
					break;
				case Type::Destroy:
					if (i & 1) valid = false;

					if (field[dist].w() == Wall::None)
						valid = false;
					break;
				}

				if (valid)
				{
					RectF rect;

					if (json[id - 1][U"dir"].get<int8>() == i)
					{
						rect = TextureAsset(assetName[i]).draw(arrowpivot + arrowSize * D[i], actColor);
					}
					else
					{
						rect = TextureAsset(assetName[i]).draw(arrowpivot + arrowSize * D[i]);
					}

					if (rect.leftClicked())
					{
						json[id - 1][U"dir"] = i;
					}
				}
			}
		}
	}
}

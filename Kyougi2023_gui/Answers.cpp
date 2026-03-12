#include "stdafx.h"
#include "Answers.hpp"

void Answers::init(const uint8 num) {
	m_mason = num;
	//ans << Action(emptyAct(m_mason));
	sel = none;
	Acts[U"!default"] << Action(emptyAct(m_mason));
}

/// @brief 行動情報クリア
void Answers::clearAct() {
	//ans.clear();
	//ans << Action(emptyAct(m_mason));

	for (auto it = Acts.begin(); it != Acts.end();)
	{
		if ((*it).first != U"!default")
		{
			it = Acts.erase(it);
		}
		else
		{
			it++;
		}
	}
}

JSON Answers::emptyAct(const int8 mason)
{
	Array<JSON> actions;
	for (auto i : step(mason))
	{
		actions << JSON();
		actions[i][U"type"] = 0;
		actions[i][U"dir"] = 0;
	}

	JSON json;
	json[U"turn"] = 0;
	json[U"actions"] = actions;
	return json;
}

/// @brief 行動情報リストに行動を追加
/// @param act 追加する行動情報
void Answers::addAct(const JSON& act) {
	if (not act)
	{
		//ans << Action(emptyAct(m_mason));
		Acts[act[U"model"].getString()] << Action(emptyAct(m_mason));
	}
	//ans << Action(act);
	Acts[act[U"model"].getString()] << Action(act);
}

void Answers::draw(const Optional<size_t>& Lid, const Optional<size_t>& Rid, const Grid<Cell>& field) {
	// --------
	// 職人1～6

	if (Button(Rect{ 780, 420, 120, 40 }, U"職人1", sel.value_or(-1) == 1) || Key1.down() || KeyNum1.down())
	{
		sel = 1;
	}

	if (Button(Rect{ 920,420,120,40 }, U"職人2", sel.value_or(-1) == 2) || Key2.down() || KeyNum2.down())
	{
		sel = 2;
	}

	if (3 <= m_mason && (Button(Rect{ 1060, 420, 120, 40 }, U"職人3", sel.value_or(-1) == 3) || Key3.down() || KeyNum3.down()))
	{
		sel = 3;
	}

	if (4 <= m_mason && (Button(Rect{ 780, 480, 120, 40 }, U"職人4", sel.value_or(-1) == 4) || Key4.down() || KeyNum4.down()))
	{
		sel = 4;
	}

	if (5 <= m_mason && (Button(Rect{ 920, 480, 120, 40 }, U"職人5", sel.value_or(-1) == 5) || Key5.down() || KeyNum5.down()))
	{
		sel = 5;
	}

	if (6 == m_mason && (Button(Rect{ 1060, 480, 120, 40 }, U"職人6", sel.value_or(-1) == 6) || Key6.down() || KeyNum6.down()))
	{
		sel = 6;
	}
	 
	// --------

	Vec2 L_bPivot{ 700,290 }, R_bPivot{1000, 290}, L_aPivot{ 805,120 }, R_aPivot{1105, 120};
	if(sel)
	{
		if (Lid)
		{
			ans[*Lid].draw(*sel, field, pos[*sel-1], L_aPivot, L_bPivot, Palette::Gold);
			ans[*Lid].mapdraw(field, pos, Palette::Gold);
		}
		if (Rid)
		{
			ans[*Rid].draw(*sel,field, pos[*sel-1], R_aPivot, R_bPivot, Palette::Lightblue);
			ans[*Rid].mapdraw(field, pos, Palette::Lightblue);
		}
	}
}

void Answers::draw(const Optional<String>& Lmodel, const Optional<String>& Rmodel, const Grid<Cell>& field)
{
	if (Button(Rect{ 780, 420, 120, 40 }, U"職人1", sel.value_or(-1) == 1) || Key1.down() || KeyNum1.down())
	{
		sel = 1;
	}

	if (Button(Rect{ 920,420,120,40 }, U"職人2", sel.value_or(-1) == 2) || Key2.down() || KeyNum2.down())
	{
		sel = 2;
	}

	if (3 <= m_mason && (Button(Rect{ 1060, 420, 120, 40 }, U"職人3", sel.value_or(-1) == 3) || Key3.down() || KeyNum3.down()))
	{
		sel = 3;
	}

	if (4 <= m_mason && (Button(Rect{ 780, 480, 120, 40 }, U"職人4", sel.value_or(-1) == 4) || Key4.down() || KeyNum4.down()))
	{
		sel = 4;
	}

	if (5 <= m_mason && (Button(Rect{ 920, 480, 120, 40 }, U"職人5", sel.value_or(-1) == 5) || Key5.down() || KeyNum5.down()))
	{
		sel = 5;
	}

	if (6 == m_mason && (Button(Rect{ 1060, 480, 120, 40 }, U"職人6", sel.value_or(-1) == 6) || Key6.down() || KeyNum6.down()))
	{
		sel = 6;
	}

	Vec2 L_bPivot{ 700,290 }, R_bPivot{ 1000, 290 }, L_aPivot{ 805,120 }, R_aPivot{ 1105, 120 };
	if (sel)
	{
		//TODO
		if (Lmodel)
		{
			Acts[*Lmodel].front().draw(*sel, field, pos[*sel - 1], L_aPivot, L_bPivot, Palette::Gold);
			Acts[*Lmodel].front().mapdraw(field, pos, Palette::Gold);
		}
		if (Rmodel)
		{
			Acts[*Rmodel].front().draw(*sel, field, pos[*sel - 1], R_aPivot, R_bPivot, Palette::Lightblue);
			Acts[*Rmodel].front().mapdraw(field, pos, Palette::Lightblue);
		}			
	}
}

 ///@brief ソート
 ///@param turn 現在のターン
void Answers::sort(const int32 turn)
{
	for (auto& ar : Acts)
	{
		if (ar.first == U"default") continue;
		ar.second.sort_by([](const Action& a, const Action& b) { return a.turn < b.turn; });

		for (auto it = ar.second.begin(); it != ar.second.end();)
		{
			if ((*it).turn < turn)
			{
				it = ar.second.erase(it);
			}
			else break;
		}
	}
}

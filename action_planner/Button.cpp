#include "stdafx.h"
#include "Button.hpp"

bool Button(const RectF& rect, const String& text, bool selected)
{
	if (rect.mouseOver())
	{
		Cursor::RequestStyle(CursorStyle::Hand);
	}

	if (selected)
	{
		rect.draw(Palette::Gold);
		FontAsset(U"font")(text).drawAt(rect.center());
	}
	else
	{
		rect.draw(Palette::Mediumturquoise);
		FontAsset(U"font")(text).drawAt(rect.center());
	}

	return rect.leftClicked();
}

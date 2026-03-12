# include <Siv3D.hpp> // Siv3D v0.6.12
#include "Field.hpp"

void Main()
{
	Window::Resize(1280, 720);

	TextureAsset::Register(U"Pond", U"💧"_emoji);
	TextureAsset::Register(U"Castle", U"🏯"_emoji);
	TextureAsset::Register(U"UpArrow", 0xF005D_icon, 80);
	TextureAsset::Register(U"UpLeftArrow", 0xF005B_icon, 80);
	TextureAsset::Register(U"LeftArrow", 0xF004D_icon, 80);
	TextureAsset::Register(U"DownLeftArrow", 0xF0042_icon, 80);
	TextureAsset::Register(U"DownArrow", 0xF0045_icon, 80);
	TextureAsset::Register(U"DownRightArrow", 0xF0043_icon, 80);
	TextureAsset::Register(U"RightArrow", 0xF0054_icon, 80);
	TextureAsset::Register(U"UpRightArrow", 0xF005C_icon, 80);

	FontAsset::Register(U"font", 32);

	Field field;

	Answers answers;

	TextAreaEditState fieldFile;

	bool initialized = false;

	bool first = true;

	JSON mapinfo;

	int32 turn = 1;

	while (System::Update())
	{
		if (initialized)
		{
			if (SimpleGUI::Button(U"確定", Vec2{ 1000,650 }))
			{
				JSON planned;

				planned[U"actions"] = answers.raw(U"default");
				planned[U"model"] = U"plan";
				planned[U"turn"] = turn;

				planned.save(U"Act/plan_{}.json"_fmt(turn));

				field.masonsUpdate(planned[U"actions"], answers.masons());

				turn += 2;
			}

			FontAsset(U"font")(turn).draw(Vec2{ 10, 670 });

			field.draw(Point{ 10,10 }, Size{ 40,40 }, 32);

			answers.draw(U"default", none, field.field());
		}
		else
		{
			SimpleGUI::TextArea(fieldFile, Vec2{ 400, 200 });

			SimpleGUI::CheckBox(first, U"先攻", Vec2{ 500, 350 });

			if (SimpleGUI::Button(U"確定", Vec2{ 400, 350 }) && (mapinfo = JSON::Load(fieldFile.text)))
			{
				field.loadmap(mapinfo[U"match"][U"board"], answers, first);
				initialized = true;

				turn = first ? 1 : 2;

				answers.init(mapinfo[U"match"][U"board"][U"mason"].get<int8>());
				answers.clearAct();
			}
		}
	}
}

//
// - Debug ビルド: プログラムの最適化を減らす代わりに、エラーやクラッシュ時に詳細な情報を得られます。
//
// - Release ビルド: 最大限の最適化でビルドします。
//
// - [デバッグ] メニュー → [デバッグの開始] でプログラムを実行すると、[出力] ウィンドウに詳細なログが表示され、エラーの原因を探せます。
//
// - Visual Studio を更新した直後は、プログラムのリビルド（[ビルド]メニュー → [ソリューションのリビルド]）が必要な場合があります。
//

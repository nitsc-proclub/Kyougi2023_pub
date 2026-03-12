# include <Siv3D.hpp> // OpenSiv3D v0.6.10
# include "Server.hpp"
# include "Field.hpp"
#include "Answers.hpp"
#include "enum.hpp"

void Main()
{
	bool test = JSON::Load(U"setting.json")[U"debug"].get<bool>();

	bool debugoutput = JSON::Load(U"setting.json")[U"httpprint"].get<bool>();

	const int32 fontsize = 32;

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

	FontAsset::Register(U"font", fontsize);

	Window::Resize(1280, 720);

	Server server(U"setting.json");	//サーバー通信クラス

	Field field;	// フィールド情報クラス

	Answers answers;	// 行動情報一覧の管理クラス

	bool IDselected = false;

	bool sended = false; // このターンに行動を送ったか

	bool turnChange = false;

	constexpr Point startGrid{ 10,10 }; //フィールド描画開始位置

	constexpr Point masonStart{ 600,10 }; //行動編集UI描画開始位置

	constexpr Size CellSize{ 40,40 }; //マスのサイズ

	Stopwatch interval; // ストップウォッチ

	int8 turnSec = 15; // 1ターンの秒数

	int32 nowturn = -1, delta = 0;

	ListBoxState listBoxState; // 試合リストの管理

	ListBoxState actListBox, actListBox2; //行動情報リストの管理

	FilePath priority_send;

	bool receiving = false; // 行動受信中
	bool waiting = false;   // フィールド情報送信済み、返答待ち
	TCPServer tcpserver;

	const Array<String> models = { U"A", U"B", U"plan"};

	size_t selmodel = 0;

	while (System::Update())
	{
		if (IDselected)					//試合選択済み(メイン画面)
		{
			if (not interval.isRunning()) // タイマースタート前
			{
				if (SimpleGUI::Button(U"タイマースタート(試合開始数秒前に押す！)", Vec2{ 500,400 }))
				{
					interval.set(Seconds((*server.list())[U"matches"][*listBoxState.selectedItemIndex][U"turnSeconds"].get<int8>()));
					delta = 10;
					interval.start();

					//receiving = true;
				}
			}
			else
			{
				FontAsset(U"font")(turnSec - Math::Ceil(interval.sF())).draw(Vec2{240,665}); // 現ターンの残り時間表示

				if (SimpleGUI::Button(U"clearprint", Vec2{ 1140,600 }) || KeyC.down())
				{
					ClearPrint();
				}

				if (SimpleGUI::Button(U"タイマーリセット", Vec2{ 10, 670 }))
				{
					interval.restart();

					//receiving = true; // 受信開始
				}

				server.asynccheck(debugoutput);

				if (turnSec - interval.sF() <= 1.0)	// 自ターンが残り1秒未満で未送信の時
				{
					if(server.isMyTurn && not sended)
					{
						Print << U"autosend activate!";
						if (not test)
						{
							if (actListBox.selectedItemIndex)
							{
								sended = server.sendAct(answers.raw(actListBox.items[*actListBox.selectedItemIndex]), test);
							}

							if(not sended)
							{
								FilePath rawfile = U"Act/{}_{}.json"_fmt(models[selmodel], (*server.info())[U"turn"].get<int32>() + 1);
								JSON rawdata = JSON::Load(rawfile);
								if (rawdata)
								{
									server.sendAct(rawdata[U"actions"]);
								}

								// debug
								else
								{
									Print << U"load fail: {}"_fmt(rawfile);
								}
							}
						}

						sended = true;	// 送信失敗を繰り返してサーバー負荷になって失格が一番怖いので、一回送ったら諦めてストップ
					}

					if (interval.sF() - (turnSec - 1) > 0.1 * delta)
					{
						delta++;
						server.getData(debugoutput, test, true);
					}
				}

				if (server.info() && nowturn != (*server.info())[U"turn"].get<int32>())				// ターン経過時
				{
					interval.restart();

					nowturn = (*server.info())[U"turn"].get<int32>();

					delta = 0;

					server.turnUpdate();

					field.loadmap((*server.info())[U"board"], answers, (*server.list())[U"matches"][*listBoxState.selectedItemIndex][U"bonus"]);

					if(not test)
					{
						answers.clearAct();					// 行動情報・ファイルクリア
						//FileSystem::RemoveContents(U"Act/");
					}

					sended = false;

					turnChange = true;

					//if (waiting)
					//{
					//	tcpserver.disconnect();
					//	waiting = false;
					//	tcpserver.startAccept(JSON::Load(U"setting.json")[U"port"].get<uint16>());
					//}

					//receiving = true; // 行動受信開始
				}

				if (SimpleGUI::Button(U"フィールド手動ロード", Vec2{ 1000,650 }) || KeyG.down())
				{
					if (server.getData(true, test))
					{
						field.loadmap((*server.info())[U"board"], answers, (*server.list())[U"matches"][*listBoxState.selectedItemIndex][U"bonus"]);
					}
				}

				//if (receiving && not waiting && tcpserver.hasSession()) // 受信中 & 待ち状態でない & 接続確立 -> 新規接続ありのとき
				//{
				//	auto senddata = (*server.info()).formatUTF8Minimum();
				//	tcpserver.send(senddata.c_str(), senddata.size(), unspecified); // 送信
				//	waiting = true;
				//}

				//if (tcpserver.available()) // 受信データがあるとき
				//{
				//	waiting = false; // 待ち状態解除

				//	Print << tcpserver.available();

				//	std::string buf(512, '\0');
				//	tcpserver.read(&buf[0], tcpserver.available(), unspecified);

				//	JSON json = JSON::Parse(Unicode::FromUTF8(buf));
				//	if (json)
				//	{
				//		FilePath file = U"Act/{}{}.json"_fmt(json[U"model"].getString(), json[U"turn"].get<int32>()); // ファイル名がモデル名+ターンなので、自動で新ファイルに上書きされる
				//		json.save(file);
				//	}
				//	else // jsonでない -> 最後のファイルだった場合
				//	{
				//		Print << U"receive end";
				//		receiving = false; // 受信終了
				//	}

				//	tcpserver.disconnect(); // 切断
				//	tcpserver.startAccept(JSON::Load(U"setting.json")[U"port"].get<uint16>());
				//}

				//if (not tcpserver.isAccepting() && not tcpserver.hasSession())
				//{
				//	waiting = false;
				//	tcpserver.startAccept(JSON::Load(U"setting.json")[U"port"].get<uint16>());
				//}

				if (SimpleGUI::Button(U"行動更新", Vec2{ 1000,600 }) || turnChange || KeyG.down())	// 行動ファイル読み込み
				{
					turnChange = false;
					answers.clearAct();
					Array<String> pathnames;
					pathnames << U"!default";

					// Actフォルダ内のファイルを全て読み込む
					for (const auto& path : FileSystem::DirectoryContents(U"Act/", Recursive::No))	
					{
						JSON json = JSON::Load(path);					// jsonをロード
						if (json)
						{
							if(json[U"turn"].get<int32>() == (*server.info())[U"turn"].get<int32>() + 1)
							{
								pathnames << json[U"model"].getString();
								answers.addAct(json);	// 行動情報リストにjsonオブジェクトを追加
							}
						}
					}
					pathnames.sort_and_unique();
					actListBox.items = actListBox2.items = pathnames;		// ファイル名の文字列リストをUIに反映
					//answers.sort((*server.info())[U"turn"].get<int32>());
				}

				if (SimpleGUI::Button(U"行動ファイル削除", Vec2{ 1000,550 }))	// Actフォルダの中身を全削除
				{
					FileSystem::RemoveContents(U"Act/");
				}

				SimpleGUI::HorizontalRadioButtons(selmodel, models, Vec2{ 550,668 });

				if (server.info())	// フィールド情報を取得している場合
				{
					field.draw(startGrid, CellSize, fontsize);	// …描画する
				}

				if (KeyUp.down())
				{
					if(actListBox.selectedItemIndex)
					{
						Clamp(--*actListBox.selectedItemIndex , 0ULL, actListBox.items.size());
					}
					else
					{
						actListBox.selectedItemIndex = 0;
					}
				}
				if (KeyDown.down())
				{
					if (actListBox.selectedItemIndex)
					{
						Clamp(++*actListBox.selectedItemIndex, 0ULL, actListBox.items.size());
					}
					else
					{
						actListBox.selectedItemIndex = 0;
					}
				}

				SimpleGUI::ListBox(actListBox, Vec2{ 840, 550 }, 120, 100);
				SimpleGUI::ListBox(actListBox2, Vec2{ 680, 550 }, 120, 100);

				if(actListBox.selectedItemIndex || actListBox2.selectedItemIndex)
				{
					//answers.draw(actListBox2.selectedItemIndex, actListBox.selectedItemIndex, field.field());

					Optional<String> left, right;
					if (actListBox2.selectedItemIndex)
						left = actListBox2.items[*actListBox2.selectedItemIndex];
					if (actListBox.selectedItemIndex)
						right = actListBox.items[*actListBox.selectedItemIndex];

					answers.draw(left, right, field.field());
				}

				if (SimpleGUI::Button(U"送信", Vec2{ 840,660 }, unspecified, actListBox.selectedItemIndex.has_value()) || (KeyS.down() && actListBox.selectedItemIndex.has_value()))
				{
					//sended = server.sendAct(answers.raw(*actListBox.selectedItemIndex), test);
					sended = server.sendAct(answers.raw(actListBox.items[*actListBox.selectedItemIndex]), test);
				}
			}
		}								// メイン画面ここまで
		else							//試合選択画面
		{							
			if (not server.list())		//試合一覧未受信
			{
				if (interval.s() > 1 || not interval.isRunning())	// 1秒ごとにgetリクエスト
				{		
					server.uplink(test);
					interval.restart();
				}
			}
			else						//試合一覧受信済み
			{
				interval.reset();
				if (not listBoxState.items)
				{
					for (const auto& object : (*server.list())[U"matches"])
					{
						listBoxState.items << U"id:{} {}, vs.{}"_fmt
							(object.value[U"id"].get<uint32>(),
								(object.value[U"first"].get<bool>() ? U"先攻" : U"後攻"),
								object.value[U"opponent"].getString());
					}					
				}
				else
				{
					SimpleGUI::ListBox(listBoxState, Vec2{ 400,100 }, 500, 256);
					if (SimpleGUI::Button(U"確定", Vec2{ 400,400 }) && listBoxState.selectedItemIndex.has_value())
					{
						server.setID(*listBoxState.selectedItemIndex);

						answers.init((*server.list())[U"matches"][*listBoxState.selectedItemIndex]
							[U"board"][U"mason"].get<uint8>());

						turnSec = (*server.list())[U"matches"][*listBoxState.selectedItemIndex]
							[U"turnSeconds"].get<int8>();

						field.loadmap((*server.list())[U"matches"][*listBoxState.selectedItemIndex][U"board"], answers, (*server.list())[U"matches"][*listBoxState.selectedItemIndex][U"bonus"]);

						IDselected = true;

						//tcpserver.startAccept(JSON::Load(U"setting.json")[U"port"].get<uint16>());
					}
				}
			}
		}		
	}
}

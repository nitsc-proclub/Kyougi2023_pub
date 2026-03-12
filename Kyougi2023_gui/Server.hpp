#pragma once
/// @brief システムとの通信クラス
class Server
{
private:
	URL HQ; // TODO: 提出先
	String Token; //TODO: トークン
	const FilePath logfile = U"log/httplog.txt";
	HashTable<String, String> postHeader;

	HashTable<String, String> getHeader;

	uint32 m_ID = 0; //試合ID
	uint16 m_fullTurn = 0;
	Optional<JSON> matchinfo = none, matchlist = none;

	AsyncHTTPTask async;

	bool first = false;
public:
	Server(const FilePath& path);

	void setID(const size_t i);

	/// @brief 接続確立
	/// @return 試合一覧JSON
	bool uplink(bool testmode = false);

	/// @brief サーバーからフィールドデータを取得
	/// @return 試合情報のJSONオブジェクト
	bool getData(bool debugoutput, bool testmode = false, bool isAsync = false);

	/// @brief 行動の送信
	/// @param Act 行動情報(json)
	/// @return 送信の成否
	bool sendAct(const JSON& Act, bool test = false);

	void asynccheck(bool debugoutput);

	void turnUpdate();

	Optional<JSON> info();
	Optional<JSON> list();
	uint32 id();

	bool isMyTurn;
};

inline Server::Server(const FilePath& path) {
	JSON setting = JSON::Load(path);
	if (not setting) throw Error{ U"setting file fail" };

	HQ = setting[U"URL"].getString();
	Token = setting[U"Token"].getString();

	if (not HQ || not Token) throw Error{ U"setting load fail" };
	postHeader =
	{
		{U"Content-Type", U"application/json"},
		{U"procon-token", Token}
	};

	getHeader =
	{
		{U"procon-token", Token}
	};
}

inline Optional<JSON> Server::info() {
	return matchinfo;
}

inline Optional<JSON> Server::list() {
	return matchlist;
}

inline uint32 Server::id() {
	return m_ID;
}

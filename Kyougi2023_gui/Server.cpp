#include "stdafx.h"
#include "Server.hpp"

bool Server::uplink(bool testmode)
{
	if (testmode) {
		Print << U"debug: Server::uplink is test mode";
		matchlist = JSON::Load(U"test_matchlist.json");
		return true;
	}

	TextWriter log{ logfile, OpenMode::Append };

	const FilePath save = U"receive/matchlist.json";	
	
	auto response = SimpleHTTP::Get(HQ, getHeader, save);

	Print << U"GET:" << HQ;
	log << Time::GetMillisecSinceEpoch() << DateTime::Now().format() << U" GET:" << HQ;
	Print << response.getStatusLine();
	log << Time::GetMillisecSinceEpoch() << DateTime::Now().format() << response.getStatusLine();

	if (response.isOK()) {
		matchlist = JSON::Load(save);
		assert(*matchlist);
		return true;
	}
	else {
		Print << U"Server: uplink failed";
		return false;
	}
}

bool Server::getData(bool debugoutput, bool testmode, bool isAsync)
{
	if (testmode) {
		Print << U"debug: Server::getdata is test mode";
		matchinfo = JSON::Load(U"sampleField.json");
	}
	else
	{
		const FilePath save = U"receive/matchinfo.json";

		if (isAsync && not async.isDownloading())
		{
			if (async.isReady())
			{
				asynccheck(debugoutput);
			}
			else
			{
				TextWriter log{ logfile, OpenMode::Append };
				const URL url = HQ + U"/" + Format(m_ID);

				async = SimpleHTTP::GetAsync(url, getHeader, save);
				if (debugoutput)
				{
					Print << U"GET:" << url;
				}

				log << Time::GetMillisecSinceEpoch() << DateTime::Now().format() << U" GET:" << url;
			}
		}
		else
		{
			TextWriter log{ logfile, OpenMode::Append };
			const URL url = HQ + U"/" + Format(m_ID);

			auto response = SimpleHTTP::Get(url, getHeader, save);

			if (debugoutput)
			{
				Print << U"GET:" << url;
				Print << response.getStatusLine();
			}
			log << Time::GetMillisecSinceEpoch() << DateTime::Now().format() << U" GET:" << url;
			log << Time::GetMillisecSinceEpoch() << DateTime::Now().format() << response.getStatusLine();

			if (response.isOK()) {
				matchinfo = JSON::Load(save);
				(*matchinfo).erase(U"logs");
			}
		}
	}
	if(matchinfo)
	{

		uint16 turn = (*matchinfo)[U"turn"].get<uint16>();
		isMyTurn = (turn % 2 == 0) == first;

		if(debugoutput)
		{
			Print << U"Loaded info, Now {} turn({}/{})"_fmt((isMyTurn ? U"our" : U"enemy's"),
				turn, m_fullTurn);
		}

		return true;
	}
	else {
		return false;
	}
}

void Server::turnUpdate()
{
	uint16 turn = (*matchinfo)[U"turn"].get<uint16>();
	isMyTurn = (turn % 2 == 0) == first;

	Print << U"Now {} turn({}/{})"_fmt((isMyTurn ? U"our" : U"enemy's"),turn, m_fullTurn);
}

void Server::asynccheck(bool debugoutput)
{
	if (async.isReady())
	{
		const FilePath save = U"receive/matchinfo.json";

		TextWriter log{ logfile, OpenMode::Append };

		auto response = async.getResponse();

		log << Time::GetMillisecSinceEpoch() << DateTime::Now().format() << response.getStatusLine();

		if (debugoutput)
		{
			Print << response.getStatusLine();
		}

		if (response.isOK()) {
			matchinfo = JSON::Load(save);
			matchinfo->erase(U"logs");
		}
	}
}

bool Server::sendAct(const JSON& rawAct, bool test)
{
	if (not rawAct) return false;
	JSON Act;

	Act[U"turn"] = (*matchinfo)[U"turn"].get<uint16>() + 1;
	Act[U"actions"] = rawAct;

	if (test) return true;

	std::string data = Act.formatUTF8Minimum();
	const FilePath save = U"receive/post_result.json";
	const URL url = HQ + U"/" + Format(m_ID);

	TextWriter log{ logfile,OpenMode::Append };

	auto response = SimpleHTTP::Post(url, postHeader, data.data(), data.size(), save);
	Print << U"POST:" << url;
	log << Time::GetMillisecSinceEpoch() << DateTime::Now().format() << U" POST:" << url;
	Print << response.getStatusLine();
	log << Time::GetMillisecSinceEpoch() << DateTime::Now().format() << response.getStatusLine();

	if (response.isOK()) {
		auto acceptfile = JSON::Load(save);
		Print << U"Accepted at:" << acceptfile[U"accepted_at"].get<uint64>();
		log << U"Accepted at " << acceptfile[U"accepted_at"].get<uint64>();
		return true;
	}
	else {
		return false;
	}

}

void Server::setID(const size_t i)
{
	m_ID = (*matchlist)[U"matches"][i][U"id"].get<uint32>();
	Print << U"selected:" << m_ID;

	first = (*matchlist)[U"matches"][i][U"first"].get<bool>();
	m_fullTurn = (*matchlist)[U"matches"][i][U"turns"].get<uint16>();
}

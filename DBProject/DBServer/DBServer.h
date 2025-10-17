#pragma once
#include "stdafx.h"
#include "../Common/TCPConnect.h"
#include "../Common/Common.h"
#include "../Msg/MessageDef.h"
#include "../DB/TestDB/TestDBSrv.h"

class DBServer
{
	public:
	DBServer(const std::string& strServerIP, const uint16_t unServerPort);
	~DBServer();

protected:
	template <typename TABLE>
	void createTable(TABLE& table)
	{
		m_lstDBFunc[TABLE::element_type::dbName] = std::bind(&TABLE::element_type::onRecvDBCall, table, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3);
	}
	void createDispathTable();
	bool handleCallDBReq(const std::vector<char>& message);
	bool onRecvMsg(const std::vector<char>& message);
	void setupDB();

	std::map<MessageId, std::function<bool(const std::vector<char>&)>> m_lstDispathTable;	// Dispath message table

	std::map<std::string, std::function<bool(std::string& funcName,PackArray& sendArr, PackArray& recvArr)>> m_lstDBFunc;
	std::shared_ptr<TCPServer> m_pTCPServer;

	std::shared_ptr<dbsrv::TestDBSrv> m_pTestDBSrv;
};
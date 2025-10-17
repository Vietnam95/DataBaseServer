#pragma once
#include "DBServer.h"
#include "../Msg/MessageDef.h"
#include "../Common/Common.h"

DBServer::DBServer(const std::string& strServerIP, const uint16_t unServerPort)
{
	createDispathTable();
	m_pTCPServer = std::make_shared<TCPServer>(strServerIP, unServerPort);
	m_pTCPServer->startServer();
	m_pTCPServer->setMessageReceivedHandler(std::bind(&DBServer::onRecvMsg, this, std::placeholders::_1));
	setupDB();
	createTable(m_pTestDBSrv);
}

DBServer::~DBServer()
{
	m_pTCPServer->stop();
}

void DBServer::setupDB()
{
	m_pTestDBSrv = std::make_shared<dbsrv::TestDBSrv>("./dat/TestDB.xml");
	m_pTestDBSrv->Init();
	m_pTestDBSrv->Load();
}

void DBServer::createDispathTable()
{
	m_lstDispathTable[MessageId::CallDBReq] = std::bind(&DBServer::handleCallDBReq, this, std::placeholders::_1);
}

bool DBServer::handleCallDBReq(const std::vector<char>&message)
{
	PackArray allCallParam;
	common::unPack(message, allCallParam);
	PackArray callParam;
	PackArray returnParam;
	std::string strTableName;
	std::string strFuncName;
	common::pop(allCallParam, strTableName, strFuncName, callParam);

	if (m_lstDBFunc.count(strTableName) == 1)
	{
		m_lstDBFunc[strTableName](strFuncName, callParam, returnParam);

		std::vector<char> msg;
		common::pack(returnParam, msg);
		if (!m_pTCPServer->requestWriteSync(msg))
		{
			return false;
		}
	}
	else
	{
		return false;
	}

	return true;
}

bool DBServer::onRecvMsg(const std::vector<char>& message)
{
	if (message.empty())
	{
		return false;
	}
	try
	{
		MsgWrapBase objMsg;
		common::expandMessage<MsgWrapBase>(message, objMsg);

		MessageId enmMsgId = objMsg.getMessageId();

		if (m_lstDispathTable.count(enmMsgId) == 1)
		{
			m_lstDispathTable[enmMsgId](objMsg.getMessage());
		}
		else
		{
			return false;
		}
	}
	catch (std::exception& /*exception*/)
	{
		return false;
	}

	return true;
}
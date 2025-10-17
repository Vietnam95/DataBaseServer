#pragma once

#include "DBClient.h"

DBClient::DBClient(const std::string& strServerIP, const uint16_t unServerPort)
	: m_strServerIP(strServerIP)
	, m_unServerPort(unServerPort)
{
	m_pTCPClient = std::make_shared<TCPClient>(true);
	m_pTCPClient->init();
	m_pTCPClient->requestConnect(m_strServerIP, m_unServerPort);
}

DBClient::~DBClient()
{
	m_pTCPClient->stop();
}

bool DBClient::callWithParam(const std::string& tableName, const std::string& funcName, PackArray& arrays)
{
	if (!m_pTCPClient->isConnect())
	{
		return false;
	}
	PackArray callParams;
	common::push(callParams, tableName);
	common::push(callParams, funcName);
	common::push(callParams, arrays);
	std::vector<char> msg;
	std::vector<char> resp;
	common::pack(callParams, msg);
	MsgWrapBase objMsg(MessageId::CallDBReq, msg);
	if (!m_pTCPClient->sendAndReceive(objMsg.toBinary(), resp))
	{
		return false;
	}

	return common::unPack(resp, arrays);
}
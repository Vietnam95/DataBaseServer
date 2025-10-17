#pragma once
#include "stdafx.h"
#include "TCPConnect.h"
#include "PackObj.h"
#include "Common.h"
#include "../Msg/MessageDef.h"

using namespace boost;
class DBClient
{
public:
	DBClient(const std::string& strServerIP, const uint16_t unServerPort);
	~DBClient();
	template <typename... Param>
	bool call(const std::string& tableName, const std::string& funcName, Param&... params)
	{
		try
		{
			PackArray arrays;
			common::push(arrays, params...);
			if (!callWithParam(tableName, funcName, arrays))
			{
				return false;
			}
			common::pop(arrays, params...);
			return true;
		}
		catch (std::exception& exception)
		{
			std::cout << "exception: " << exception.what() << std::endl;
			return false;
		}
	}
protected:
	std::shared_ptr<TCPClient> m_pTCPClient;
	std::string m_strServerIP;
	uint16_t m_unServerPort;

	bool callWithParam(const std::string& tableName, const std::string& funcName, PackArray& arrays);
};
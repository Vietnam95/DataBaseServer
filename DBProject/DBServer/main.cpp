#pragma once
#include "stdafx.h"
#include "DBServer.h"

int main()
{
	std::shared_ptr<DBServer> pDBServer = std::make_shared<DBServer>("127.0.0.1", 31070);

	while (true)
	{

	}
	return 0;
}
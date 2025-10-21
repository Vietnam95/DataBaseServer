#pragma once
#include "stdafx.h"
#include "../Common/DBClient.h"
#include "../DB/TestDB/TestDBLib.h"
int main()
{
	std::shared_ptr<DBClient> pDBClient = std::make_shared<DBClient>("127.0.0.1", 31070);

	std::shared_ptr<dblib::TestDBLib> pTestDB = std::make_shared<dblib::TestDBLib>(pDBClient);

	uint16_t unAge = 0;
	uint16_t unAgeGet = 0;
	std::string strNameGet = "NameTest";
	std::string strName = "PersionTest";

	if (pTestDB->SetData(30, strName))
	{
		std::cout << "SetData success" << std::endl;
	}
	else
	{
		std::cout << "SetData failed" << std::endl;
	}

	dbclass::Job objJob;
	dbclass::Job objJobGet;
	objJob.unYear = 5;
	objJob.strNameCompany = "CompanyTest";
	objJob.unSalary = 1500;
	objJob.lstSkills.push_back("C++");
	objJob.lstSkills.push_back("Python");

	if (pTestDB->SetJobInfoByName(strName, objJob))
	{
		std::cout << "SetJobInfoByName success" << std::endl;
	}
	else
	{
		std::cout << "SetJobInfoByName failed" << std::endl;
	}

	if (pTestDB->GetJobInfoByName(strName, objJobGet))
	{
		std::cout << "GetJobInfoByName success" << std::endl;
	}
	else
	{
		std::cout << "GetJobInfoByName failed" << std::endl;
	}
	if (pTestDB->Store())
	{
		std::cout << "Store success" << std::endl;
	}
	else
	{
		std::cout << "Store failed" << std::endl;
	}
#if 0
	for (int i = 0; i < 100; ++i)
	{
		if (pTestDB->Init())
		{
			std::cout << "Init success" << std::endl;
		}
		else
		{
			std::cout << "Init failed" << std::endl;
		}
		++unAge;

		std::string strName = "NameTest";
		strName += std::to_string(unAge);
		if (pTestDB->SetData(unAge, strName))
		{
			std::cout << "SetData success" << std::endl;
		}
		else
		{
			std::cout << "SetData failed" << std::endl;
		}

		if (pTestDB->GetData(unAgeGet, strNameGet))
		{
			std::cout << "GetData success" << std::endl;
		}
		else
		{
			std::cout << "GetData failed" << std::endl;
		}

		if (pTestDB->Store())
		{
			std::cout << "Store success" << std::endl;
		}
		else
		{
			std::cout << "Store failed" << std::endl;
		}
	}
#endif
	while (true)
	{

	}
	return 0;
}
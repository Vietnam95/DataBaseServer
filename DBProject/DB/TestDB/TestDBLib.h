#pragma once
#include "stdafx.h"
#include "../../Common/DBClient.h"
#include "ITestDB.h"
#include "TestDB.h"

namespace dblib
{
	class TestDBLib : public dbi::ITestDB
	{
	public:
		TestDBLib(const std::shared_ptr<DBClient>& pDBClient);

		virtual bool Init() override;
		virtual bool Store() override;
		virtual bool Load() override;
		virtual bool SetData(const uint16_t unAge, const std::string& strName) override;
		virtual bool GetData(uint16_t& unAge, std::string& strName) override;
		virtual bool SetJobInfoByName(const std::string& strName, const dbclass::Job& objJob) override;
		virtual bool GetJobInfoByName(const std::string& strName, dbclass::Job& objJob) override;

	protected:
		std::shared_ptr<DBClient> m_pDBClient;
	};
}
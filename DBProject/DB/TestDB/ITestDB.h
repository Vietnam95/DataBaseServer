#pragma once
#include "../../Common/stdafx.h"
#include "TestDB.h"
namespace dbi
{
	namespace func
	{
		namespace testdb
		{
			const std::string Init = "dbi.func.testdb.Init";
			const std::string Store = "dbi.func.testdb.Store";
			const std::string Load = "dbi.func.testdb.Load";
			const std::string GetData = "dbi.func.testdb.GetData";
			const std::string SetData = "dbi.func.testdb.SetData";
			const std::string SetJobInfoByName = "dbi.func.testdb.SetJobInfoByName";
			const std::string GetJobInfoByName = "dbi.func.testdb.GetJobInfoByName";
		}
	}

	class ITestDB
	{
	public:
		virtual bool Init() = 0;
		virtual bool Store() = 0;
		virtual bool Load() = 0;
		virtual bool SetData(const uint16_t unAge, const std::string& strName) = 0;
		virtual bool GetData(uint16_t& unAge, std::string& strName) = 0;
		virtual bool SetJobInfoByName(const std::string& strName, const dbclass::Job& objJob) = 0;
		virtual bool GetJobInfoByName(const std::string& strName, dbclass::Job& objJob) = 0;
		static std::string GetDBName()
		{
			return "TestDB";
		}
	};
}
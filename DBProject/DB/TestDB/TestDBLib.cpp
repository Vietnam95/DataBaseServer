#pragma once
#include "TestDBLib.h"

namespace dblib
{
	TestDBLib::TestDBLib(const std::shared_ptr<DBClient>& pDBClient)
		: m_pDBClient(pDBClient)
	{
	}
	bool TestDBLib::Init()
	{
		bool blRet = false;
		m_pDBClient->call(GetDBName(), dbi::func::testdb::Init, blRet);
		return blRet;
	}
	bool TestDBLib::Store()
	{
		bool blRet = false;
		m_pDBClient->call(GetDBName(), dbi::func::testdb::Store, blRet);
		return blRet;
	}
	bool TestDBLib::Load()
	{
		bool blRet = false;
		m_pDBClient->call(GetDBName(), dbi::func::testdb::Load, blRet);
		return blRet;
	}
	bool TestDBLib::SetData(const uint16_t unAge, const std::string& strName)
	{
		bool blRet = false;
		m_pDBClient->call(GetDBName(), dbi::func::testdb::SetData, blRet, unAge, strName);
		return blRet;
	}
	bool TestDBLib::GetData(uint16_t& unAge, std::string& strName)
	{
		bool blRet = false;
		m_pDBClient->call(GetDBName(), dbi::func::testdb::GetData, blRet, unAge, strName);
		return blRet;
	}
	bool TestDBLib::SetJobInfoByName(const std::string& strName, const dbclass::Job& objJob)
	{
		bool blRet = false;
		m_pDBClient->call(GetDBName(), dbi::func::testdb::SetJobInfoByName, blRet, strName, objJob);
		return blRet;
	}
	bool TestDBLib::GetJobInfoByName(const std::string& strName, dbclass::Job& objJob)
	{
		bool blRet = false;
		m_pDBClient->call(GetDBName(), dbi::func::testdb::GetJobInfoByName, blRet, strName, objJob);
		return blRet;
	}

}
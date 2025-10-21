#pragma once
#include "TestDBSrv.h"
#include "../../Common/XmlArchive.h"

namespace dbsrv
{
	const std::string TestDBSrv::dbName = GetDBName();

	TestDBSrv::TestDBSrv(const std::string& strFilePath)
		: m_strFilePath(strFilePath)
		, m_Mutex()
		, m_objTestDB()
	{
		buildInstance();
		createDispatchTable();
	}

	void TestDBSrv::buildInstance()
	{
		
	}

	void TestDBSrv::createDispatchTable()
	{
		m_lstDispatchTable[dbi::func::testdb::Init] = std::bind(&TestDBSrv::handlerInit, this, std::placeholders::_1, std::placeholders::_2);
		m_lstDispatchTable[dbi::func::testdb::Store] = std::bind(&TestDBSrv::handlerStore, this, std::placeholders::_1, std::placeholders::_2);
		m_lstDispatchTable[dbi::func::testdb::Load] = std::bind(&TestDBSrv::handlerLoad, this, std::placeholders::_1, std::placeholders::_2);
		m_lstDispatchTable[dbi::func::testdb::SetData] = std::bind(&TestDBSrv::handlerSetData, this, std::placeholders::_1, std::placeholders::_2);
		m_lstDispatchTable[dbi::func::testdb::GetData] = std::bind(&TestDBSrv::handlerGetData, this, std::placeholders::_1, std::placeholders::_2);
		m_lstDispatchTable[dbi::func::testdb::SetJobInfoByName] = std::bind(&TestDBSrv::handlerSetJobInfoByName, this, std::placeholders::_1, std::placeholders::_2);
		m_lstDispatchTable[dbi::func::testdb::GetJobInfoByName] = std::bind(&TestDBSrv::handlerGetJobInfoByName, this, std::placeholders::_1, std::placeholders::_2);
	}
	bool TestDBSrv::onRecvDBCall(const std::string& funcName, PackArray& sendArr, PackArray& recvArr)
	{
		std::lock_guard<std::mutex> lock(m_Mutex);

		try
		{
			if (m_lstDispatchTable.count(funcName) == 1)
			{
				return m_lstDispatchTable[funcName](sendArr, recvArr);
			}
			else
			{
				return false;
			}
		}
		catch (std::exception& exception)
		{
			std::cout << "exception: " << exception.what() << std::endl;
			return false;
		}
	}

	bool TestDBSrv::handlerInit(PackArray& sendArr, PackArray& recvArr)
	{
		bool blRet;
		common::pop(sendArr, blRet);

		blRet = Init();

		common::push(recvArr, blRet);
		return blRet;
	}

	bool TestDBSrv::handlerStore(PackArray& sendArr, PackArray& recvArr)
	{
		bool blRet;
		common::pop(sendArr, blRet);

		blRet = Store();

		common::push(recvArr, blRet);
		return blRet;
	}

	bool TestDBSrv::handlerLoad(PackArray& sendArr, PackArray& recvArr)
	{
		bool blRet;
		common::pop(sendArr, blRet);

		blRet = Load();

		common::push(recvArr, blRet);
		return blRet;
	}

	bool TestDBSrv::handlerSetData(PackArray& sendArr, PackArray& recvArr)
	{
		bool blRet;
		uint16_t unAge;
		std::string strName;
		common::pop(sendArr, blRet, unAge, strName);

		blRet = SetData(unAge, strName);

		common::push(recvArr, blRet, unAge, strName);
		return blRet;
	}

	bool TestDBSrv::handlerGetData(PackArray& sendArr, PackArray& recvArr)
	{
		bool blRet;
		uint16_t unAge;
		std::string strName;
		common::pop(sendArr, blRet, unAge, strName);

		blRet = GetData(unAge, strName);

		common::push(recvArr, blRet, unAge, strName);
		return blRet;
	}

	bool TestDBSrv::handlerSetJobInfoByName(PackArray& sendArr, PackArray& recvArr)
	{
		bool blRet;
		std::string strName;
		dbclass::Job objJob;
		common::pop(sendArr, blRet, strName, objJob);

		blRet = SetJobInfoByName(strName, objJob);

		common::push(recvArr, blRet, strName, objJob);
		return blRet;
	}

	bool TestDBSrv::handlerGetJobInfoByName(PackArray& sendArr, PackArray& recvArr)
	{
		bool blRet;
		std::string strName;
		dbclass::Job objJob;
		common::pop(sendArr, blRet, strName, objJob);

		blRet = GetJobInfoByName(strName, objJob);

		common::push(recvArr, blRet, strName, objJob);
		return blRet;
	}

	bool TestDBSrv::Init()
	{
		m_objTestDB.clear();
		return Store();
	}
	bool TestDBSrv::Store()
	{
		dbclass::TestDB objDB = m_objTestDB;
		return common::serializeToFile(m_strFilePath, objDB);
	}
	bool TestDBSrv::Load()
	{
		return common::deserializeFromFile(m_strFilePath, m_objTestDB);
	}
	bool TestDBSrv::SetData(const uint16_t unAge, const std::string& strName)
	{
		m_objTestDB.objPersion.unAge = unAge;
		m_objTestDB.objPersion.strName = strName;
		return true;
	}
	bool TestDBSrv::GetData(uint16_t& unAge, std::string& strName)
	{
		unAge = m_objTestDB.objPersion.unAge;
		strName = m_objTestDB.objPersion.strName;
		return true;
	}
	bool TestDBSrv::SetJobInfoByName(const std::string& strName, const dbclass::Job& objJob)
	{
		if (m_objTestDB.objPersion.strName == strName)
		{
			m_objTestDB.objPersion.objJob = objJob;
			return true;
		}
		return false;
	}
	bool TestDBSrv::GetJobInfoByName(const std::string& strName, dbclass::Job& objJob)
	{
		if (m_objTestDB.objPersion.strName == strName)
		{
			objJob = m_objTestDB.objPersion.objJob;
			return true;
		}
		return false;
	}
}
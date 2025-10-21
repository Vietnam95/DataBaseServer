#pragma once
#include "stdafx.h"
#include "ITestDB.h"
#include <functional>
#include "../../Common/Common.h"
#include "../../DB/TestDB/TestDB.h"

namespace dbsrv
{
	class TestDBSrv : public dbi::ITestDB
	{
	public:
		TestDBSrv(const std::string& strFilePath);
		static const std::string dbName;
		void createDispatchTable();
		virtual bool Init() override;
		virtual bool Store() override;
		virtual bool Load() override;
		virtual bool SetData(const uint16_t unAge, const std::string& strName) override;
		virtual bool GetData(uint16_t& unAge, std::string& strName) override;
		virtual bool SetJobInfoByName(const std::string& strName, const dbclass::Job& objJob) override;
		virtual bool GetJobInfoByName(const std::string& strName, dbclass::Job& objJob) override;

		bool onRecvDBCall(const std::string& funcName, PackArray& sendArr, PackArray& recvArr);
	protected:
		bool handlerInit(PackArray& sendArr, PackArray& recvArr);
		bool handlerStore(PackArray& sendArr, PackArray& recvArr);
		bool handlerLoad(PackArray& sendArr, PackArray& recvArr);
		bool handlerSetData(PackArray& sendArr, PackArray& recvArr);
		bool handlerGetData(PackArray& sendArr, PackArray& recvArr);
		bool handlerSetJobInfoByName(PackArray& sendArr, PackArray& recvArr);
		bool handlerGetJobInfoByName(PackArray& sendArr, PackArray& recvArr);
		void buildInstance();

		std::map<std::string, std::function<bool(PackArray& sendArr, PackArray& recvArr)>> m_lstDispatchTable;
		std::string m_strFilePath;
		std::mutex m_Mutex;

		dbclass::TestDB m_objTestDB;
	};
}
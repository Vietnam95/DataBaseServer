#pragma once
#include "stdafx.h"

typedef std::deque<std::vector<char>> PackArray;
namespace common
{
	// Expand message
	template <typename MSG>
	inline bool expandMessage(const std::vector<char> message, MSG& objMsg)
	{
		// If message empty do nothing and return
		if (message.empty())
		{
			return false;
		}

		try
		{
			std::istringstream stream(std::string(message.begin(), message.end()));
			boost::archive::binary_iarchive archive(stream, boost::archive::no_header);
			archive >> objMsg;
		}
		catch (std::exception& exception)
		{
			std::cout << "exception: " << exception.what() << std::endl;
			return false;
		}
		return true;
	}

	template <typename Data>
	bool pack(const Data& data, std::vector<char>& msg)
	{
		std::ostringstream stream;
		try 
		{
			boost::archive::binary_oarchive archive(stream, boost::archive::no_header);
			archive << data;
		}
		catch (const std::exception& e) {
			std::cerr << "pack exception: " << e.what() << std::endl;
			return false;
		}

		std::string buf = stream.str();
		msg.assign(buf.begin(), buf.end());
		return true;
	}

	template <typename Data>
	inline bool unPack(const std::vector<char>& message, Data& objData)
	{
		using NonConstType = typename std::remove_const<Data>::type;
		NonConstType& target = const_cast<NonConstType&>(objData);

		if (message.empty())
			return false;

		try
		{
			std::istringstream stream(std::string(message.begin(), message.end()));
			boost::archive::binary_iarchive archive(stream, boost::archive::no_header);
			archive >> target;
		}
		catch (std::exception& exception)
		{
			std::cout << "exception: " << exception.what() << std::endl;
			return false;
		}
		return true;
	}

	//template <typename Data>
	//const bool pack(const Data& data, std::vector<char>& msg)
	//{
	//	std::ostringstream stream;
	//	try
	//	{
	//	boost::archive::binary_oarchive archive(stream, boost::archive::no_header);
	//	archive << data;
	//	}
	//	catch (std::exception& exception)
	//	{
	//		std::cout << "exception: " << exception.what() << std::endl;
	//		return false;
	//	}

	//	std::string adapter = stream.str();
	//	msg = std::vector<char>(adapter.begin(), adapter.end());
	//	return true;
	//}

	//template <typename Data>
	//inline bool unPack(const std::vector<char> message, Data& objData)
	//{
	//	// If message empty do nothing and return
	//	if (message.empty())
	//	{
	//		return false;
	//	}

	//	try
	//	{
	//		std::istringstream stream(std::string(message.begin(), message.end()));
	//		boost::archive::binary_iarchive archive(stream, boost::archive::no_header);
	//		archive >> objData;
	//	}
	//	catch (std::exception& exception)
	//	{
	//		std::cout << "exception: " << exception.what() << std::endl;
	//		return false;
	//	}
	//	return true;
	//}

	template <typename PackableType>
	inline void push(PackArray& arrays, PackableType& objData)
	{
		std::vector<char> data;
		pack(objData, data);
		arrays.emplace_back(data);
	}

	template <typename First, typename... Rest>
	inline void push(PackArray& arrays, First& first, Rest&... rest)
	{
		push(arrays, first);
		push(arrays, rest...);
	}

	template <typename PackableType>
	inline void pop(PackArray& arrays, PackableType& objData)
	{
		if (arrays.empty())
			return;

		auto data = arrays.front();
		arrays.pop_front();

		using NonConstType = typename std::remove_const<PackableType>::type;
		NonConstType& ref = const_cast<NonConstType&>(objData);

		unPack(data, ref);
	}

	template <typename First, typename... Rest>
	inline void pop(PackArray& arrays, First& first, Rest&... rest)
	{
		pop(arrays, first);
		pop(arrays, rest...);
	}
}
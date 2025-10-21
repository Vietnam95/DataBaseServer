#pragma once
#include "stdafx.h"

namespace dbclass
{
    class Job
    {
    public:
        uint16_t unYear;
        std::string strNameCompany;
        uint16_t unSalary;
		std::vector<std::string> lstSkills;

        Job()
        {
            clear();
        }

        void clear()
        {
            unYear = 0;
            strNameCompany = "";
			unSalary = 0;
			lstSkills.clear();
        }

    private:
        friend class boost::serialization::access;
        // Boost serialize
        template<class Archive>
        void serialize(Archive& ar, const unsigned int /*version*/)
        {
            ar& BOOST_SERIALIZATION_NVP(unYear);
            ar& BOOST_SERIALIZATION_NVP(strNameCompany);
            ar& BOOST_SERIALIZATION_NVP(unSalary);
            ar& BOOST_SERIALIZATION_NVP(lstSkills);
        }

        friend class boost::serialization::access;
        // Convert msg to binary
        const std::vector<char> toBinary() const
        {
            std::ostringstream stream;
            boost::archive::binary_oarchive archive(stream, boost::archive::no_header);
            archive << *this;

            std::string adapter = stream.str();
            return std::vector<char>(adapter.begin(), adapter.end());
        }
    };

    class Persion
    {
    public:
        uint16_t unAge;
        std::string strName;
		Job objJob;

        Persion()
        {
            clear();
        }

        void clear()
        {
            unAge = 0;
            strName = "";
			objJob.clear();
        }

    private:
        friend class boost::serialization::access;
        // Boost serialize
        template<class Archive>
        void serialize(Archive& ar, const unsigned int /*version*/)
        {
            ar& BOOST_SERIALIZATION_NVP(unAge);
            ar& BOOST_SERIALIZATION_NVP(strName);
            ar& BOOST_SERIALIZATION_NVP(objJob);
        }

        friend class boost::serialization::access;
        // Convert msg to binary
        const std::vector<char> toBinary() const
        {
            std::ostringstream stream;
            boost::archive::binary_oarchive archive(stream, boost::archive::no_header);
            archive << *this;

            std::string adapter = stream.str();
            return std::vector<char>(adapter.begin(), adapter.end());
        }
    };

    class TestDB
    {
    public:
        Persion objPersion;

        TestDB()
        {
            clear();
        }

        void clear()
        {

        }
    private:
        friend class boost::serialization::access;

        template<class Archive>
        void serialize(Archive& ar, const unsigned int /*version*/)
        {
            ar& BOOST_SERIALIZATION_NVP(objPersion);
        }
    };
}
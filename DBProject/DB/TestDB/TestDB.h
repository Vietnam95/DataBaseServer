#pragma once
#include "stdafx.h"

namespace dbclass
{
    class Persion
    {
    public:
        uint16_t unAge;
        std::string strName;

        Persion()
        {
            clear();
        }

        void clear()
        {
            unAge = 0;
            strName = "";
        }

    private:
        friend class boost::serialization::access;
        // Boost serialize
        template<class Archive>
        void serialize(Archive& ar, const unsigned int /*version*/)
        {
            ar& BOOST_SERIALIZATION_NVP(unAge);
            ar& BOOST_SERIALIZATION_NVP(strName);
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
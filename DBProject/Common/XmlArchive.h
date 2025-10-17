#pragma once
#include "stdafx.h"

namespace common
{
    // --- Ghi ra XML ---
    template<typename Data>
    inline bool serializeToFile(const std::string& strFilePath, const Data& data)
    {
        boost::filesystem::path file_path(strFilePath);
        boost::filesystem::path dir = file_path.parent_path();

        // Nếu thư mục chưa tồn tại → tạo mới
        if (!dir.empty() && !boost::filesystem::exists(dir))
        {
            boost::filesystem::create_directories(dir);
            std::cout << "create directories: " << dir << "\n";
        }

        std::ofstream ofs(strFilePath);
        if (!ofs)
        {
            std::cerr << "Can not open file\n";
            return false;
        }
        boost::archive::xml_oarchive oa(ofs);
        oa << BOOST_SERIALIZATION_NVP(data);
        return true;
    }

    // --- Đọc lại từ XML ---
    template<typename Data>
    inline bool deserializeFromFile(const std::string& strFilePath, Data& data)
    {
        std::ifstream ifs(strFilePath);
        if (!ifs)
        {
            std::cerr << "Can not open file\n";
            return false;
        }
        boost::archive::xml_iarchive ia(ifs);
        ia >> BOOST_SERIALIZATION_NVP(data);
        return true;
    }
}
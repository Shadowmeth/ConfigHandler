#pragma once

#include <cstdint>
#include <string>

class IFile
{
public:
    virtual ~IFile() = default;
    virtual bool checkPathExists(const std::string &path) = 0;
    virtual bool readFileData(const std::string &path, std::string &) = 0;
    virtual bool readFileData(const std::string &path, uint32_t &) = 0;
    virtual bool writeFileData(const std::string &path, const std::string &) = 0;
};

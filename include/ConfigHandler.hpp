#ifndef CONFIGHANDLER_H
#define CONFIGHANDLER_H

#include <string>
#include <cstdint>
#include <interfaces/IFile.hpp>

#include <rapidjson/document.h>

enum class EpssError : int16_t
{
    SUCCESS = 0,
    FAIL,
    PARSE_FAILED,
    RETRY_EXCEEDED,
    NULL_POINTER,
    WRITE_FAILED,
    TIMEOUT,
    READ_FAILED,
    PORT_UNAVAILABLE,
    INVALID_LENGTH,
    INVALID_DATA
};

struct ConfigHandlerDependencies {
    IFile *file;
};

class ConfigHandler
{
private:
    bool m_initialized{false};
    std::string m_file;
    ConfigHandlerDependencies m_chDependencies;
    rapidjson::Document m_doc;

public:
    ConfigHandler() = delete;
    ConfigHandler(ConfigHandlerDependencies &m_chDependencies, const std::string &file);
    EpssError initialize();

    EpssError getValue(const std::string &key, std::string &out);
    EpssError getValue(const std::string &key, uint32_t &out);
    EpssError getValue(const std::string &key, float &out);
    EpssError getValue(const std::string &key, bool &out);
    EpssError getValue(const std::string &key, int &out);
};

#endif

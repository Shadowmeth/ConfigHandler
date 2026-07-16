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
    IFile *file{nullptr};
    std::string fileName{""};
};

class ConfigHandler
{
private:
    bool m_initialized{false};
    ConfigHandlerDependencies m_chDependencies;
    rapidjson::Document m_doc;

    EpssError loadDocument();
    EpssError setMember(const std::string &key, rapidjson::Value &value);

public:
    ConfigHandler() = delete;
    explicit ConfigHandler(ConfigHandlerDependencies chDependencies);
    EpssError initialize();

    EpssError reload();
    EpssError save();

    EpssError getValue(const std::string &key, std::string &out);
    EpssError getValue(const std::string &key, uint32_t &out);
    EpssError getValue(const std::string &key, float &out);
    EpssError getValue(const std::string &key, bool &out);
    EpssError getValue(const std::string &key, int &out);

    EpssError setValue(const std::string &key, const std::string &value);
    EpssError setValue(const std::string &key, uint32_t value);
    EpssError setValue(const std::string &key, float value);
    EpssError setValue(const std::string &key, bool value);
    EpssError setValue(const std::string &key, int value);
};

#endif

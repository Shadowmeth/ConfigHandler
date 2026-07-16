#ifndef CONFIGHANDLER_H
#define CONFIGHANDLER_H

#include <string>
#include <cstdint>
#include <interfaces/IFile.hpp>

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

public:
    ConfigHandler() = delete;
    ConfigHandler(ConfigHandlerDependencies &m_chDependencies, const std::string &file);
    EpssError initialize();
    std::string getFile();
};

#endif

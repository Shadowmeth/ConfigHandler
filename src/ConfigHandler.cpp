#include <ConfigHandler.hpp>

ConfigHandler::ConfigHandler(ConfigHandlerDependencies &chDependencies,
                             const std::string &file)
    : m_file{file}, m_chDependencies{chDependencies}
{
}

EpssError ConfigHandler::initialize()
{
    // Do nothing if we have already initialized
    if (m_initialized)
        return EpssError::FAIL;
    m_initialized = true;

    if (!m_chDependencies.file->checkPathExists(m_file))
        return EpssError::FAIL;

    return EpssError::SUCCESS;
}


std::string ConfigHandler::getFile()
{
    return m_file;
}

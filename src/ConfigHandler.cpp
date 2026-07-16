#include <ConfigHandler.hpp>

ConfigHandler::ConfigHandler(ConfigHandlerDependencies &chDependencies,
                             const std::string &file)
    : m_file{file}, m_chDependencies{chDependencies}
{
}

EpssError ConfigHandler::initialize()
{
    // Do nothing if already initialized
    if (m_initialized)
        return EpssError::FAIL;

    if (m_chDependencies.file == nullptr) {
        return EpssError::NULL_POINTER;
    }

    if (!m_chDependencies.file->checkPathExists(m_file))
        return EpssError::FAIL;

    std::string data;
    if (!m_chDependencies.file->readFileData(m_file, data))
        return EpssError::READ_FAILED;

    rapidjson::Document doc;
    doc.Parse(data);
    if (doc.HasParseError() || !doc.IsObject())
        return EpssError::PARSE_FAILED;

    m_doc = std::move(doc);
    m_initialized = true;
    return EpssError::SUCCESS;
}

EpssError ConfigHandler::getValue(const std::string &key, std::string &out)
{
    if (!m_initialized)
        return EpssError::FAIL;

    auto it = m_doc.FindMember(key);
    if (it == m_doc.MemberEnd() || !it->value.IsString())
        return EpssError::INVALID_DATA;

    out = it->value.GetString();
    return EpssError::SUCCESS;
}

EpssError ConfigHandler::getValue(const std::string &key, uint32_t &out)
{
    if (!m_initialized)
        return EpssError::FAIL;

    auto it = m_doc.FindMember(key);
    if (it == m_doc.MemberEnd() || !it->value.IsUint())
        return EpssError::INVALID_DATA;

    out = it->value.GetUint();
    return EpssError::SUCCESS;
}

EpssError ConfigHandler::getValue(const std::string &key, float &out)
{
    if (!m_initialized)
        return EpssError::FAIL;

    auto it = m_doc.FindMember(key);
    if (it == m_doc.MemberEnd() || !it->value.IsFloat())
        return EpssError::INVALID_DATA;

    out = it->value.GetFloat();
    return EpssError::SUCCESS;
}

EpssError ConfigHandler::getValue(const std::string &key, int &out)
{
    if (!m_initialized)
        return EpssError::FAIL;

    auto it = m_doc.FindMember(key);
    if (it == m_doc.MemberEnd() || !it->value.IsInt())
        return EpssError::INVALID_DATA;

    out = it->value.GetInt();
    return EpssError::SUCCESS;
}

EpssError ConfigHandler::getValue(const std::string &key, bool &out)
{
    if (!m_initialized)
        return EpssError::FAIL;

    auto it = m_doc.FindMember(key);
    if (it == m_doc.MemberEnd() || !it->value.IsBool())
        return EpssError::INVALID_DATA;

    out = it->value.GetBool();
    return EpssError::SUCCESS;
}

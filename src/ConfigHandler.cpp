#include <ConfigHandler.hpp>

#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>

ConfigHandler::ConfigHandler(ConfigHandlerDependencies chDependencies)
    :  m_chDependencies{std::move(chDependencies)}
{
}

EpssError ConfigHandler::loadDocument()
{
    if (!m_chDependencies.file)
        return EpssError::NULL_POINTER;

    if (!m_chDependencies.file->checkPathExists(m_chDependencies.fileName))
        return EpssError::FAIL;

    std::string data;
    if (!m_chDependencies.file->readFileData(m_chDependencies.fileName, data))
        return EpssError::READ_FAILED;

    rapidjson::Document doc;
    doc.Parse(data);
    if (doc.HasParseError() || !doc.IsObject())
        return EpssError::PARSE_FAILED;

    m_doc = std::move(doc);
    return EpssError::SUCCESS;
}

EpssError ConfigHandler::initialize()
{
    // Do nothing if already initialized
    if (m_initialized)
        return EpssError::FAIL;

    EpssError err = loadDocument();
    if (err != EpssError::SUCCESS)
        return err;

    m_initialized = true;
    return EpssError::SUCCESS;
}

EpssError ConfigHandler::reload()
{
    if (!m_initialized)
        return EpssError::FAIL;

    return loadDocument();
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

EpssError ConfigHandler::setMember(const std::string &key, rapidjson::Value &value)
{
    if (!m_initialized)
        return EpssError::FAIL;

    auto &alloc = m_doc.GetAllocator();

    auto it = m_doc.FindMember(key);
    if (it != m_doc.MemberEnd())
    {
        // Existing key: Replace the value (type changes are allowed)
        it->value = std::move(value);
    }
    else
    {
        // New key: the key must be copied into the document's
        // allocator, otherwise the member would reference caller memory.
        rapidjson::Value name(key, alloc);
        m_doc.AddMember(std::move(name), std::move(value), alloc);
    }

    return EpssError::SUCCESS;
}

EpssError ConfigHandler::setValue(const std::string &key, const std::string &value)
{
    if (!m_initialized)
        return EpssError::FAIL;

    // String values are also deep-copied into the document's allocator
    rapidjson::Value v(value, m_doc.GetAllocator());
    return setMember(key, v);
}

EpssError ConfigHandler::setValue(const std::string &key, uint32_t value)
{
    rapidjson::Value v(value);
    return setMember(key, v);
}

EpssError ConfigHandler::setValue(const std::string &key, float value)
{
    rapidjson::Value v(value);
    return setMember(key, v);
}

EpssError ConfigHandler::setValue(const std::string &key, int value)
{
    rapidjson::Value v(value);
    return setMember(key, v);
}

EpssError ConfigHandler::setValue(const std::string &key, bool value)
{
    rapidjson::Value v(value);
    return setMember(key, v);
}

EpssError ConfigHandler::save()
{
    if (!m_initialized)
        return EpssError::FAIL;

    if (!m_chDependencies.file)
        return EpssError::NULL_POINTER;

    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
    m_doc.Accept(writer);

    if (!m_chDependencies.file->writeFileData(m_chDependencies.fileName, buffer.GetString()))
        return EpssError::WRITE_FAILED;

    return EpssError::SUCCESS;
}

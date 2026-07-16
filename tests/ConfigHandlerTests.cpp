#include <ConfigHandler.hpp>
#include <mockFile2.hpp>
#include <memory>

#include <CppUTest/TestHarness.h>

#define CHECK_EPSS_ERROR(expected, actual) CHECK_EQUAL(static_cast<int>((expected)), static_cast<int>((actual)))

TEST_GROUP(ConfigHandlerTestGroup)
{
    std::unique_ptr<ConfigHandler> m_ConfigHandler;
    MockFile2 m_MockFile;
    ConfigHandlerDependencies m_chDependencies;
    std::string m_configPath{"~/config.json"};

    void setup() override
    {
        m_chDependencies.file = &m_MockFile;
        m_chDependencies.fileName = m_configPath;
        m_ConfigHandler = std::make_unique<ConfigHandler>(m_chDependencies);
    }

    void teardown() override
    {
        m_ConfigHandler.reset();
        m_MockFile.reset();
    }

    void givenValidConfig(const std::string &json = R"({"name":"epss","port":8080, "velocity": 3.142, "IsFast": true})")
    {
        m_MockFile.addFile(m_configPath, json);
    }
};

/* Initialize */
TEST(ConfigHandlerTestGroup, initialize_returnEpssFail_whenPathDoesNotExist)
{
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->initialize());
}

TEST(ConfigHandlerTestGroup, initial_checksTheConfiguredPath)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    CHECK_EQUAL(1u, m_MockFile.checkedPaths.size());
    CHECK_EQUAL(m_configPath, m_MockFile.checkedPaths[0]);
}

TEST(ConfigHandlerTestGroup, initialize_returnsFailedRead_whenPathExistsButReadFails)
{
    m_MockFile.addPath(m_configPath);
    CHECK_EPSS_ERROR(EpssError::READ_FAILED, m_ConfigHandler->initialize());
}

TEST(ConfigHandlerTestGroup, initialize_returnsParseFailed_onInvalidJson)
{
    m_MockFile.addFile(m_configPath, "this is not json {{{");
    CHECK_EPSS_ERROR(EpssError::PARSE_FAILED, m_ConfigHandler->initialize());
}

TEST(ConfigHandlerTestGroup, initialize_returnsParseFailed_whenRootIsNotAnObject)
{
    m_MockFile.addFile(m_configPath, "[1, 2, 3]");
    CHECK_EPSS_ERROR(EpssError::PARSE_FAILED, m_ConfigHandler->initialize());
}

TEST(ConfigHandlerTestGroup, initialize_returnsSuccess_onValidJson)
{
    givenValidConfig();

    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->initialize());
}

TEST(ConfigHandlerTestGroup, initialize_returnsFail_onSubsequentCalls)
{
    givenValidConfig();

    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->initialize());
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->initialize());
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->initialize());
}

TEST(ConfigHandlerTestGroup, initialize_canBeRetried_afterFailedAttempt)
{
    // First attempt, file missing
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->initialize());

    // Caller creates the file and retries
    givenValidConfig();
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->initialize());
}

TEST(ConfigHandlerTestGroup, initialize_returnsNullPointer_whenFileDependencyIsNull)
{
    ConfigHandlerDependencies deps{nullptr};
    ConfigHandler handler(deps);

    CHECK_EPSS_ERROR(EpssError::NULL_POINTER, handler.initialize());
}

TEST(ConfigHandlerTestGroup, getValueString_returnsFail_beforeInitialization)
{
    std::string value{""};
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->getValue("name", value));
}

TEST(ConfigHandlerTestGroup, getValueString_returnsStoredValue)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    std::string value{""};
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->getValue("name", value));
    CHECK_EQUAL(std::string{"epss"}, value);
}

TEST(ConfigHandlerTestGroup, getValueString_returnsInvalidData_forMissingKey)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    std::string value{""};
    CHECK_EPSS_ERROR(EpssError::INVALID_DATA, m_ConfigHandler->getValue("dummy", value));
}

TEST(ConfigHandlerTestGroup, getValueString_returnsInvalidData_forWrongType)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    std::string value{""};
    CHECK_EPSS_ERROR(EpssError::INVALID_DATA, m_ConfigHandler->getValue("port", value));
}

TEST(ConfigHandlerTestGroup, getValueUint_returnsFail_beforeInitialization)
{
    uint32_t value{0U};
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->getValue("name", value));
}

TEST(ConfigHandlerTestGroup, getValueUint_returnsStoredValue)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    uint32_t value{0U};
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->getValue("port", value));
    CHECK_EQUAL(8080U, value);
}

TEST(ConfigHandlerTestGroup, getValueUint_returnsInvalidData_forMissingKey)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    uint32_t value{0U};
    CHECK_EPSS_ERROR(EpssError::INVALID_DATA, m_ConfigHandler->getValue("dummy", value));
}

TEST(ConfigHandlerTestGroup, getValueUint_returnsInvalidData_forNegativeNumber)
{
    givenValidConfig(R"({"port":-1})");
    m_ConfigHandler->initialize();

    uint32_t value{0U};
    CHECK_EPSS_ERROR(EpssError::INVALID_DATA, m_ConfigHandler->getValue("port", value));
}

TEST(ConfigHandlerTestGroup, getValueFloat_returnsFail_beforeInitialization)
{
    float value{0.0f};
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->getValue("velocity", value));
}

TEST(ConfigHandlerTestGroup, getValueFloat_returnsStoredValue)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    float value{0.0f};
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->getValue("velocity", value));
    DOUBLES_EQUAL(3.142f, value, 0.001);
}

TEST(ConfigHandlerTestGroup, getValueFloat_returnsInvalidData_forMissingKey)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    float value{0.0f};
    CHECK_EPSS_ERROR(EpssError::INVALID_DATA, m_ConfigHandler->getValue("missing", value));
}

TEST(ConfigHandlerTestGroup, getValueFloat_returnsInvalidData_forWrongType)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    float value{0.0f};
    CHECK_EPSS_ERROR(EpssError::INVALID_DATA, m_ConfigHandler->getValue("port", value));
}

TEST(ConfigHandlerTestGroup, getValueInt_returnsFail_beforeInitialization)
{
    int value{0};
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->getValue("port", value));
}

TEST(ConfigHandlerTestGroup, getValueInt_returnsStoredValue)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    int value{0};
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->getValue("port", value));
    CHECK_EQUAL(8080, value);
}

TEST(ConfigHandlerTestGroup, getValueInt_returnsInvalidData_forMissingKey)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    int value{0};
    CHECK_EPSS_ERROR(EpssError::INVALID_DATA, m_ConfigHandler->getValue("missing", value));
}

TEST(ConfigHandlerTestGroup, getValueInt_returnsInvalidData_forWrongType)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    int value{0};
    CHECK_EPSS_ERROR(EpssError::INVALID_DATA, m_ConfigHandler->getValue("name", value));
}

TEST(ConfigHandlerTestGroup, getValueBool_returnsFail_beforeInitialization)
{
    bool value{false};
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->getValue("IsFast", value));
}

TEST(ConfigHandlerTestGroup, getValueBool_returnsStoredValue)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    bool value{false};
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->getValue("IsFast", value));
    CHECK_EQUAL(true, value);
}

TEST(ConfigHandlerTestGroup, getValueBool_returnsInvalidData_forMissingKey)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    bool value{false};
    CHECK_EPSS_ERROR(EpssError::INVALID_DATA, m_ConfigHandler->getValue("missing", value));
}

TEST(ConfigHandlerTestGroup, getValueBool_returnsInvalidData_forWrongType)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    bool value{false};
    CHECK_EPSS_ERROR(EpssError::INVALID_DATA, m_ConfigHandler->getValue("name", value));
}

TEST(ConfigHandlerTestGroup, reload_returnsFail_beforeInitialization)
{
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->reload());
}

TEST(ConfigHandlerTestGroup, reload_picksUpChangedFileContent)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    // File changes on disk after init
    m_MockFile.addFile(m_configPath, R"({"name": "updated"})");
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->reload());

    std::string value{""};
    m_ConfigHandler->getValue("name", value);
    CHECK_EQUAL(std::string{"updated"}, value);
}

TEST(ConfigHandlerTestGroup, reload_keepsPreviousConfig_whenNewContentIsInvalid)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    // File becomes corrupt on disk
    m_MockFile.addFile(m_configPath, "not json anymore {{{");
    CHECK_EPSS_ERROR(EpssError::PARSE_FAILED, m_ConfigHandler->reload());

    // Old config still readable
    std::string value{""};
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->getValue("name", value));
    CHECK_EQUAL(std::string{"epss"}, value);
}

TEST(ConfigHandlerTestGroup, reload_returnsFail_whenFileDisappeared)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    m_MockFile.existingPaths[m_configPath] = false;
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->reload());
}

TEST(ConfigHandlerTestGroup, setValue_returnsFail_beforeInitialization)
{
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->setValue("name", std::string{"x"}));
}

TEST(ConfigHandlerTestGroup, setValue_overwritesExistingKey)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->setValue("name", std::string{"renamed"}));

    std::string value{""};
    m_ConfigHandler->getValue("name", value);
    CHECK_EQUAL(std::string{"renamed"}, value);
}

TEST(ConfigHandlerTestGroup, setValue_createsMissingKey)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->setValue("retries", 5));

    int value{0};
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->getValue("retries", value));
    CHECK_EQUAL(5, value);
}

TEST(ConfigHandlerTestGroup, setValue_canChangeTheTypeOfKey)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    // "port" starts as a number, override with a string
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->setValue("port", std::string{"auto"}));

    std::string value{""};
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->getValue("port", value));
    CHECK_EQUAL(std::string{"auto"}, value);
}

TEST(ConfigHandlerTestGroup, setValue_supportsAllTypes)
{
    givenValidConfig();
    m_ConfigHandler->initialize();

    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->setValue("u", static_cast<uint32_t>(42u)));
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->setValue("f", 2.5f));
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->setValue("i", -7));
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->setValue("b", true));
 
    uint32_t u{0U}; float f{0.0f}; int i{0}; bool b{false};
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->getValue("u", u));
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->getValue("f", f));
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->getValue("i", i));
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->getValue("b", b));
    CHECK_EQUAL(42u, u);
    DOUBLES_EQUAL(2.5f, f, 0.001);
    CHECK_EQUAL(-7, i);
    CHECK_EQUAL(true, b);
}

TEST(ConfigHandlerTestGroup, save_returnsFail_beforeInitialization)
{
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->save());
}

TEST(ConfigHandlerTestGroup, save_writesSerializedConfigToTheConfiguredPath)
{
    givenValidConfig(R"({"name":"epss"})");
    m_ConfigHandler->initialize();
 
    m_ConfigHandler->setValue("name", std::string{"saved"});
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->save());
 
    CHECK_EQUAL(1u, m_MockFile.writtenPaths.size());
    CHECK_EQUAL(m_configPath, m_MockFile.writtenPaths[0]);
    CHECK_EQUAL(std::string{R"({"name":"saved"})"}, m_MockFile.lastWrittenData);
}

TEST(ConfigHandlerTestGroup, save_returnsWriteFailed_whenWritingFails)
{
    givenValidConfig();
    m_ConfigHandler->initialize();
 
    m_MockFile.writeShouldFail = true;
    CHECK_EPSS_ERROR(EpssError::WRITE_FAILED, m_ConfigHandler->save());
}
 
TEST(ConfigHandlerTestGroup, save_thenReload_roundTrips)
{
    givenValidConfig();
    m_ConfigHandler->initialize();
 
    m_ConfigHandler->setValue("port", static_cast<uint32_t>(9999u));
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->save());
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->reload());
 
    uint32_t value{0U};
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->getValue("port", value));
    CHECK_EQUAL(9999u, value);
}

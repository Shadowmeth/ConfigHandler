#include <ConfigHandler.hpp>
#include <mockFile2.hpp>
#include <memory.h>

#include <CppUTest/TestHarness.h>

#define CHECK_EPSS_ERROR(expected, actual) \
    CHECK_EQUAL(static_cast<int>((expected)), static_cast<int>((actual)))

TEST_GROUP(ConfigHandlerTestGroup)
{
    std::unique_ptr<ConfigHandler> m_ConfigHandler;
    MockFile2 m_MockFile;
    ConfigHandlerDependencies m_chDependencies;

    void setup() override
    {
        m_chDependencies.file = &m_MockFile;
        m_ConfigHandler = std::make_unique<ConfigHandler>(m_chDependencies, "~/config.json");
    }

    void teardown() override
    {
        m_ConfigHandler.reset();
        m_MockFile.reset();
    }
};

TEST(ConfigHandlerTestGroup, initialize_returnsEpssSuccess_onFirstRun)
{
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->initialize());
}

TEST(ConfigHandlerTestGroup, initialize_returnsEpssFail_onSubsequentCalls)
{
    CHECK_EPSS_ERROR(EpssError::SUCCESS, m_ConfigHandler->initialize());
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->initialize());
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->initialize());
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->initialize());
}

TEST(ConfigHandlerTestGroup, initialize_returnEpssFail_onFileNotExisting)
{
    std::string path = m_ConfigHandler->getFile();
    CHECK_EPSS_ERROR(EpssError::FAIL, m_ConfigHandler->initialize());
}

// TEST(ConfigHandlerTestGroup, initial_returnEpssSuccess_onFileFound)
// {

// }

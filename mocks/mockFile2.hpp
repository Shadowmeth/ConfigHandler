#pragma once

#include "interfaces/IFile.hpp"
#include <string>
#include <vector>
#include <cstdint>
#include "types/wrapperUnorderedMap.hpp"

class MockFile2 : public IFile
{
public:

    std::unordered_map<std::string, bool> existingPaths;

    std::unordered_map<std::string, std::string> stringFiles;

    std::unordered_map<std::string, uint32_t> intFiles;

    std::vector<std::string> checkedPaths;
    std::vector<std::string> readStringPaths;
    std::vector<std::string> readIntPaths;

    std::vector<std::string> writtenPaths;
    std::string lastWrittenData;
    bool writeShouldFail{false};

    void addFile(const std::string &path, const std::string &value);
    void addFile(const std::string &path, uint32_t value);
    void addPath(const std::string &path);

    bool checkPathExists(const std::string&) override;

    bool readFileData(const std::string&, std::string&) override;

    bool readFileData(const std::string&, uint32_t&) override;

    bool writeFileData(const std::string&, const std::string&) override;

    void reset();
};

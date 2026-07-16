#include "mockFile2.hpp"

void MockFile2::addPath(const std::string &path)
{
    existingPaths[path] = true;
}

void MockFile2::addFile(const std::string &path, const std::string &value)
{
    existingPaths[path] = true;
    stringFiles[path] = value;
}

void MockFile2::addFile(const std::string &path, uint32_t value)
{
    existingPaths[path] = true;
    intFiles[path] = value;
}

bool MockFile2::checkPathExists(const std::string &path)
{
    checkedPaths.push_back(path);

    auto it = existingPaths.find(path);

    if (it == existingPaths.end())
    {
        return false;
    }

    return it->second;
}

bool MockFile2::readFileData(const std::string &path, std::string &value)
{
    readStringPaths.push_back(path);

    auto it = stringFiles.find(path);

    // iterator pointing to the end because no file found 
    if (it == stringFiles.end())
    {
        return false;
    }

    value = it->second;
    return true;
}

bool MockFile2::readFileData(const std::string &path, uint32_t &value)
{
    readIntPaths.push_back(path);

    auto it = intFiles.find(path);

    if (it == intFiles.end())
    {
        return false;
    }

    value = it->second;
    return true;
}

void MockFile2::reset()
{
    existingPaths.clear();

    stringFiles.clear();
    intFiles.clear();

    checkedPaths.clear();
    readStringPaths.clear();
    readIntPaths.clear();
}

bool MockFile2::writeFileData(const std::string &path, const std::string &data)
{
    writtenPaths.push_back(path);

    if (writeShouldFail)
        return false;

    lastWrittenData = data;

    // Behave like a real filesystem: what was written can be read back.
    existingPaths[path] = true;
    stringFiles[path] = data;
    return true;
}

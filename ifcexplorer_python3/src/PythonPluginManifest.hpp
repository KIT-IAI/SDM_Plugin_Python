#pragma once

#include <string>
#include <vector>
#include <functional>

#include "fs.hpp"

struct PythonPluginManifest
{
    std::string actionName;
    std::string popupName;
    std::string scriptName;
    fs::path manifestDir;
};

using RegisterManifestCallback = std::function<void(const PythonPluginManifest&)>;
using RemoveManifestCallback = std::function<bool(const std::string&)>;

std::vector<PythonPluginManifest> loadManifests(const fs::path& rootDir);
PythonPluginManifest loadManifest(const fs::path& pluginName);

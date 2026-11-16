#pragma once

#include <boost/filesystem/path.hpp>

#include <set>
#include <string>

namespace Slic3r {

enum class PluginDeleteChoice {
    Cancel,
    RetainData,
    RemoveData,
};

inline PluginDeleteChoice plugin_delete_choice(bool confirmed, bool remove_data)
{
    if (!confirmed)
        return PluginDeleteChoice::Cancel;
    return remove_data ? PluginDeleteChoice::RemoveData : PluginDeleteChoice::RetainData;
}

// Returns the private data directory for plugin_key, creating it when necessary.
// The caller must establish the plugin audit context before exposing this path to Python.
boost::filesystem::path plugin_storage_path(const std::string& plugin_key);

// Removes only plugin_key's private data directory. Missing data is not an error.
bool delete_plugin_storage(const std::string& plugin_key, std::string& error);

// Filament profile names used by the filament_qr plugin, read from its storage file
// filament_profiles.json. Empty when the plugin is not installed or has no profiles.
std::set<std::string> plugin_filament_profiles();

} // namespace Slic3r

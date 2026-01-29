#include "ResourcePath.hpp"
#include <mach-o/dyld.h>
#include <limits.h>
#include <unistd.h>
#include <iostream>

namespace engine::core
{
    std::string ResourcePath::s_BasePath;
    bool ResourcePath::s_Initialized = false;

    void ResourcePath::Initialize()
    {
        if (s_Initialized) return;

        char path[PATH_MAX];
        uint32_t size = sizeof(path);

        if (_NSGetExecutablePath(path, &size) == 0)
        {
            // resolve any symlinks and get the real path
            char realPath[PATH_MAX];
            if (realpath(path, realPath) != nullptr)
            {
                std::string execPath(realPath);

                // find the directory containing the executable
                size_t lastSlash = execPath.find_last_of('/');
                if (lastSlash != std::string::npos)
                {
                    std::string execDir = execPath.substr(0, lastSlash);

                    // if we're inside a .app bundle (path contains ".app/Contents/MacOS")
                    size_t appPos = execDir.find(".app/Contents/MacOS");
                    if (appPos != std::string::npos)
                    {
                        //  in a bundle
                        s_BasePath = execDir.substr(0, appPos) + ".app/Contents/Resources/resource/";
                    }
                    else
                    {
                        
                        // if same directory as executable
                        std::string tryPath = execDir + "/resource/";
                        if (access(tryPath.c_str(), F_OK) == 0)
                        {
                            s_BasePath = tryPath;
                        }
                        else
                        {
                            // if parent directory ("build/app" then "resource/")
                            lastSlash = execDir.find_last_of('/');
                            if (lastSlash != std::string::npos)
                            {
                                tryPath = execDir.substr(0, lastSlash) + "/resource/";
                                if (access(tryPath.c_str(), F_OK) == 0)
                                {
                                    s_BasePath = tryPath;
                                }
                            }
                        }
                    }
                }
            }
        }

        // fallback to relative path
        if (s_BasePath.empty())
        {
            s_BasePath = "resource/";
        }

        s_Initialized = true;

        #ifdef DEBUG
        std::cout << "ResourcePath initialized: " << s_BasePath << std::endl;
        #endif
    }

    std::string ResourcePath::Get(const std::string& relativePath)
    {
        Initialize();

        // if the path already starts with "resource/", strip it
        std::string cleanPath = relativePath;
        if (cleanPath.substr(0, 9) == "resource/")
        {
            cleanPath = cleanPath.substr(9);
        }

        return s_BasePath + cleanPath;
    }

    const std::string& ResourcePath::GetBasePath()
    {
        Initialize();
        return s_BasePath;
    }
}

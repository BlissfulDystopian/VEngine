#pragma once

#include <string>

namespace engine::core
{
    
    // utility class to resolve resource paths relative to the executable location.
    // ensures resources are found whether the app is launched from:
    // - Terminal (working directory = project root)
    // - Finder (working directory = / or ~)
    // - As a .app bundle (resources inside the bundle)
    
    class ResourcePath
    {
    private:
        static std::string          s_BasePath;
        static bool                 s_Initialized;

        static void                 Initialize();

    public:
        /**
         * Get the full path to a resource file.
         * @param relativePath Path relative to the resource directory (e.g., "shader/skybox/skybox.vert")
         * @return Full path to the resource
         */
        static std::string          Get(const std::string& relativePath);
        static const std::string&   GetBasePath();
    };
}

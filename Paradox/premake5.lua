project "Paradox"
    kind "StaticLib"
    language "C++"
    cppdialect "C++23"
    staticruntime "off"

    flags { "MultiProcessorCompile" }
    buildoptions { "/utf-8" }

    pchheader "pxpch.h"
    pchsource "src/pxpch.cpp"

    targetdir ("%{wks.location}/bin/" .. outputdir .. "/%{prj.name}")
    objdir ("%{wks.location}/bin-int/" .. outputdir .. "/%{prj.name}")

    files
    {
        "src/**.h",
        "src/**.cpp"
    }

    includedirs
    {
        "src",
        "vendor/spdlog/include",
        "vendor/juce/modules"
    }

    defines
    {
        "JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1",
        "JUCE_STANDALONE_APPLICATION=1",
        "JUCE_USE_CURL=0",
        "JUCE_WEB_BROWSER=0",
        "JUCE_USE_DIRECTWRITE=1",
        -- Module availability flags
        "JUCE_MODULE_AVAILABLE_juce_audio_basics=1",
        "JUCE_MODULE_AVAILABLE_juce_audio_devices=1",
        "JUCE_MODULE_AVAILABLE_juce_audio_formats=1",
        "JUCE_MODULE_AVAILABLE_juce_core=1",
        "JUCE_MODULE_AVAILABLE_juce_data_structures=1",
        "JUCE_MODULE_AVAILABLE_juce_events=1",
        "JUCE_MODULE_AVAILABLE_juce_graphics=1",
        "JUCE_MODULE_AVAILABLE_juce_gui_basics=1",
        "JUCE_MODULE_AVAILABLE_juce_gui_extra=1",
        "JUCE_MODULE_AVAILABLE_juce_audio_processors_headless=1",
        "JUCE_MODULE_AVAILABLE_juce_audio_processors=1",
        "JUCE_MODULE_AVAILABLE_juce_audio_utils=1"
    }

    filter "system:windows"
        systemversion "latest"
        defines
        {
            "PX_PLATFORM_WINDOWS",
            "NOMINMAX"
        }

    filter "configurations:Debug"
        defines "PARADOX_DEBUG"
        runtime "Debug"
        symbols "on"

    filter "configurations:Release"
        defines "PARADOX_RELEASE"
        runtime "Release"
        optimize "on"

    filter "configurations:Dist"
        defines "PARADOX_DIST"
        runtime "Release"
        optimize "on"

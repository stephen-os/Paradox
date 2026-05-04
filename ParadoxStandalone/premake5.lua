project "ParadoxStandalone"
    kind "WindowedApp"
    language "C++"
    cppdialect "C++23"
    staticruntime "off"

    targetdir ("%{wks.location}/bin/" .. outputdir .. "/%{prj.name}")
    objdir ("%{wks.location}/bin-int/" .. outputdir .. "/%{prj.name}")

    files
    {
        "src/**.h",
        "src/**.cpp",
        -- JUCE compilation time
        "%{wks.location}/Paradox/vendor/juce/modules/juce_core/juce_core_CompilationTime.cpp"
    }

    includedirs
    {
        "%{wks.location}/Paradox/src",
        "%{wks.location}/Paradox/vendor/spdlog/include",
        "%{wks.location}/Paradox/vendor/juce/modules"
    }

    links
    {
        "Paradox",
        "JUCE",
        "spdlog"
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

    buildoptions { "/utf-8" }

    filter "system:windows"
        systemversion "latest"
        defines
        {
            "PX_PLATFORM_WINDOWS",
            "NOMINMAX"
        }
        links
        {
            "kernel32",
            "user32",
            "gdi32",
            "winspool",
            "comdlg32",
            "advapi32",
            "shell32",
            "ole32",
            "oleaut32",
            "uuid",
            "odbc32",
            "odbccp32",
            "winmm",
            "wininet",
            "version",
            "ws2_32",
            "shlwapi",
            "imm32",
            "dwrite",
            "d2d1"
        }

    filter "configurations:Debug"
        defines { "PARADOX_DEBUG" }
        runtime "Debug"
        symbols "On"

    filter "configurations:Release"
        defines { "PARADOX_RELEASE" }
        runtime "Release"
        optimize "On"
        symbols "On"

    filter "configurations:Dist"
        defines { "PARADOX_DIST" }
        runtime "Release"
        optimize "On"
        symbols "Off"

workspace "Paradox"
    startproject "ParadoxStandalone"
    architecture "x64"
    flags { "MultiProcessorCompile" }
    configurations { "Debug", "Release", "Dist" }

    outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

group "Vendor"
    include "Paradox/vendor/spdlog"
    include "Paradox/vendor/juce"
group ""

group "Core"
    include "Paradox"
group ""

group "App"
    include "ParadoxStandalone"
group ""

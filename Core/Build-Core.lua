project "Core"
    kind "StaticLib"
    language "C++"
    cppdialect "C++20"
    targetdir "Binaries/%{cfg.buildcfg}"
    staticruntime "off"

    files { "Source/**.h", "Source/**.cpp", "Source/**.hpp", "../openGL/src/glad.c" }

    includedirs
    {
        "Source",
        "Source/External",

        "../glfw-3.4/include",
        "../openGL/include"
    }

    links
    {
        "glfw3"
    }

    targetdir ("../Binaries/" .. OutputDir .. "/%{prj.name}")
    objdir ("../Binaries/Intermediates/" .. OutputDir .. "/%{prj.name}")

    filter "system:windows"
       systemversion "latest"
       defines { }

    filter "configurations:Debug"
        defines { "DEBUG", "GLFW_INCLUDE_NONE" }
        runtime "Debug"
        symbols "On"
        libdirs { "../glfw-3.4/build/src/Debug" }

    filter "configurations:Release"
        defines { "RELEASE", "GLFW_INCLUDE_NONE" }
        runtime "Release"
        optimize "On"
        symbols "On"
        libdirs { "../glfw-3.4/build/src/Release" }

    filter "configurations:Dist"
        defines { "DIST", "GLFW_INCLUDE_NONE" }
        runtime "Release"
        optimize "On"
        symbols "Off"
        libdirs { "../glfw-3.4/build/src/Release" }
-- PrintOpenMenus: SKSE plugin that adds the console command PrintOpenMenus (short: pom),
-- which prints every open menu with the SWF file it loaded.
-- Built on the libxse CommonLibSSE plugin template (https://github.com/libxse/commonlibsse-template).

-- CommonLibSSE (libxse) is a git submodule; it targets the latest Steam runtime, 1.7.104.
includes("lib/commonlibsse")

set_project("PrintOpenMenus-SSE")
set_version("1.0.0")
set_license("GPL-3.0")  -- CommonLibSSE's license, with its modding exception (see EXCEPTIONS)
set_languages("c++23")
set_warnings("allextra")

add_rules("mode.debug", "mode.releasedbg")
set_defaultmode("releasedbg")  -- optimized, with a .pdb for crash loggers
add_rules("plugin.vsxmake.autoupdate")

target("PrintOpenMenus")
    add_rules("commonlibsse.plugin", {
        name = "PrintOpenMenus",
        author = "Victor",
        description = "Console command PrintOpenMenus: lists open menus with their SWF files",
        xse_minimum = "2.3.1"
    })

    add_files("src/**.cpp")
    add_headerfiles("src/**.h")
    add_includedirs("src")
    set_pcxxheader("src/pch.h")

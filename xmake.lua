set_xmakever("3.0.0")

set_project("CommonLibF4")
set_languages("c++23")
set_encodings("utf-8")
set_runtimes("MD")

add_rules("mode.debug", "mode.releasedbg")

-- Unity build toggle.
-- batchsize is the key xmake's unity_build rule reads (rules/c++/unity_build: extraconf.batchsize).
if os.getenv("COMMONLIB_FEATURE_UNITY_BUILD") == "TRUE" then
    add_rules("c++.unity_build", { batchsize = 16 })
end

-- Resolve feature toggles once so the same predicate drives both
-- add_requires() at the global scope and add_packages() inside the target.
local has_fmt   = has_config("commonlib_feature_fmt")
local has_ini   = has_config("commonlib_feature_ini")
local has_toml  = has_config("commonlib_feature_toml")
local has_json  = has_config("commonlib_feature_json")
local has_yaml  = has_config("commonlib_feature_yaml")
local has_xbyak = has_config("commonlib_feature_xbyak")
local has_vr    = has_config("commonlib_runtime_vr")
local has_og    = has_config("commonlib_runtime_og")
local has_ng    = has_config("commonlib_runtime_ng")
local has_ae    = has_config("commonlib_runtime_ae")

local has_glaze = has_toml or has_json or has_yaml or has_vr

-- Feature packages: spec + flag that decides whether the package is required.
-- Order is intentional (matches the historical ordering for vcpkg resolution).
local feature_packages = {
    { spec = "vcpkg::fmt",       enabled = has_fmt   },
    { spec = "vcpkg::glaze",     enabled = has_glaze },
    { spec = "vcpkg::xbyak",     enabled = has_xbyak },
    { spec = "vcpkg::simpleini", enabled = has_ini   },
}

for _, feature in ipairs(feature_packages) do
    if feature.enabled then
        add_requires(feature.spec)
    end
end

target("CommonLibF4", function()
    set_kind("static")
    set_default(os.scriptdir() == os.projectdir())

    add_files("src/**.cpp")
    add_includedirs("src", { public = true })
    set_pcxxheader("src/F4SE/Impl/PCH.hpp")

    -- Feature packages.
    for _, feature in ipairs(feature_packages) do
        if feature.enabled then
            add_packages(feature.spec, { public = true })
        end
    end

    -- Public compile definitions.
    add_defines(
        "WINVER=0x0A00",
        "_WIN32_WINNT=0x0A00",
        "WIN32_LEAN_AND_MEAN=1",
        "VC_EXTRALEAN=1",
        "NOMINMAX=1",
        "COMMONLIB_FEATURE_FMT=" .. (has_fmt   and "1" or "0"),
        "COMMONLIB_FEATURE_INI=" .. (has_ini   and "1" or "0"),
        "COMMONLIB_FEATURE_TOML=" .. (has_toml and "1" or "0"),
        "COMMONLIB_FEATURE_JSON=" .. (has_json and "1" or "0"),
        "COMMONLIB_FEATURE_YAML=" .. (has_yaml and "1" or "0"),
        "COMMONLIB_FEATURE_XBYAK=" .. (has_xbyak and "1" or "0"),
        "COMMONLIB_RUNTIME_VR=" .. (has_vr and "1" or "0"),
        "COMMONLIB_RUNTIME_OG=" .. (has_og and "1" or "0"),
        "COMMONLIB_RUNTIME_NG=" .. (has_ng and "1" or "0"),
        "COMMONLIB_RUNTIME_AE=" .. (has_ae and "1" or "0"),
        { public = true }
    )
    if has_ini then
        add_defines("SI_NO_CONVERSION=1", { public = true })
    end

    -- MSVC compile options.
    set_warnings("none")
    add_cxflags(
        "/arch:SSE4.2",
        "/bigobj",
        "/Brepro",
        "/diagnostics:caret",
        "/EHsc",
        "/external:W0",
        "/fp:contract",
        "/fp:except-",
        "/FS",
        "/guard:cf-",
        "/jumptablerdata",
        "/MP",
        "/nologo",
        "/options:strict",
        "/permissive-",
        "/sdl",
        "/utf-8",
        "/volatile:iso",
        "/volatileMetadata",
        "/Zc:__cplusplus",
        "/Zc:checkGwOdr",
        "/Zc:enumTypes",
        "/Zc:inline",
        "/Zc:preprocessor",
        "/Zc:templateScope",
        "/Zc:throwingNew",
        "/Zf",
        "/ZH:SHA_256",
        "/Zi",
        "/WX",
        "/Wall",
        "/wd4061",
        "/wd4200",
        "/wd4201",
        "/wd4263",
        "/wd4264",
        "/wd4266",
        "/wd4324",
        "/wd4365",
        "/wd4464",
        "/wd4514",
        "/wd4582",
        "/wd4583",
        "/wd4599",
        "/wd4623",
        "/wd4624",
        "/wd4625",
        "/wd4626",
        "/wd4668",
        "/wd4710",
        "/wd4711",
        "/wd4714",
        "/wd4820",
        "/wd4866",
        "/wd4868",
        "/wd5024",
        "/wd5026",
        "/wd5027",
        "/wd5045",
        "/wd5220",
        "/wd5246",
        "/wd5291",
        { public = true, force = true }
    )

    if is_mode("release", "releasedbg") then
        -- /GL and /LTCG are intentionally omitted: the plugin DLL must stay
        -- LTO-free so the detour trampolines it installs are not broken.
        add_cxflags("/Gw", "/Ob2", "/O2", { public = true, force = true })
        add_ldflags("/incremental:no", "/opt:icf=2", "/opt:ref", { public = true, force = true })
    end

    add_ldflags("/brepro", "/debug:full", "/nologo", "/wx", { public = true, force = true })

    add_syslinks(
        "advapi32",
        "bcrypt",
        "d3d11",
        "d3dcompiler",
        "dbghelp",
        "dxgi",
        "ole32",
        "shell32",
        "user32",
        "version",
        "ws2_32",
        { public = true }
    )
end)
#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import os
import json
import sys
from pathlib import Path
from shlex import split as shlex_split
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "RYOEA4",  # USA
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

# The compilers are commercial software, so this project does not download them.
if args.mode == "configure" and args.compilers is None:
    sys.exit("Give the folder with your own copy of the compilers: --compilers DIR (see README.md)")

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-2"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.9.1"
config.objdiff_tag = "v3.8.3"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.3"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-gdwarf-2")
if args.map:
    config.ldflags.append("-mapunused")
    config.ldflags.append("-listclosure")

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions on",  # the program has extab/extabindex sections
    "-O4,p",
    "-inline auto",
    "-use_lmw_stmw on",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-enc SJIS",
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    cflags_base.extend(["-sym dwarf-2", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# REL flags
cflags_rel = [
    *cflags_base,
    "-sdata 0",
    "-sdata2 0",
]

# Family proven by exact matches: GC/3.0a3 .. GC/3.0a5.2 give identical code so far; Wii/1.x and GC/2.x do not.
config.linker_version = "GC/3.0a5.2"


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": objects,
    }


# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": config.linker_version,
        "cflags": cflags_rel,
        "progress_category": "game",
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    {
        "lib": "Runtime.PPCEABI.H",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(NonMatching, "Runtime.PPCEABI.H/global_destructor_chain.c"),
            Object(NonMatching, "Runtime.PPCEABI.H/__init_cpp_exceptions.cpp"),
        ],
    },
]


# Nintendo/Metrowerks libraries: sources from the Wii Sports decompilation (doldecomp/ogws, CC0), listed in config/RYOEA4/libs.json
def ogws(path: str) -> List[str]:
    base = shlex_split(OGWS_BASE, posix=False)
    for prefix, flags in OGWS_FLAGS:
        if path.startswith(prefix):
            return base + shlex_split(flags, posix=False)
    raise ValueError(path)


OGWS_BASE = """-nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -O4,p -inline auto
-pragma "cats off" -pragma "warn_notinlined off" -maxerrors 1 -nosyspath -RTTI off -fp_contract on -str reuse
-i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -DBUILD_VERSION=1 -DVERSION_RSPE01_01
-DNW4R_BIG_ENDIAN -ir libs/ogws/include/revolution/BTE -DREVOLUTION -DNDEBUG -DNW4R_DISABLE_MAPFILE -DEGG_RELEASE
-DRP_PRODUCT -DNW4R_PRODUCT -DNW4R_VERSION=20070608 -W off"""
OGWS_NW = "-enc SJIS -fp_contract off -ipa file -i libs/ogws/include/nw4r"
OGWS_RT = "-use_lmw_stmw on -str reuse,pool,readonly -fp_contract off -D_IEEE_LIBM"
OGWS_FLAGS = [
    ("nw4r/g3d/g3d_scnrfl", "-enc SJIS -fp_contract on -use_lmw_stmw on -inline deferred -i libs/ogws/include/nw4r"),
    ("nw4r/", OGWS_NW),
    ("egg/", "-enc SJIS -use_lmw_stmw on -str reuse,pool,readonly -i libs/ogws/include/nw4r -ir libs/ogws/include/egg -Cpp_exceptions on"),
    ("runtime/", OGWS_RT),
    ("MSL/", OGWS_RT),
    ("MetroTRK/", "-use_lmw_stmw on -str reuse,pool,readonly -inline deferred -sdata 0"),
    ("revolution/", "-enc SJIS -fp_contract off -ipa file"),
    ("RVLFaceLib/", "-enc SJIS -fp_contract off -Cpp_exceptions on -ipa file"),
    ("homebuttonMiniLib/", "-sdata 0 -sdata2 0 -enc SJIS -lang=c++ -fp_contract off -ipa file -i libs/ogws/include/nw4r -i libs/ogws/include/homeButtonMiniLib"),
]
with open(f"config/{config.version}/linked.json") as f:
    OGWS_LINKED = set(json.load(f))
with open(f"config/{config.version}/libs.json") as f:
    for path in json.load(f):
        config.libs.append(
            {
                "lib": "ogws_" + path.replace("/", "_"),
                "mw_version": "GC/2.7" if path.startswith("MetroTRK") else config.linker_version,
                "cflags": ogws(path),
                "progress_category": "sdk",
                "src_dir": "libs/ogws/src",
                "objects": [Object(path in OGWS_LINKED, path)],
            }
        )


# Nintendo libraries from the Wii Menu decompilation (koopthekoopa/wii-ipl, CC0), listed in config/RYOEA4/ipl.json
IPL_BASE = """-nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -O4,p -inline auto -pragma "cats off"
-pragma "warn_notinlined off" -maxerrors 1 -nosyspath -RTTI off -fp_contract on -str reuse -D_REVOLUTION -DBUILD_VERSION=0 -DVERSION_43U
-DNDEBUG=1 -DTARGET_RVL -W off """ + " ".join("-i libs/ipl/" + x for x in (
    "include", "include/global", "libs/MetroTRK/include", "libs/Runtime/include", "libs/MSL/include", "libs/RVL_SDK/include", "libs/RevoEX/include",
    "libs/NW4R/include", "libs/RVLMiddleware/TMC_JPEG/include", "libs/RVLFaceLib/include", "libs/EGG/include")
) + " -ir libs/ipl/libs/RVL_SDK/include/private/bte -i libs/ipl/libs/RVL_SDK/include/private/bte"
IPL_RT = "-use_lmw_stmw on -str reuse,pool,readonly -fp_contract off -gccinc -D_IEEE_LIBM"
IPL_FLAGS = [
    ("/Runtime/", IPL_RT),
    ("/MSL/", "-ipa file -str reuse,pool,readonly -fp_contract off -use_lmw_stmw on"),
    ("/MetroTRK/", IPL_RT + " -inline deferred -sdata 0"),
    ("", "-ipa file -fp_contract off -enc SJIS"),
]
# Libraries from other public decompilations; the setting per file was found with tools/wb/test_ext.py
EXT_BASE = """-nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -O4,p -inline auto -maxerrors 1 -nosyspath
-RTTI off -str reuse -W off -DNDEBUG=1"""
EXT_PETARI = " ".join("-i libs/petari/" + x for x in (
    "include", "libs/MSL_C++/include", "libs/MSL_C/include", "libs/MetroTRK/include", "libs/RVLFaceLib/include", "libs/RVL_SDK/include",
    "libs/Runtime/include", "libs/nw4r/include", "src/RVL_SDK/bte")
) + " -ir libs/petari/libs/MSL_C/include -ir libs/petari/libs/MSL_C++/include -ir libs/petari/libs/RVL_SDK/include/revolution/bte -DREVOLUTION -d VERSION=1 -d RMGJ01=0 -d RMGE01=1 -d RMGP01=2 -d RMGK01=3 -d SHIELD=4"
EXT_FLAGS = {
    "petari": EXT_BASE + " -enc SJIS " + EXT_PETARI,
    "mkw": EXT_BASE.replace("-nosyspath", "-gccinc -nostdinc") + " -enc SJIS -DREVOKART -func_align 4 "
    + " ".join("-i libs/mkw/" + x for x in ("include", "src", "lib/MSL/include", "lib/MSL/src", "lib")),
}
EXT_VARIANT = {
    "ipa": "-ipa file -fp_contract off", "ipa contract": "-ipa file -fp_contract on", "plain": "-fp_contract off",
    "exc": "-ipa file -fp_contract off -Cpp_exceptions on", "s52": "-ipa file", "s50": "-ipa file", "w10": "-ipa file",
}
EXT_COMPILER = {"s50": "GC/3.0a5", "w10": "Wii/1.0"}
EXT_CHOICE = {}
if os.path.exists(f"config/{config.version}/ext_flags.json"):
    with open(f"config/{config.version}/ext_flags.json") as f:
        EXT_CHOICE = json.load(f)


def external_flags(path: str) -> List[str]:
    kind = path.split("/")[0]
    variant = EXT_VARIANT[EXT_CHOICE[path]]
    if "TRK" in path:
        variant = variant.replace("-ipa file", "")
    runtime = "-use_lmw_stmw on -str reuse,pool,readonly -fp_contract off -gccinc -common off"
    extra = ""
    if "Runtime" in path or "/runtime/" in path:
        extra = runtime + " -ipa off"
    elif "TRK" in path:
        extra = runtime + " -inline deferred,auto -sdata 0 -sdata2 0"
    elif "MSL" in path:
        extra = "-str reuse,pool,readonly -use_lmw_stmw on"
    base = EXT_FLAGS[kind].replace(" -enc SJIS", "") if "TRK" in path else EXT_FLAGS[kind]
    return shlex_split(f"{base} -i libs/{os.path.dirname(path)} {variant} {extra}", posix=False)


def library_flags(path: str) -> List[str]:
    if path.split("/")[0] in EXT_FLAGS:
        return external_flags(path)
    return shlex_split(IPL_BASE + " " + next(f for k, f in IPL_FLAGS if k in path), posix=False)


for source in ("ipl", "petari", "mkw"):
    listing = f"config/{config.version}/{source}.json"
    if not os.path.exists(listing):
        continue
    with open(listing) as f:
        for path in json.load(f):
            config.libs.append(
                {
                    "lib": path.rsplit(".", 1)[0].replace("/", "_"),
                    "mw_version": "GC/2.7" if "/MetroTRK/" in path else EXT_COMPILER.get(EXT_CHOICE.get(path, ""), config.linker_version),
                    "cflags": library_flags(path),
                    "progress_category": "sdk",
                    "src_dir": "libs",
                    "objects": [Object(NonMatching, path)],
                }
            )

# Further parts of library files that share an address range with others (see tools/wb/lib_parts.py)
if os.path.exists(f"config/{config.version}/parts.json"):
    with open(f"config/{config.version}/parts.json") as f:
        for path in json.load(f):
            source = path.split("/", 2)[2]  # parts/2/petari/src/...
            ours = source.startswith("ogws/src/")
            flags = ogws(source[len("ogws/src/"):]) if ours else library_flags(source)
            config.libs.append(
                {
                    "lib": path.rsplit(".", 1)[0].replace("/", "_"),
                    "mw_version": "GC/2.7" if "MetroTRK/" in source else EXT_COMPILER.get(EXT_CHOICE.get(source, ""), config.linker_version),
                    "cflags": flags + ["-i", ".", "-i", "libs/" + os.path.dirname(source)],
                    "progress_category": "sdk",
                    "src_dir": "libs",
                    "objects": [Object(NonMatching, path)],
                }
            )

# The game's own code (see tools/wb/make_src.py)
cflags_game = shlex_split(
    """-gccext on -nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions on -O4,p -inline off
-use_lmw_stmw on -maxerrors 5 -nosyspath -RTTI off -fp_contract on -str reuse -enc SJIS -W off -i include""",
    posix=False,
)
with open(f"config/{config.version}/game.json") as f:
    generated = json.load(f)
GAME_FLAGS = {}
if os.path.exists(f"config/{config.version}/game_flags.json"):  # files that need their own setting (wb-flags comment)
    with open(f"config/{config.version}/game_flags.json") as f:
        GAME_FLAGS = json.load(f)
GAME_CC = {}
if os.path.exists(f"config/{config.version}/game_cc.json"):  # library files built with another compiler version (wb-cc comment)
    with open(f"config/{config.version}/game_cc.json") as f:
        GAME_CC = json.load(f)


def game_options(path):
    options = {"extra_cflags": shlex_split(GAME_FLAGS[path])} if path in GAME_FLAGS else {}
    if path in GAME_CC:
        options["mw_version"] = GAME_CC[path]
        if GAME_CC[path].startswith("GC/2"):  # options the older compiler does not know
            options["cflags"] = shlex_split(" ".join(cflags_game).replace("-gccext on ", "").replace("-enc SJIS ", ""), posix=False)
    return options


for lib, category in (("game", "game"), ("lib", "sdk")):  # lib = library code without a known source
    config.libs.append(
        {
            "lib": lib,
            "mw_version": config.linker_version,
            "cflags": cflags_game,
            "progress_category": category,
            "objects": [Object(NonMatching, path, **game_options(path)) for path in generated if path.startswith(lib + "/")],
        }
    )


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects


# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("sdk", "SDK Code"),
]
config.progress_each_module = args.verbose
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)

#!/usr/bin/env python3
import glob
import argparse
import sys
import os
import time
import subprocess
import re
import tempfile
import platform
from shutil import which
from ninja import BIN_DIR
from pathlib import Path
# local copy as the pip version doesn't have dyndeps in build() func
import ninja_syntax

os.environ['WINEDEBUG'] = '-all'
os.environ['TMPDIR'] = tempfile.gettempdir()
# MoltenVK logs can flood stdout on macOS when Wine/Wibo child processes start.
# Keep this overrideable from the shell by using setdefault.
os.environ.setdefault('MVK_CONFIG_LOG_LEVEL', '0')

has_wine = bool(which('wine'))
has_wibo = bool(which('wibo'))
has_cpp = bool(which('cpp'))

# Native preprocesor doesn't work under WSL or MacOs
if "microsoft-standard" in platform.uname().release or platform.system() == 'Darwin':
    has_cpp = False

def parse_arguments():
    parser = argparse.ArgumentParser(description='MGS Ninja build script generator')

    # Optional
    parser.add_argument('--psyq_path', type=str, default=os.environ.get("PSYQ_SDK") or "../../psyq_sdk",
                        help='Path to the root of the cloned PSYQ repo')
    parser.add_argument('--variant', type=str, default='main_exe', choices=['main_exe', 'vr_exe', 'spanish', 'dev_exe'],
                        help='Variant to build: main_exe for MGS Integral Disc 1/2 (SLPM_862.47/SLPM_862.48), vr_exe for MGS Integral VR Disc (SLPM_862.49), spanish for MGS PAL Spanish Disc 1/2 (SLES-01734 MGS1.EXE/MGS2.EXE; main exe and the title overlay), dev_exe for non-matching build with debug mods that can be freely modified and loaded into an emulator')

    args = parser.parse_args()

    args.psyq_path = os.path.relpath(args.psyq_path).replace("\\","/")

    args.obj_directory = 'obj'
    if args.variant == 'vr_exe':
        args.obj_directory = 'obj_vr'
    elif args.variant == 'spanish':
        args.obj_directory = 'obj_spanish'
    elif args.variant == 'dev_exe':
        args.obj_directory = 'obj_dev'

    args.defines = ['PSX']
    if args.variant == 'spanish':
        args.defines += ['PAL', 'SPANISH']
    else:
        args.defines += ['NTSC']
        args.defines += ['INTEGRAL']
    if args.variant == 'vr_exe':
        args.defines += ['VR_EXE']
    elif args.variant == 'dev_exe':
        args.defines += ['DEV_EXE']

    print("psyq_path = " + args.psyq_path)
    return args

def prefix(pfx, cmd):
    if pfx == "wibo" and has_wibo:
        return f"wibo {cmd}"
    if has_wine:
        return f"wine {cmd}"
    return cmd

def ninja_run():
    ninja = os.path.join(BIN_DIR, 'ninja')
    ninja_args = [] # TODO: pass through args to ninja?

    # warnings that were probably in the original code
    # TODO: hide these when building locally
    warning_whitelist = [
        # in mts
        r'mts_new\.c:\d+: warning: control reaches end of non-void function',
        r'mts_new\.c:\d+: warning: `exception_mes\' defined but not used',
        # in sound
        r'sd_cli\.c:\d+: warning: control reaches end of non-void function',
        r'sd_drv\.c:\d+: warning: unused variable `temp\'',
        r'sd_drv\.c:\d+: warning: `fade_time\' might be used uninitialized in this function',
        r'sd_main\.c:\d+: warning: unused variable `buffer\'',
        # in chara
        r'torture\.c:\d+: warning: unused variable `pad\'',
        # in font
        r'font\.c:\d+: warning: `m2\' might be used uninitialized in this function',
        # in game
        r'alert\.c:\d+: warning: `set_song2\' defined but not used',
        r'control\.c:\d+: warning: `vy\' might be used uninitialized in this function',
        r'motion\.c:\d+: warning: `time\' might be used uninitialized in this function',
        r'motion\.c:\d+: warning: unused variable `unused\'',
        r'motion\.c:\d+: warning: `next_bit_pos\' might be used uninitialized in this function',
        r'motion\.c:\d+: warning: `next_data\' might be used uninitialized in this function',
        r'motion\.c:\d+: warning: `pos\' might be used uninitialized in this function',
        r'motion\.c:\d+: warning: `b_pos\' might be used uninitialized in this function',
        r'sndtst\.c:\d+: warning: `name\' might be used uninitialized in this function',
        r'sndtst\.c:\d+: warning: `code\' might be used uninitialized in this function',
        r'select\.c:\d+: warning: `proc_id\' might be used uninitialized in this function',
        r'select\.c:\d+: warning: `entry_name\' might be used uninitialized in this function',
        # in kojo
        r'm1e1came\.c:\d+: warning: unused variable `svect1\'',
        # in libdg
        r'chanl\.c:\d+: warning: `unused\' defined but not used',
        # in libfs
        r'select\.c:\d+: warning: control reaches end of non-void function',
        r'select\.c:\d+: warning: unsigned int format, pointer arg \(arg 2\)',
        # in main
        r'mgs\.c:\d+: warning: control reaches end of non-void function',
        # in memcard
        r'memcard\.c:\d+: warning: `op\' might be used uninitialized in this function',
        r'memcard\.c:\d+: warning: `count\' might be used uninitialized in this function',
        r'memcard\.c:\d+: warning: `return\' with no value, in function returning non-void',
        # in menu
        r'item\.c:\d+: warning: `state\' might be used uninitialized in this function',
        r'radar\.c:\d+: warning: `pWalls\' might be used uninitialized in this function',
        r'radar\.c:\d+: warning: `ppWalls\' might be used uninitialized in this function',
        r'radiomem\.c:\d+: warning: unused variable `pad\'',
        r'radiomes\.c:\d+: warning: unused variable `pad\'',
        # in okajima
        r'blur\.c:\d+: warning: unused variable `pad1\'',
        r'blur\.c:\d+: warning: unused variable `pad2\'',
        r'blur\.c:\d+: warning: unused variable `pad3\'',
        # in thing
        r'door\.c:\d+: warning: unused variable `pad\'',
        r'sphere.c:\d+: warning: `xoff\' might be used uninitialized in this function',
        r'sphere.c:\d+: warning: `yoff\' might be used uninitialized in this function',
        r'sphere.c:\d+: warning: `tpage\' might be used uninitialized in this function',
        r'sphere.c:\d+: warning: `clut\' might be used uninitialized in this function',
        r'sphere.c:\d+: warning: `u0\' might be used uninitialized in this function',
        r'sphere.c:\d+: warning: `v0\' might be used uninitialized in this function',
        r'sphere.c:\d+: warning: `u1\' might be used uninitialized in this function',
        r'sphere.c:\d+: warning: `v1\' might be used uninitialized in this function',
        r'sphere2.c:\d+: warning: `xoff\' might be used uninitialized in this function',
        r'sphere2.c:\d+: warning: `yoff\' might be used uninitialized in this function',
        r'sphere2.c:\d+: warning: `tpage\' might be used uninitialized in this function',
        r'sphere2.c:\d+: warning: `clut\' might be used uninitialized in this function',
        r'sphere2.c:\d+: warning: `u0\' might be used uninitialized in this function',
        r'sphere2.c:\d+: warning: `v0\' might be used uninitialized in this function',
        r'sphere2.c:\d+: warning: `u1\' might be used uninitialized in this function',
        r'sphere2.c:\d+: warning: `v1\' might be used uninitialized in this function',
        # in takabe
        r'ending2\.c:\d+: warning: unused variable `pad\'',
        r'ending2\.c:\d+: warning: `var_s1\' might be used uninitialized in this function',
        r'ending2\.c:\d+: warning: `var_s6\' might be used uninitialized in this function',
        r'mosaic\.c:\d+: warning: unused variable `unused\'',
        r'vib_edit.c:\d+: warning: too many arguments for format',
        # in anime (misc.)
        r'rcm2\.c:\d+: warning: unused variable `mat\'',
        r'smoke\.c:\d+: warning: `s00a_dword_800C34C8\' defined but not used',
        r'smoke3\.c:\d+: warning: unused variable `unused\'',
        r'jspark\.c:\d+: warning: unused variable `unused\'',
    ]

    if os.environ.get('APPVEYOR'):
        with subprocess.Popen([ninja] + ninja_args, stdout=subprocess.PIPE, encoding='utf8') as proc:
            for line in proc.stdout:
                sys.stdout.write(line)
                if 'warning: ' in line:
                    found = False
                    for whitelisted in warning_whitelist:
                        if re.search(whitelisted, line):
                            found = True
                            break
                    if not found:
                        print('^ this warning must be fixed in order to merge', file=sys.stderr)
                        print('.. and all other warnings minus these:')
                        for whitelisted in warning_whitelist:
                            print('    ', whitelisted)
                        sys.exit(1)
            return proc.wait()
    else:
        return subprocess.call([ninja] + ninja_args)

args = parse_arguments()

f = open("build.ninja", "w")
ninja = ninja_syntax.Writer(f)

ninja.variable("psyq_path", args.psyq_path)
ninja.newline()

ninja.variable("psyq_path_backslashed", args.psyq_path.replace('/', '\\'))
ninja.newline()

ninja.variable("psyq_asmpsx_44_exe", prefix("wibo", "$psyq_path/psyq_4.4/bin/asmpsx.exe"))
ninja.newline()

preprocessor_defines = ' '.join(f'-D{define}' for define in args.defines)

if has_cpp:
    ninja.variable("psyq_c_preprocessor_44_exe", f"cpp -nostdinc {preprocessor_defines}")
else:
    ninja.variable("psyq_c_preprocessor_44_exe", prefix("wine", f"$psyq_path/psyq_4.4/bin/cpppsx.exe {preprocessor_defines}"))
ninja.newline()

ninja.variable("psyq_cc_44_exe", prefix("wine", "$psyq_path/psyq_4.4/bin/cc1psx.exe"))
ninja.newline()

ninja.variable("psyq_aspsx_44_exe", prefix("wibo", "$psyq_path/psyq_4.4/bin/aspsx.exe"))
ninja.newline()

if has_cpp:
    ninja.variable("psyq_c_preprocessor_43_exe", f"cpp -nostdinc {preprocessor_defines}")
else:
    ninja.variable("psyq_c_preprocessor_43_exe", prefix("wine", f"$psyq_path/psyq_4.3/bin/cpppsx.exe {preprocessor_defines}"))
ninja.newline()

ninja.variable("psyq_cc_43_exe", prefix("wine", "$psyq_path/psyq_4.3/bin/cc1psx.exe"))
ninja.newline()

ninja.variable("psyq_aspsx_2_56_exe", prefix("wibo", "$psyq_path/aspsx/2.56/aspsx.exe"))

ninja.variable("psyq_aspsx_2_81_exe", prefix("wibo", "$psyq_path/aspsx/2.81/aspsx.exe"))

ninja.variable("psyq_psylink_exe", prefix("wibo", "$psyq_path/psyq_4.4/bin/psylink.exe"))
ninja.newline()

ninja.variable("psyq_psylink_overlay_fopen_mod_exe", prefix("wibo", "$psyq_path/psyq_4.4/bin/psylink_overlay_fopen_mod.exe"))
ninja.newline()

# MGS source directory
ninja.variable("src_dir", "../source")
ninja.newline()
# external library directory
ninja.variable("module_dir", "../module")
ninja.newline()

if args.variant == 'vr_exe':
    ninja.variable("psx_incdir", "/psyq_4.5/include")
else:
    ninja.variable("psx_incdir", "/psyq_4.4/include")
ninja.newline()

# /l = produce linkable output file
# /q = run quietly
ninja.rule("psyq_asmpsx_assemble", "$psyq_asmpsx_44_exe /l /q $in,$out", "Assemble $in -> $out")
ninja.newline()

includes = "-I " + args.psyq_path + "$psx_incdir" + " -I $src_dir"
# Search the project's common header paths
includes += " -I $src_dir/include"
# Search "system" and "game" library paths
includes += " -I $src_dir/libgv"
includes += " -I $src_dir/libdg"
includes += " -I $src_dir/libfs"
includes += " -I $src_dir/libhzd"
includes += " -I $src_dir/libgcl"
includes += " -I $src_dir/game"
# Search external library header paths
includes += " -I $module_dir/include"

ninja.rule("psyq_c_preprocess_44", "$psyq_c_preprocessor_44_exe -undef -D__GNUC__=2 -D__OPTIMIZE__ " + includes + " -lang-c -Dmips -D__mips__ -D__mips -Dpsx -D__psx__ -D__psx -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D__CHAR_UNSIGNED__ -D_LANGUAGE_C -DLANGUAGE_C $in $out", "Preprocess $in -> $out")
ninja.newline()

ninja.rule("convert_c_encoding", f"{sys.executable} $src_dir/../build/convjp.py $in $out", "Convert $in from UTF-8 to EUC-JP")
ninja.newline()

# generate header deps, adds edges to the build graph for the next build -M option will write header deps
ninja.rule("psyq_c_preprocess_44_headers", "$psyq_c_preprocessor_44_exe -M -undef -D__GNUC__=2 -D__OPTIMIZE__ " + includes + " -lang-c -Dmips -D__mips__ -D__mips -Dpsx -D__psx__ -D__psx -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D__CHAR_UNSIGNED__ -D_LANGUAGE_C -DLANGUAGE_C $in $out", "Preprocess for includes $in -> $out")
ninja.newline()

ninja.rule("header_deps", f"{sys.executable} $src_dir/../build/hash_include_msvc_formatter.py $in $out", "Include deps fix $in -> $out", deps="msvc")
ninja.newline()

ninja.rule("asm_include_preprocess_44", f"{sys.executable} $src_dir/../build/include_asm_preprocess.py {args.obj_directory} $in $out", "Include asm preprocess $in -> $out")
ninja.newline()

ninja.rule("asm_include_postprocess", f"{sys.executable} $src_dir/../build/include_asm_fixup.py $in $out", "Include asm postprocess $in -> $out")
ninja.newline()

ninja.variable("gSize", "8")
ninja.newline()

ninja.rule("psyq_cc_44", "$psyq_cc_44_exe -quiet -O2 -G $gSize -g0 -Wall $in -o $out""", "Compile $in -> $out")
ninja.newline()

# The PAL mts library (Nov 12 1998) was built with -O3 (= -O2 -finline-functions): that is what makes
# cc defer the output of small functions and gives the PAL function order of mts_new/mts_pad
ninja.rule("psyq_cc_44_o3", "$psyq_cc_44_exe -quiet -O3 -G $gSize -g0 -Wall $in -o $out", "Compile $in -> $out")
ninja.newline()

ninja.rule("psyq_aspsx_assemble_44", "$psyq_aspsx_44_exe -q -G $gSize $in -o $out", "Assemble $in -> $out")
ninja.newline()

ninja.rule("psyq_aspsx_assemble_2_81", "$psyq_aspsx_2_81_exe -q -G $gSize $in -o $out", "Assemble $in -> $out")
ninja.newline()

# For some reason 4.3 cc needs TMPDIR set to something that exists else it will just die with "cc1psx.exe: /cta04280: No such file or directory"
ninja.rule("psyq_cc_43", "$psyq_cc_43_exe -quiet -O2 -G $gSize -g0 -Wall $in -o $out", "Compile $in -> $out")
ninja.newline()

ninja.rule("fix_bss43", f"{sys.executable} $src_dir/../build/fix_bss43.py $in $out", "Place cc 4.3 bss like cc 4.4 $in -> $out")
ninja.newline()

ninja.rule("psyq_aspsx_assemble_2_56", "$psyq_aspsx_2_56_exe -q $in -o $out", "Assemble $in -> $out")
ninja.newline()

# VR-DISC links with Runtime Library Release 4.5
psyq_lib = f'{args.psyq_path}/psyq_4.5/lib' if args.variant == 'vr_exe' else f'{args.psyq_path}/psyq_4.3/lib' if args.variant == 'spanish' else f'{args.psyq_path}/psyq_4.4/lib'

ninja.rule("linker_command_file_preprocess", f"{sys.executable} $src_dir/../build/linker_command_file_preprocess.py $in {psyq_lib} $out {' '.join(args.defines)} $overlay $overlay_suffix", "Preprocess $in -> $out")
ninja.newline()

ninja.rule("psylink", f"$psyq_psylink_exe /l {psyq_lib} /c /n 4000 /q /gp .sdata /m \"@$src_dir/../{args.obj_directory}/linker_command_file$suffix.txt\",$src_dir/../{args.obj_directory}/_mgsi$suffix.cpe,$src_dir/../{args.obj_directory}/asm$suffix.sym,$src_dir/../{args.obj_directory}/asm$suffix.map", "Link $out")
ninja.newline()

ninja.rule("create_dummy_file_overlays", f"{sys.executable} $src_dir/../build/create_dummy_file.py $src_dir/../{args.obj_directory}/$overlay_bin $src_dir/../{args.obj_directory}/$overlay_bss_bin", "Create dummy files $overlay_bin, $overlay_bss_bin")
ninja.newline()

ninja.rule("psylink_overlay_fopen_mod", f"$psyq_psylink_overlay_fopen_mod_exe /l {psyq_lib} /c /n 4000 /q /gp .sdata /m \"@$src_dir/../{args.obj_directory}/linker_command_file$suffix.txt\",$src_dir/../{args.obj_directory}/_mgsi$suffix.cpe,$src_dir/../{args.obj_directory}/asm$suffix.sym,$src_dir/../{args.obj_directory}/asm$suffix.map", "Link (uninitialized) $out")
ninja.newline()

ninja.rule("uninitializer", f"{sys.executable} $src_dir/../build/uninitializer.py inject $in $out", "Uninitializer $in -> $out")
ninja.newline()

# TODO: update the tool so we can set the output name optionally
# cmd /c doesn't like forward slashed relative paths
ninja.rule("cpe2exe", prefix("wine", "cmd /c \"$psyq_path_backslashed\\psyq_4.3\\bin\\cpe2exe.exe -CJ $in > NUL\""), "cpe2exe $in -> $out")
ninja.newline()

ninja.rule("hash_check", f"{sys.executable} $src_dir/../build/compare.py $in", "Hash check $in")
ninja.newline()

def create_psyq_ini(sdkDir, psyqDir):
    data = ""
    with open(sdkDir + "/" + psyqDir + "/bin/psyq.ini.template", 'r') as file:
        data = file.read()
    data = data.replace("$PSYQ_PATH", sdkDir + "/" + psyqDir)
    data = data.replace("/", "\\")
    ini_file = open(sdkDir + "/" + psyqDir + "/bin/psyq.ini", "w")
    ini_file.write(data)

def init_psyq_ini_files(sdkDir):
    create_psyq_ini(sdkDir, "psyq_4.3")
    create_psyq_ini(sdkDir, "psyq_4.4")

def get_files_recursive(path, ext):
    collectedFiles = []
    # r=root, d=directories, f = files
    for r, d, f in os.walk(path):
        for file in f:
            if file.endswith(ext):
                collectedFiles.append(os.path.join(r, file))
    return collectedFiles

def get_file_global_size(file):
    global_list = [
        "/chara/snake/afterse.c",
        "/chara/snake/shadow.c",
        "/chara/snake/sna_init.c",
        "/chara/snake/snake.c",
        "/chara/snake_vr/sna_init.c",
        "/font/font.c",
        "/game/alert.c",
        "/game/area.c",
        "/game/camera.c",
        "/game/chara.c",
        "/game/control.c",
        "/game/delay.c",
        "/game/gamed.c",
        "/game/homing.c",
        "/game/loader.c",
        "/game/map.c",
        "/game/motion.c",
        "/game/object.c",
        "/game/over.c",
        "/game/script.c",
        "/game/g_sound.c",
        "/game/target.c",
        "/kojo/m1e1catr.c",
        "/libdg/bound.c",
        "/libdg/chanl.c",
        "/libdg/divide.c",
        "/libdg/frame.c",
        "/libdg/light.c",
        "/libdg/loader.c",
        "/libdg/matrix.c",
        "/libdg/obj.c",
        "/libdg/opack.c",
        "/libdg/palette.c",
        "/libdg/pos.c",
        "/libdg/prim.c",
        "/libdg/pshade.c",
        "/libdg/screen.c",
        "/libdg/shade.c",
        "/libdg/sort.c",
        "/libdg/text.c",
        "/libdg/trans.c",
        "/libgcl/basic.c",
        "/libgcl/command.c",
        "/libgcl/expr.c",
        "/libgcl/gcl_init.c",
        "/libgcl/parse.c",
        "/libgcl/variable.c",
        "/libgv/actor.c",
        "/libgv/cache.c",
        "/libgv/debug.c",
        "/libgv/gvd.c",
        "/libgv/near.c",
        "/libgv/memory.c",
        "/libgv/message.c",
        "/libgv/pad.c",
        "/libgv/resident.c",
        "/libgv/strcode.c",
        "/libgv/util.c",
        "/libhzd/bind.c",
        "/libhzd/dynamic.c",
        "/libhzd/hzdd.c",
        "/libhzd/level.c",
        "/libhzd/nagivate.c",
        "/libhzd/near.c",
        "/libhzd/online.c",
        "/libhzd/route.c",
        "/libhzd/surface.c",
        "/libhzd/trap.c",
        "/libsio/dummy.c",
        "/main/mgs.c",
        "/menu/datasave.c",
        "/menu/debug.c",
        "/menu/item.c",
        "/menu/jimaku.c",
        "/menu/life.c",
        "/menu/menuman.c",
        "/menu/radar.c",
        "/menu/radio.c",
        "/menu/radioanim.c",
        "/menu/radiofacedraw.c",
        "/menu/radiomem.c",
        "/menu/radiomes.c",
        "/menu/radiotable.c",
        "/menu/radiotex.c",
        "/menu/weapon.c",
        "/weapon/aam.c",
        "/weapon/bomb.c",
        "/weapon/famas.c",
        "/weapon/grenade.c",
        "/weapon/mine.c",
        "/weapon/rcm.c",
        "/weapon/rfsight.c",
        "/weapon/rifle.c",
        "/weapon/socom.c",
        "/weapon/stnsight.c"
    ]

    if any(i in file for i in global_list):
        return "8"

    return "0"

def get_main_exe_objs():
    objs = set()
    for line in open("linker_command_file.txt"):
        m = re.match(r'^\s*include\s*"\{\{OBJ_DIR\}\}\\([^"]+)\.obj"\s*$', line)
        if m:
            objs.add(m.group(1).replace("\\", "/"))
    return objs

MAIN_EXE_OBJS = get_main_exe_objs()

def source_rel(cFile):
    # Path relative to source/ or module/ without extension, as named in the linker file
    path = re.split(r"/(?:source|module)/", cFile.replace("\\", "/"), maxsplit=1)[1]
    return os.path.splitext(path)[0]

def is_main_exe_file(cFile):
    rel = source_rel(cFile)
    return rel in MAIN_EXE_OBJS

# PAL overlays that are being decompiled against the original PAL STAGE.DIR;
# they were built with the same 4.3 compiler as the PAL main executable
PAL_CC43_OVERLAY_OBJS = {
    "onoda/open/open",
    "onoda/change/met_logo",
    "stage/title",
}

def is_pal_cc43_file(cFile):
    rel = source_rel(cFile)
    return rel in MAIN_EXE_OBJS or rel in PAL_CC43_OVERLAY_OBJS

def gen_build_target(targetName):
    ninja.comment("Build target " + targetName)

    asmFiles = get_files_recursive("../asm", ".s")
    asmFiles.append("../module/safechk/safechk.s")
    print("Got " + str(len(asmFiles)) + " asm files")

    cFiles = get_files_recursive("../source", ".c")
    cFiles += get_files_recursive("../module", ".c")
    print("Got " + str(len(cFiles)) + " source files")

    linkerDeps = []

    # TODO: Use the correct toolchain and -G flag for each c file
    # TODO: .h file deps of .c files

    # build .s files
    for asmFile in asmFiles:
        asmFile = asmFile.replace("\\", "/")

        if "/module/" in asmFile:
            asmOFile = asmFile.replace("/module/", f"/{args.obj_directory}/")
        else:
            asmOFile = asmFile.replace("/asm/", f"/{args.obj_directory}/")

        asmOFile = asmOFile.replace(".s", ".obj")
        #print("Build step " + asmFile + " -> " + asmOFile)
        ninja.build(asmOFile, "psyq_asmpsx_assemble", asmFile)
        linkerDeps.append(asmOFile)

    # build .c files
    for cFile in cFiles:
        cFile = cFile.replace("\\", "/")

        if "/module/" in cFile:
            cOFile = cFile.replace("/module/", f"/{args.obj_directory}/")
        else:
            cOFile = cFile.replace("/source/", f"/{args.obj_directory}/")

        cPreProcHeadersFile = cOFile.replace(".c", ".c.preproc.headers")
        cPreProcHeadersFixedFile = cOFile.replace(".c", ".c.preproc.headers_fixed")
        cConvertedFile = cOFile.replace(".c", ".c.eucjp")
        cPreProcFile = cOFile.replace(".c", ".c.preproc")
        cDynDepFile = cOFile.replace(".c", ".c.dyndep")
        cAsmPreProcFile = cOFile.replace(".c", ".c.asm.preproc")
        cAsmPreProcFileDeps = cOFile.replace(".c", ".c.asm.preproc.deps")
        cAsmFile = cOFile.replace(".c", ".asm")
        cTempOFile = cOFile.replace(".c", "_fixme.obj")
        cOFile = cOFile.replace(".c", ".obj")
        #print("Build step " + asmFile + " -> " + asmOFile)

        ninja.build(cPreProcHeadersFile, "psyq_c_preprocess_44_headers", cFile)
        ninja.build(cPreProcHeadersFixedFile, "header_deps", cPreProcHeadersFile)

        pal_bss_fix = False
        # The PAL main executable was built with the older 4.3 compiler throughout
        if args.variant == 'spanish' and "mts/" in cFile:
            # The PAL (Nov 12 1998) mts library was rebuilt with the 4.4 compiler
            compiler = "psyq_cc_44_o3"
            aspsx = "psyq_aspsx_assemble_44"
        elif "mts/" in cFile or "sound/" in cFile:
            compiler = "psyq_cc_43"
            aspsx = "psyq_aspsx_assemble_2_56"
        elif args.variant == 'spanish' and is_pal_cc43_file(cFile):
            # cc 4.3 with the assembler PsyQ 4.3 ships (2.77, the same binary as 4.4's)
            compiler = "psyq_cc_43"
            aspsx = "psyq_aspsx_assemble_44"
            pal_bss_fix = True
        elif args.variant == 'vr_exe':
            compiler = "psyq_cc_44"
            aspsx = "psyq_aspsx_assemble_2_81"
        else:
            compiler = "psyq_cc_44"
            aspsx = "psyq_aspsx_assemble_44"

        g_size = get_file_global_size(cFile)

        ninja.build(cPreProcFile, "psyq_c_preprocess_44", cFile, implicit=[cPreProcHeadersFixedFile])

        if "overlays/" in cFile:
            ninja.build([cAsmPreProcFile, cAsmPreProcFileDeps, cDynDepFile], "asm_include_preprocess_44", cPreProcFile)
            ninja.build(cConvertedFile, "convert_c_encoding", cAsmPreProcFile)
        else:
            ninja.build(cConvertedFile, "convert_c_encoding", cPreProcFile)

        if pal_bss_fix:
            # cc 4.3 ignores SECTION(".sbss"/".bss") on uninitialised variables:
            # take their placement from what cc 4.4 emits for the same source
            cAsm43File = cOFile.replace(".obj", ".cc43.asm")
            cAsm44File = cOFile.replace(".obj", ".cc44.asm")
            ninja.build(cAsm43File, compiler, cConvertedFile, variables= { "gSize": g_size })
            ninja.build(cAsm44File, "psyq_cc_44", cConvertedFile, variables= { "gSize": g_size })
            ninja.build(cAsmFile, "fix_bss43", [cAsm43File, cAsm44File], implicit=["$src_dir/../build/fix_bss43.py"])
        else:
            ninja.build(cAsmFile, compiler, cConvertedFile, variables= { "gSize": g_size })

        if "overlays/" in cFile:
            ninja.build(cTempOFile, aspsx, cAsmFile, variables= { "gSize": g_size })
            ninja.build(cOFile, "asm_include_postprocess", cTempOFile, implicit=[cAsmPreProcFileDeps, cDynDepFile], dyndep=cDynDepFile)
        else:
            ninja.build(cOFile, aspsx, cAsmFile, variables= { "gSize": g_size })

        linkerDeps.append(cOFile)

    # Build main exe

    # preprocess linker_command_file.txt
    linkerCommandFile = f"../{args.obj_directory}/linker_command_file.txt"
    ninja.build(linkerCommandFile, "linker_command_file_preprocess", f"linker_command_file.txt")
    ninja.newline()

    # run the linker to generate the cpe
    cpeFile = f"../{args.obj_directory}/_mgsi.cpe"
    ninja.build(cpeFile, "psylink", implicit=linkerDeps + [linkerCommandFile])
    ninja.newline()

    # cpe to exe
    exeFile = f"../{args.obj_directory}/_mgsi.exe"
    ninja.build(exeFile, "cpe2exe", cpeFile)
    ninja.newline()

    # Run linker separately for each overlay to make it possible
    # to share objects (same symbols) across overlays.

    OVERLAYS = [
        "abst",
        "brf",
        "camera",
        "change",
        "d00a",
        "d01a",
        "d03a",
        "d11c",
        "d16e",
        "d18a", "d18ar",
        "demosel",
        "ending", "endingr",
        "opening",
        "option",
        "preope",
        "rank",
        "roll",
        "s00a",
        "s01a",
        "s02a",
        "s02b",
        "s02c", "s02e",
        "s02d",
        "s03a", "s03ar",
        "s03b",
        "s03c",
        "s03d", "s03dr",
        "s03e", "s03er",
        "s04a",
        "s04b", "s04br",
        "s04c",
        "s05a",
        "s06a",
        "s07a",
        "s07b", "s07br",
        "s07c", "s07cr",
        "s08a",
        "s08b", "s08br",
        "s08c", "s08cr",
        "s09a", "s09ar",
        "s10a", "s10ar",
        "s11a",
        "s11b",
        "s11c",
        "s11d",
        "s11e",
        "s11g",
        "s11h",
        "s11i",
        "s12a",
        "s12b",
        "s12c",
        "s13a",
        "s14e",
        "s15a",
        "s15b",
        "s15c",
        "s16a",
        "s16b",
        "s16c",
        "s16d",
        "s17a", "s17ar",
        #"s18a", #"s18ar",
        #"s19a", #"s19ar",
        "s19b", "s19br",
        "s20a", "s20ar",
        "select",
        "select1", "select2", "select3", "select4", "selectd",
        "sound",
        "title",
    ]

    if args.variant == 'vr_exe':
        OVERLAYS = [
            #"camera",
            #"movie",
            #"opening",
            #"option",
            #"photo_m1",
            #"photo_m2",
            #"photo_n1",
            #"photo_n2",
            #"photo_n3",
            #"select",
            #"selectvr",
            "sound",
            #"vab_cfr",
            #"vab_clm",
            #"vab_fms",
            #"vab_grn",
            #"vab_nkt",
            #"vab_psg",
            #"vab_scm",
            #"vab_stg",
            #"vab_sud",
            #"vcd_n01",
            #"vcd_n02",
            #"vcd_n03",
            #"vcd_n04",
            #"vcd_n05",
            #"vcd_n06",
            #"vefgh_01",
            #"vefgh_02",
            #"vefgh_03",
            #"vefgh_04",
            #"vefgh_05",
            #"vefgh_06",
            #"vefgh_07",
            #"vefgh_08",
            #"vefgh_09",
            #"vefgh_10",
            #"vijkl_01",
            #"vijkl_02",
            #"vijkl_03",
            #"vijkl_04",
            #"vijkl_05",
            #"vijkl_06",
            #"vijkl_07",
            #"vijkl_08",
            #"vijkl_09",
            #"vijkl_10",
            #"vr_cfr01",
            #"vr_cfr02",
            #"vr_cfr03",
            #"vr_cfr04",
            #"vr_cfr05",
            #"vr_clm01",
            #"vr_clm02",
            #"vr_clm03",
            #"vr_clm04",
            #"vr_clm05",
            #"vr_fms01",
            #"vr_fms02",
            #"vr_fms03",
            #"vr_fms04",
            #"vr_fms05",
            #"vr_grn01",
            #"vr_grn02",
            #"vr_grn03",
            #"vr_grn04",
            #"vr_grn05",
            #"vr_nkt01",
            #"vr_nkt02",
            #"vr_nkt03",
            #"vr_nkt04",
            #"vr_nkt05",
            #"vr_psg01",
            #"vr_psg02",
            #"vr_psg03",
            #"vr_psg04",
            #"vr_psg05",
            #"vr_scm01",
            #"vr_scm02",
            #"vr_scm03",
            #"vr_scm04",
            #"vr_scm05",
            #"vr_stg01",
            #"vr_stg02",
            #"vr_stg03",
            #"vr_stg04",
            #"vr_stg05",
            #"vr_sud01",
            #"vr_sud02",
            #"vr_sud03",
            #"vr_sud04",
            #"vr_sud05",
            #"vr_sud06",
            #"vr_sud07",
            #"vr_sud08",
            #"vr_sud09",
            #"vr_sud10",
            #"vr_sud11",
            #"vr_sud12",
            #"vr_sud13",
            #"vr_sud14",
            #"vr_sud15",
            #"vrsave",
            #"vrtitle",
        ]

    if args.variant == 'dev_exe':
        OVERLAYS = []
    elif args.variant == 'spanish':
        # TODO: the other PAL overlays
        OVERLAYS = [
            "title",
        ]

    # Uninitialized memory of the original overlays
    um_dir = "../um/spanish" if args.variant == 'spanish' else "../um/stage"

    for overlay in OVERLAYS:
        # It turns out that MGS overlays contain uninitialized memory
        # in:
        # - Padding between values in data/rdata (e.g. padding between strings)
        # - BSS
        # Our psylink doesn't have the same problem and it fills those
        # spaces correctly with 0s.
        #
        # To inject back the uninitialized memory we run the linker twice.
        # The first run uses unmodified psylink, so the generated overlay
        # has 0s in those described places. The second run uses a modified
        # version of psylink that writes on top of an existing file
        # (fopen(, "r+b") instead of fopen(, "wb")). Before the second run
        # we create a dummy file filled with a repeating non-zero byte -
        # this represents the uninitialized memory that we will detect.
        # After that we can use those two generated files, diff them
        # and combined with the uninitialized memory extracted from original
        # files to generate an overlay with uninitialized memory.

        # First run (LHS)
        linkerCommandFile = f"../{args.obj_directory}/linker_command_file_{overlay}_lhs.txt"
        linkerCommandPreprocessVars = {
            "overlay": f"OVERLAY={overlay}",
            "overlay_suffix": "OVERLAY_SUFFIX=lhs",
        }
        ninja.build(linkerCommandFile, "linker_command_file_preprocess", f"linker_command_file.txt", variables=linkerCommandPreprocessVars)
        ninja.newline()

        lhsOverlayFile = f"../{args.obj_directory}/{overlay}_lhs.bin"
        ninja.build(lhsOverlayFile, "psylink", implicit=linkerDeps + [linkerCommandFile], variables={"suffix": f"_{overlay}_lhs"})
        ninja.newline()

        # Second run (RHS)
        linkerCommandFile = f"../{args.obj_directory}/linker_command_file_{overlay}_rhs.txt"
        linkerCommandPreprocessVars = {
            "overlay": f"OVERLAY={overlay}",
            "overlay_suffix": "OVERLAY_SUFFIX=rhs",
        }
        ninja.build(linkerCommandFile, "linker_command_file_preprocess", f"linker_command_file.txt", variables=linkerCommandPreprocessVars)
        ninja.newline()

        dummyFile = f"../{args.obj_directory}/{overlay}_rhs_bss.bin"
        ninja.build(dummyFile, "create_dummy_file_overlays", implicit=linkerDeps + [linkerCommandFile], variables={"overlay_bin": f"{overlay}_rhs.bin", "overlay_bss_bin": f"{overlay}_rhs_bss.bin"})
        ninja.newline()

        rhsOverlayFile = f"../{args.obj_directory}/{overlay}_rhs.bin"
        ninja.build(rhsOverlayFile, "psylink_overlay_fopen_mod", implicit=linkerDeps + [linkerCommandFile, dummyFile], variables={"suffix": f"_{overlay}_rhs"})
        ninja.newline()

        overlayFile = f"../{args.obj_directory}/{overlay}.bin"
        ninja.build(overlayFile, "uninitializer", inputs=[lhsOverlayFile, rhsOverlayFile, f"{um_dir}/{overlay}.bin"], variables={"overlay": f"{overlay}"})
        ninja.newline()

#init_psyq_ini_files(args.psyq_path)
gen_build_target("SLPM_862.47")

#gen_build_target("sound.bin")

# TODO: all overlays

f.close()

time_before = time.time()
exit_code = ninja_run()
took = time.time() - time_before
print(f'build took {took:.2f} seconds')

if exit_code == 0 and args.variant != 'dev_exe':
    compare_variant = {'vr_exe': 'vr', 'spanish': 'spanish'}.get(args.variant, 'main')
    ret = subprocess.run([sys.executable, 'compare.py', '--variant', compare_variant])
    exit_code = ret.returncode

if exit_code == 0 and args.variant not in ('dev_exe', 'spanish'):
    ret = subprocess.run([sys.executable, 'post_build_checkup.py'])
    exit_code = ret.returncode

if exit_code == 0:
    # You can monitor build_success.txt to detect when a successful build happened
    Path(f"../{args.obj_directory}/build_success.txt").touch()

sys.exit(exit_code)

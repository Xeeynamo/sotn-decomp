# usage
# python3 ./tools/builds/build.py && ninja

import ninja_syntax
import os
import shutil
import yaml

with open('config/assets.saturn.yaml') as f:
    SATURN_ASSETS_CONFIG = yaml.safe_load(f)

sotn_progress_report = "SOTN_PROGRESS_REPORT" in os.environ
build_base_path = "build/saturn"
extra_cpp_defs = ""
if sotn_progress_report:
    # Keep path short due to DOS emulation
    build_base_path = "rpt/saturn"
    extra_cpp_defs = " -DSKIP_ASM=1"

saturn_compiler = os.environ.get("SOTN_SATURN_COMPILER", "native64")
if saturn_compiler == "native64":
    saturn_cc1 = os.environ.get(
        "SOTN_SATURN_CC1", "bin/cc1-saturn-960904")
    compile_command = (
        f'sh ./tools/builds/native_cc1_wrapper.sh '
        f'{saturn_cc1} $in $out $args')
    compiler_inputs = [
        saturn_cc1,
        'tools/builds/native_cc1_wrapper.sh',
    ]
elif saturn_compiler == "dos":
    if "SOTN_SATURN_CC1" in os.environ:
        raise SystemExit(
            "SOTN_SATURN_CC1 cannot be used with SOTN_SATURN_COMPILER=dos")
    # The historical compiler needs its files in a DOS-compatible 8.3 path.
    if not os.path.exists('tools/builds/GCCSH'):
        shutil.copytree(
            'bin/cygnus-2.7-96Q3-bin', 'tools/builds/GCCSH')
    compile_command = (
        'sh ./tools/builds/dosemu_wrapper.sh $in $out $args')
    compiler_inputs = [
        'tools/builds/GCCSH/CC1.EXE',
        'tools/builds/dosemu_wrapper.sh',
        'tools/builds/build.bat',
        'tools/builds/dosemurc',
    ]
else:
    raise SystemExit(
        "SOTN_SATURN_COMPILER must be either 'native64' or 'dos'")

ninja = ninja_syntax.Writer(open("build.ninja", "w"))

ninja.rule('compile',
           command=compile_command,
           description=f'Building $out with {saturn_compiler} compiler')

ninja.rule(
        'check',
        command='.venv/bin/python3 tools/builds/check.py config/check.saturn.sha',
        description='Checking that $in matches')

ninja.rule('coff2elf',
           command="sh-elf-objcopy -Icoff-sh -Oelf32-sh $in $out",
           description='Converting $out from $in')

SOTN_STR = 'build/sotn_str/release/sotn_str'

ninja.rule('cargo_sotn_str',
           command='CARGO_TARGET_DIR=build/sotn_str cargo build --release '
                   '--manifest-path tools/sotn_str/Cargo.toml',
           description='Building $out')

ninja.build(
    SOTN_STR,
    'cargo_sotn_str',
    inputs=[
        'tools/sotn_str/Cargo.toml',
        'tools/sotn_str/Cargo.lock',
        'tools/sotn_str/src/main.rs',
    ])

ninja.rule(
    'check_saturn_symbol_ownership',
    command='python3 tools/saturn/check_symbol_ownership.py '
            '--output saturn_symbol_ownership.txt && touch $out',
    description='Validating Saturn user-symbol ownership',
)

symbol_ownership_inputs = [
    'tools/saturn/check_symbol_ownership.py',
]
for target, config_name, binary_name in [
    ('zero', 'zero.bin.yaml', '0.BIN'),
    ('game', 'game.prg.yaml', 'GAME.PRG'),
    ('richter', 'richter.prg.yaml', 'RICHTER.PRG'),
    ('maria', 'maria.prg.yaml', 'MARIA.PRG'),
    ('alucard', 'alucard.prg.yaml', 'ALUCARD.PRG'),
    ('stage_02', 'stage_02.prg.yaml', 'STAGE_02.PRG'),
    ('rstage15', 'rstage15.prg.yaml', 'RSTAGE15.PRG'),
    ('stage_15', 'stage_15.prg.yaml', 'STAGE_15.PRG'),
    ('rstage16', 'rstage16.prg.yaml', 'RSTAGE16.PRG'),
    ('stage_16', 'stage_16.prg.yaml', 'STAGE_16.PRG'),
    ('stage_14', 'stage_14.prg.yaml', 'STAGE_14.PRG'),
    ('t_bat', 't_bat.prg.yaml', 'T_BAT.PRG'),
    ('t_fairy2', 't_fairy2.prg.yaml', 'T_FAIRY2.PRG'),
    ('sub', 'sub.prg.yaml', 'SUB.PRG'),
    ('warp', 'warp.prg.yaml', 'WARP.PRG'),
    ('title', 'title.prg.yaml', 'TITLE.PRG'),
    ('logo', 'logo.prg.yaml', 'LOGO.PRG'),
]:
    symbol_ownership_inputs.extend([
        f'config/saturn/{target}_user_syms.txt',
        f'config/saturn/{config_name}',
        f'disks/saturn/{binary_name}',
    ])

SYMBOL_OWNERSHIP_STAMP = 'build/saturn/symbol_ownership.ok'
ninja.build(
    SYMBOL_OWNERSHIP_STAMP,
    'check_saturn_symbol_ownership',
    inputs=symbol_ownership_inputs,
)

ninja.rule('link',
           command= 'sh-elf-ld --no-check-sections -nostdlib \
                    -o $out \
                    -Map $map_file \
                    -T config/saturn/$ld_file \
                    $symbol_scripts \
                    $target_aliases \
                    $in',
           description='Linking $out from $in')

ninja.rule('link_multi',
           command= 'sh-elf-ld --no-check-sections -nostdlib \
                    -o $out \
                    -Map $map_file \
                    -T config/saturn/$ld_file \
                    $symbol_scripts \
                    $target_aliases \
                    $in $objs',
           description='Linking $out from $in')

ninja.rule(
    'export_saturn_link_symbols',
    command='python3 tools/saturn/export_link_symbols.py $in $out',
    description='Exporting live symbols from $in',
)

for export_target in ('zero', 'game'):
    ninja.build(
        f'build/saturn/{export_target}_link_syms.txt',
        'export_saturn_link_symbols',
        inputs=[f'build/saturn/{export_target}.elf'],
        implicit=['tools/saturn/export_link_symbols.py'],
    )

ninja.rule('cpp',
           command='cpp -MD -MF $out.d -MT $out $FLAGS $in > $out',
           depfile='$out.d',
           deps='gcc',
           description='Running preprocessor on $out from $in')

ninja.rule(
    'saturn_familiar_header',
    command='cargo run --quiet --manifest-path tools/saturn/assets/Cargo.toml -- '
            'familiar extract $FAMILIAR $PRG $CHR $EXTRACT > /dev/null && '
            'cargo run --quiet --manifest-path tools/saturn/assets/Cargo.toml -- '
            'familiar generate-header $EXTRACT/manifest.json $out > /dev/null',
    description='Generating Saturn familiar header $out',
)

ninja.build(
    'src/saturn/t_bat/gen/batgfx.h',
    'saturn_familiar_header',
    inputs=['disks/saturn/T_BAT.PRG', 'disks/saturn/T_BAT.CHR'],
    implicit=[
        'tools/saturn/assets/Cargo.toml',
        'tools/saturn/assets/src/familiar.rs',
        'tools/saturn/assets/src/sprite.rs',
        'tools/saturn/assets/src/main.rs',
    ],
    variables={
        'FAMILIAR': 'bat',
        'PRG': 'disks/saturn/T_BAT.PRG',
        'CHR': 'disks/saturn/T_BAT.CHR',
        'EXTRACT': 'build/saturn/familiar/T_BAT',
    },
)

ninja.rule(
    'saturn_bitmap_header',
    command='cargo run --quiet --manifest-path tools/saturn/assets/Cargo.toml -- '
            'bitmap extract $BITMAP $PRG $CHR $EXTRACT > /dev/null && '
            'cargo run --quiet --manifest-path tools/saturn/assets/Cargo.toml -- '
            'bitmap generate-header $EXTRACT/manifest.json $out > /dev/null',
    description='Generating Saturn bitmap header $out',
)

for directory, bitmap, overlay in [
    ('maria', 'maria-castle-map', 'MARIA'),
    ('ric', 'richter-castle-map', 'RICHTER'),
]:
    ninja.build(
        f'src/saturn/{directory}/gen/castmap.h',
        'saturn_bitmap_header',
        inputs=[f'disks/saturn/{overlay}.PRG', f'disks/saturn/{overlay}.CHR'],
        implicit=[
            'tools/saturn/assets/Cargo.toml',
            'tools/saturn/assets/src/bitmap.rs',
            'tools/saturn/assets/src/sprite.rs',
            'tools/saturn/assets/src/main.rs',
        ],
        variables={
            'BITMAP': bitmap,
            'PRG': f'disks/saturn/{overlay}.PRG',
            'CHR': f'disks/saturn/{overlay}.CHR',
            'EXTRACT': f'build/saturn/bitmap/{bitmap}',
        },
    )

ninja.rule(
    'saturn_player_headers',
    command='cargo run --quiet --manifest-path tools/saturn/assets/Cargo.toml -- '
            'player extract $PLAYER $PRG $CHR $EXTRACT > /dev/null && '
            'cargo run --quiet --manifest-path tools/saturn/assets/Cargo.toml -- '
            'player generate-headers $EXTRACT/manifest.json $CHR $out $PALETTE > /dev/null',
    description='Generating Saturn player headers $out',
)

for directory, player, overlay in [
    ('maria', 'maria', 'MARIA'),
    ('ric', 'richter', 'RICHTER'),
]:
    ninja.build(
        f'src/saturn/{directory}/gen/gfxloads.h',
        'saturn_player_headers',
        inputs=[f'disks/saturn/{overlay}.PRG', f'disks/saturn/{overlay}.CHR'],
        implicit=[
            'tools/saturn/assets/Cargo.toml',
            'tools/saturn/assets/src/player.rs',
            'tools/saturn/assets/src/lzss.rs',
            'tools/saturn/assets/src/main.rs',
        ],
        implicit_outputs=[f'src/saturn/{directory}/gen/palette.h'],
        variables={
            'PLAYER': player,
            'PRG': f'disks/saturn/{overlay}.PRG',
            'CHR': f'disks/saturn/{overlay}.CHR',
            'EXTRACT': f'build/saturn/player/{overlay}',
            'PALETTE': f'src/saturn/{directory}/gen/palette.h',
        },
    )

ninja.rule(
    'saturn_map_headers',
    command='cargo run --quiet --manifest-path tools/saturn/assets/Cargo.toml -- '
            'map extract $PRG $MAP $EXTRACT > /dev/null && '
            'cargo run --quiet --manifest-path tools/saturn/assets/Cargo.toml -- '
            'map repack $EXTRACT/manifest.json $MAP $EXTRACT/repacked.MAP '
            '$EXTRACT/layout.json > /dev/null && '
            'cargo run --quiet --manifest-path tools/saturn/assets/Cargo.toml -- '
            'map generate-headers $EXTRACT/layout.json $PREFIX $out $GRAPHICS > /dev/null',
    description='Generating Saturn stage map headers $out',
)

for directory, stage, prefix in [
    ('stage_02', 'STAGE_02', 'g_Stage02'),
]:
    ninja.build(
        f'src/saturn/{directory}/gen/stlayer.h',
        'saturn_map_headers',
        inputs=[f'disks/saturn/{stage}.PRG', f'disks/saturn/{stage}.MAP'],
        implicit=[
            'tools/saturn/assets/Cargo.toml',
            'tools/saturn/assets/src/map.rs',
            'tools/saturn/assets/src/lzss.rs',
            'tools/saturn/assets/src/main.rs',
        ],
        implicit_outputs=[f'src/saturn/{directory}/gen/strmgfx.h'],
        variables={
            'PRG': f'disks/saturn/{stage}.PRG',
            'MAP': f'disks/saturn/{stage}.MAP',
            'EXTRACT': f'build/saturn/map/{stage}',
            'PREFIX': prefix,
            'GRAPHICS': f'src/saturn/{directory}/gen/strmgfx.h',
        },
    )

ninja.rule(
    'saturn_stage_entity_header',
    command='cargo run --quiet --manifest-path tools/saturn/assets/Cargo.toml -- '
            'stage entity-header $PRG $ENTITY $FRAMES $PREFIX $out --zero $ZERO > /dev/null',
    description='Generating Saturn stage entity header $out',
)

STAGE_ENTITIES = [
    asset for asset in SATURN_ASSETS_CONFIG['assets']
    if asset.get('kind') == 'stage-entity'
]

for asset in STAGE_ENTITIES:
    ninja.build(
        asset['include'],
        'saturn_stage_entity_header',
        inputs=[asset['prg'], asset['zero']],
        implicit=[
            'config/assets.saturn.yaml',
            'tools/saturn/assets/Cargo.toml',
            'tools/saturn/assets/src/stage.rs',
            'tools/saturn/assets/src/sprite.rs',
            'tools/saturn/assets/src/main.rs',
        ],
        variables={
            'PRG': asset['prg'],
            'ZERO': asset['zero'],
            'ENTITY': str(asset['entity']),
            'FRAMES': asset['frames'],
            'PREFIX': asset['prefix'],
        },
    )

ninja.rule('sotn_str',
           command=f'{SOTN_STR} process < $in > $out',
           description='Expanding SOTN strings in $out from $in')

ninja.rule('iconv_sjis',
           command='iconv --from-code=UTF-8 --to-code=Shift-JIS < $in > $out',
           description='Encoding Shift-JIS in $out from $in')

ninja.rule('as',
           'sh-elf-as -no-pad-sections -I./src/saturn $in -o $out')

ninja.rule(
    'saturn_sprite_package_header',
    command='cargo run --quiet --manifest-path tools/saturn/assets/Cargo.toml -- '
            'sprite-package generate-header $CONFIG $ASSET $out > /dev/null',
    description='Generating Saturn sprite package header $out',
)

SPRITE_PACKAGES = [
    asset for asset in SATURN_ASSETS_CONFIG['assets']
    if asset.get('kind') == 'sprite-package'
]

def _generated_header_source(include):
    directory = os.path.dirname(os.path.dirname(include))
    stem = os.path.splitext(os.path.basename(include))[0]
    return os.path.join(directory, f'{stem}.c')

GENERATED_HEADER_DEPS = {
    _generated_header_source(asset['include']): asset['include']
    for asset in SATURN_ASSETS_CONFIG['assets']
    if asset.get('kind') in ('sprite-package', 'stage-entity') and asset.get('include')
}

for asset in SPRITE_PACKAGES:
    inputs = [asset['prg']]
    if asset.get('zero'):
        inputs.append(asset['zero'])
    ninja.build(
        asset['include'],
        'saturn_sprite_package_header',
        inputs=inputs,
        implicit=[
            'config/assets.saturn.yaml',
            'tools/saturn/assets/Cargo.toml',
            'tools/saturn/assets/src/stage.rs',
            'tools/saturn/assets/src/player.rs',
            'tools/saturn/assets/src/sprite.rs',
            'tools/saturn/assets/src/main.rs',
        ],
        variables={
            'CONFIG': 'config/assets.saturn.yaml',
            'ASSET': asset['name'],
        },
    )

def add_srcs(srcs, output_dir, args):
    for src in srcs:
        filename_without_extension = os.path.splitext(os.path.basename(src))[0]
        relative_path = os.path.relpath(src, 'src/saturn')
        obj_dir = os.path.join(output_dir, os.path.dirname(relative_path))
        obj_name = os.path.join(obj_dir, f"{filename_without_extension}.cof")
        cpp_name = os.path.join(obj_dir, f"{filename_without_extension}.cpp")
        str_name = os.path.join(obj_dir, f"{filename_without_extension}.str")
        pre_name = os.path.join(obj_dir, f"{filename_without_extension}.pre")
        asm_name = os.path.join(obj_dir, f"{filename_without_extension}.s")

        flags = '-lang-c -I./src/saturn -I./src/saturn/lib -undef -D__GNUC__=2 -D__GNUC_MINOR__=7 -D__sh__ -D__sh__ -D__sh2__' + extra_cpp_defs

        implicit = []
        if src == 'src/saturn/t_bat.c':
            implicit.append('src/saturn/t_bat/gen/batgfx.h')
        if src in ('src/saturn/maria/castmap.c', 'src/saturn/ric/castmap.c'):
            implicit.append(os.path.join(os.path.dirname(src), 'gen', 'castmap.h'))
        if src in ('src/saturn/maria/gfxloads.c', 'src/saturn/ric/gfxloads.c'):
            implicit.append(os.path.join(os.path.dirname(src), 'gen', 'gfxloads.h'))
        if src in ('src/saturn/maria/palette.c', 'src/saturn/ric/sprpal1.c'):
            implicit.append(os.path.join(os.path.dirname(src), 'gen', 'palette.h'))
        if src == 'src/saturn/stage_02/stlayer.c':
            implicit.append('src/saturn/stage_02/gen/stlayer.h')
        if src == 'src/saturn/stage_02/strmgfx.c':
            implicit.append('src/saturn/stage_02/gen/strmgfx.h')
        if src in GENERATED_HEADER_DEPS:
            implicit.append(GENERATED_HEADER_DEPS[src])

        ninja.build(
            pre_name,
            'cpp',
            inputs=[src],
            implicit=implicit,
            variables={'FLAGS': flags})

        ninja.build(
            str_name,
            'sotn_str',
            inputs=[pre_name],
            implicit=[SOTN_STR])

        ninja.build(
            cpp_name,
            'iconv_sjis',
            inputs=[str_name])

        ninja.build(
            asm_name,
            'compile',
            inputs=[cpp_name],
            implicit=compiler_inputs,
            variables={
                'args': args
            })

        ninja.build(
            obj_name,
            'as',
            inputs=[asm_name])

snd_srcs = [
    'src/saturn/alucard.c',
    'src/saturn/alucard/animstrm.c',
    'src/saturn/alucard2.c',
    'src/saturn/alucard/header.c',
    'src/saturn/alucard/hdrstub.c',
    'src/saturn/alucard/coredata.c',
    'src/saturn/alucard/animdata.c',
    'src/saturn/alucard/palettes.c',
    'src/saturn/alucard/frames.c',
    'src/saturn/alucard/images.c',
    'src/saturn/alucard/resanim.c',
    'src/saturn/alucard/fxpal.c',
    'src/saturn/alucard/fxmeta.c',
    'src/saturn/alucard/fximgs.c',
    'src/saturn/alucard/cmdanim.c',
    'src/saturn/alucard/sprpkg2.c',
    'src/saturn/alucard/images2.c',
    'src/saturn/alucard/fxframes.c',
    'src/saturn/alucard/fx2imgs.c',
    'src/saturn/alucard/fx2pal.c',
    'src/saturn/alucard/frames3.c',
    'src/saturn/alucard/sprpkg3.c',
    'src/saturn/alucard/frames4.c',
    'src/saturn/alucard/sprpkg4.c',
    'src/saturn/alucard/pkg4pad.c',
    'src/saturn/alucard/frames5.c',
    'src/saturn/alucard/sprpkg5.c',
    'src/saturn/alucard/frames6.c',
    'src/saturn/alucard/sprpkg6.c',
    'src/saturn/alucard/frames7.c',
    'src/saturn/alucard/sprpkg7.c',
    'src/saturn/alucard/frames8.c',
    'src/saturn/alucard/sprpkg8.c',
    'src/saturn/alucard/frames9.c',
    'src/saturn/alucard/pkg9img.c',
    'src/saturn/alucard/pkg9pal.c',
    'src/saturn/alucard/frames10.c',
    'src/saturn/alucard/sprpkg10.c',
    'src/saturn/alucard/resrc.c',
    'src/saturn/alucard/restbl.c',
    'src/saturn/alucard/gfxloads.c',
    'src/saturn/alucard/sensors.c',
    'src/saturn/alucard/reserve.c',
    'src/saturn/alucard/wolfdata.c',
    'src/saturn/alucard/wolfbody.c',
    'src/saturn/alucard/batdata.c',
    'src/saturn/alucard/mischbox.c',
    'src/saturn/alucard/fctanim.c',
    'src/saturn/alucard/entfunc.c',
    'src/saturn/alucard/bpdefs.c',
    'src/saturn/alucard/entrange.c',
    'src/saturn/alucard/fxanim.c',
    'src/saturn/alucard/wepanim.c',
    'src/saturn/alucard/fxmotion.c',
    'src/saturn/alucard/swpanim.c',
    'src/saturn/alucard/subzero.c',
    'src/saturn/alucard/subweap.c',
    'src/saturn/alucard/colors.c',
    'src/saturn/alucard/combat.c',
    'src/saturn/alucard/anims11.c',
    'src/saturn/alucard/lightpal.c',
    'src/saturn/alucard/offsets.c',
    'src/saturn/alucard/lookup.c',
    'src/saturn/alucard/efseq.c',
    'src/saturn/alucard/effect.c',
    'src/saturn/alucard/crash.c',
    'src/saturn/alucard/crossdat.c',
    'src/saturn/alucard/cranim.c',
    'src/saturn/alucard/crmove.c',
    'src/saturn/alucard/crtbl.c',
    'src/saturn/alucard/crmesh.c',
    'src/saturn/alucard/crossgfx.c',
    'src/saturn/alucard/crosscfg.c',
    'src/saturn/zero.c',
    'src/saturn/zero_0.c',
    'src/saturn/zero_1.c',
    'src/saturn/lib/snd.c',
    'src/saturn/zero_2.c',
    'src/saturn/zero_3.c',
    'src/saturn/zero/stgfiles.c',
    'src/saturn/zero/snddata.c',
    'src/saturn/zero/adpcm.c',
    'src/saturn/zero/sndlut.c',
    'src/saturn/zero/sndcmd.c',
    'src/saturn/zero/stgspr0.c',
    'src/saturn/zero/stgspr1.c',
    'src/saturn/zero/stgspr2.c',
    'src/saturn/zero/stgspr3.c',
    'src/saturn/zero/stgspr4.c',
    'src/saturn/zero/stgspr5.c',
    'src/saturn/zero/stgspr6.c',
    'src/saturn/zero/stgspr7.c',
    'src/saturn/zero/stgspr8.c',
    'src/saturn/zero/stgspr9.c',
    'src/saturn/zero/stgspr10.c',
    'src/saturn/zero/stgspr11.c',
    'src/saturn/zero/stgspr12.c',
    'src/saturn/zero/stgspr13.c',
    'src/saturn/zero/stgspr14.c',
    'src/saturn/zero/fontmap.c',
    'src/saturn/zero/sysflag.c',
    'src/saturn/zero/zero_data_0.c',
    'src/saturn/zero/zero_data.c',
    'src/saturn/zero/bss_0.c',
    'src/saturn/zero/bss.c',
    'src/saturn/game_0.c',
    'src/saturn/game_1.c',
    'src/saturn/game_3a.c',
    'src/saturn/game/primuv.c',
    'src/saturn/game_3b.c',
    'src/saturn/game.c',
    'src/saturn/game_2a.c',
    'src/saturn/game/statlbl.c',
    'src/saturn/game_2b.c',
    'src/saturn/game/header.c',
    'src/saturn/game/hdrstub.c',
    'src/saturn/game/cfgjp.c',
    'src/saturn/game/cfgrw1.c',
    'src/saturn/game/cfgrw1b.c',
    'src/saturn/game/cfgrw1c.c',
    'src/saturn/game/cfgrw1d.c',
    'src/saturn/game/jewel.c',
    'src/saturn/game/cfgrw4.c',
    'src/saturn/game/btnmask.c',
    'src/saturn/game/cfgrw2.c',
    'src/saturn/game/lvlhp.c',
    'src/saturn/game/cfgrw3.c',
    'src/saturn/game/mnstate.c',
    'src/saturn/game/cfgrw5.c',
    'src/saturn/game/eqhelp.c',
    'src/saturn/game/mnscroll.c',
    'src/saturn/game/cfgrest.c',
    'src/saturn/game/capetbl.c',
    'src/saturn/game/capepal.c',
    'src/saturn/game/miscend.c',
    'src/saturn/game/sinetbl.c',
    'src/saturn/game/bss.c',
    'src/saturn/richter.c',
    'src/saturn/ric/pl_main.c',
    'src/saturn/ric/pl_steps.c',
    'src/saturn/ric/pl_setstep.c',
    'src/saturn/ric/pl_utils.c',
    'src/saturn/ric/pl_collision.c',
    'src/saturn/ric/pl_blueprints.c',
    'src/saturn/ric/pl_whip.c',
    'src/saturn/ric/pl_subweapon_dummy.c',
    'src/saturn/ric/2F8E8.c',
    'src/saturn/ric/319C4.c',
    'src/saturn/ric/pl_subweapons.c',
    'src/saturn/ric/pl_subweapon_cross.c',
    'src/saturn/ric/pl_subweapon_holywater.c',
    'src/saturn/ric/pl_crash_cross.c',
    'src/saturn/ric/header.c',
    'src/saturn/ric/hdrstub.c',
    'src/saturn/ric/d54568.c',
    'src/saturn/ric/gprolog.c',
    'src/saturn/ric/timers.c',
    'src/saturn/ric/sensors.c',
    'src/saturn/ric/subwdata.c',
    'src/saturn/ric/bpdefs.c',
    'src/saturn/ric/anims.c',
    'src/saturn/ric/hitboxes.c',
    'src/saturn/ric/sprpal1.c',
    'src/saturn/ric/sprfrm1.c',
    'src/saturn/ric/sprimg1.c',
    'src/saturn/ric/sprpkg2.c',
    'src/saturn/ric/sprpkg3.c',
    'src/saturn/ric/sprpkg4.c',
    'src/saturn/ric/sprpkg5.c',
    'src/saturn/ric/sprpkg6.c',
    'src/saturn/ric/sprpkg7.c',
    'src/saturn/ric/sprpkg8.c',
    'src/saturn/ric/sprpkg9.c',
    'src/saturn/ric/sprpkg10.c',
    'src/saturn/ric/sprres.c',
    'src/saturn/ric/gfxloads.c',
    'src/saturn/ric/whipdata.c',
    'src/saturn/ric/whipdat.c',
    'src/saturn/ric/vibanim.c',
    'src/saturn/ric/subwpfx.c',
    'src/saturn/ric/hwdata.c',
    'src/saturn/ric/crossdat.c',
    'src/saturn/ric/castmap.c',
    'src/saturn/ric/mapcmd.c',
    'src/saturn/ric/mapui.c',
    'src/saturn/ric/deathgfx.c',
    'src/saturn/ric/coffres.c',
    'src/saturn/ric/rictail.c',
    'src/saturn/ric/rictl2.c',
    'src/saturn/stage_02.c',
    'src/saturn/stage_02/sthead.c',
    'src/saturn/stage_02/stprolo.c',
    'src/saturn/stage_02/stbrkgfx.c',
    'src/saturn/stage_02/stglobe.c',
    'src/saturn/stage_02/stlife.c',
    'src/saturn/stage_02/stblue.c',
    'src/saturn/stage_02/stsubgfx.c',
    'src/saturn/stage_02/stelevgf.c',
    'src/saturn/stage_02/st74gfx.c',
    'src/saturn/stage_02/stmargfx.c',
    'src/saturn/stage_02/stsprbnk.c',
    'src/saturn/stage_02/stentupd.c',
    'src/saturn/stage_02/sthlay.c',
    'src/saturn/stage_02/stvlay.c',
    'src/saturn/stage_02/stprize.c',
    'src/saturn/stage_02/sthlaydt.c',
    'src/saturn/stage_02/stvlaydt.c',
    'src/saturn/stage_02/stlayer.c',
    'src/saturn/stage_02/strmgfx.c',
    'src/saturn/stage_02/stprops.c',
    'src/saturn/stage_02/strooms.c',
    'src/saturn/stage_02/stbreak.c',
    'src/saturn/stage_02/stent00.c',
    'src/saturn/stage_02/stent08.c',
    'src/saturn/stage_02/stcont.c',
    'src/saturn/stage_02/stpuff.c',
    'src/saturn/stage_02/stent01.c',
    'src/saturn/stage_02/stsubwp.c',
    'src/saturn/stage_02/stent15.c',
    'src/saturn/stage_02/stent20.c',
    'src/saturn/stage_02/stent02.c',
    'src/saturn/stage_02/stwalls.c',
    'src/saturn/stage_02/stent16.c',
    'src/saturn/stage_02/stent21.c',
    'src/saturn/stage_02/stent22.c',
    'src/saturn/stage_02/stcutdat.c',
    'src/saturn/stage_02/stent17.c',
    'src/saturn/stage_02/stcutst.c',
    'src/saturn/stage_02/stcutsc.c',
    'src/saturn/stage_02/stcuttrl.c',
    'src/saturn/stage_02/stent03.c',
    'src/saturn/stage_02/stmaria.c',
    'src/saturn/stage_02/stlookup.c',
    'src/saturn/stage_02/stprcfg.c',
    'src/saturn/stage_02/stgold.c',
    'src/saturn/stage_02/stprzan.c',
    'src/saturn/stage_02/stent04.c',
    'src/saturn/stage_02/stent09.c',
    'src/saturn/stage_02/stexpl.c',
    'src/saturn/stage_02/stent05.c',
    'src/saturn/stage_02/stent06.c',
    'src/saturn/stage_02/stent07.c',
    'src/saturn/stage_02/st3dco.c',
    'src/saturn/stage_02/st3didx.c',
    'src/saturn/stage_02/stent18.c',
    'src/saturn/stage_02/stdata37.c',
    'src/saturn/stage_02/stbank28.c',
    'src/saturn/stage_02/stent19.c',
    'src/saturn/stage_02/stdata38.c',
    'src/saturn/stage_02/stspr37.c',
    'src/saturn/stage_02/stfrm38.c',
    'src/saturn/stage_02/stspr37b.c',
    'src/saturn/stage_02/stanim38.c',
    'src/saturn/stage_02/stdat38.c',
    'src/saturn/stage_02/stbank29.c',
    'src/saturn/stage_02/stent11.c',
    'src/saturn/stage_02/stsa38.c',
    'src/saturn/stage_02/stspr38.c',
    'src/saturn/stage_02/stfrm38a.c',
    'src/saturn/stage_02/stfp38.c',
    'src/saturn/stage_02/stspr38b.c',
    'src/saturn/stage_02/stbank30.c',
    'src/saturn/stage_02/stent14.c',
    'src/saturn/stage_02/stsa40.c',
    'src/saturn/stage_02/stspr40.c',
    'src/saturn/stage_02/stfrm40.c',
    'src/saturn/stage_02/stfp40.c',
    'src/saturn/stage_02/stspr40b.c',
    'src/saturn/stage_02/stbank31.c',
    'src/saturn/stage_02/stent13.c',
    'src/saturn/stage_02/stsa42.c',
    'src/saturn/stage_02/stspr42.c',
    'src/saturn/stage_02/stfrm42.c',
    'src/saturn/stage_02/stfp42.c',
    'src/saturn/stage_02/stspr42b.c',
    'src/saturn/stage_02/stbank32.c',
    'src/saturn/stage_02/stent12.c',
    'src/saturn/stage_02/stsa45.c',
    'src/saturn/stage_02/stspr45.c',
    'src/saturn/stage_02/stfrm45.c',
    'src/saturn/stage_02/stfp45.c',
    'src/saturn/stage_02/stspr45b.c',
    'src/saturn/stage_02/stbank33.c',
    'src/saturn/stage_02/stent10.c',
    'src/saturn/stage_02/stdat48.c',
    'src/saturn/stage_02/stspr48.c',
    'src/saturn/stage_02/stfrm48.c',
    'src/saturn/stage_02/stfp48.c',
    'src/saturn/stage_02/stspr48b.c',
    'src/saturn/rstage15.c',
    'src/saturn/rstage15/header.c',
    'src/saturn/rstage15/s16res.c',
    'src/saturn/rstage15/sprbank.c',
    'src/saturn/rstage15/entupd.c',
    'src/saturn/rstage15/hlay.c',
    'src/saturn/rstage15/vlay.c',
    'src/saturn/rstage15/laydata.c',
    'src/saturn/rstage15/metadata.c',
    'src/saturn/rstage15/stdata.c',
    'src/saturn/rstage15/prcfg.c',
    'src/saturn/rstage15/gold.c',
    'src/saturn/rstage15/przan.c',
    'src/saturn/rstage15/ent04.c',
    'src/saturn/rstage15/ent09.c',
    'src/saturn/rstage15/expl.c',
    'src/saturn/rstage15/ent05.c',
    'src/saturn/rstage15/ent06.c',
    'src/saturn/rstage15/ent07.c',
    'src/saturn/rstage15/3dcoord.c',
    'src/saturn/rstage15/3dindex.c',
    'src/saturn/rstage15/ent15.c',
    'src/saturn/rstage15/s22res.c',
    'src/saturn/rstage15/ent29.c',
    'src/saturn/rstage15/s22gfx.c',
    'src/saturn/rstage15/s22part.c',
    'src/saturn/rstage15/s23res.c',
    'src/saturn/rstage15/ent32.c',
    'src/saturn/rstage15/s23gfx.c',
    'src/saturn/rstage15/s23part.c',
    'src/saturn/rstage15/s24res.c',
    'src/saturn/rstage15/ent34.c',
    'src/saturn/rstage15/s24gfx.c',
    'src/saturn/rstage15/s24part.c',
    'src/saturn/rstage15/s25res.c',
    'src/saturn/rstage15/ent43.c',
    'src/saturn/rstage15/s25gfx.c',
    'src/saturn/rstage15/s25part.c',
    'src/saturn/rstage15/s26res.c',
    'src/saturn/rstage15/ent50.c',
    'src/saturn/rstage15/s26gfx.c',
    'src/saturn/rstage15/s26part.c',
    'src/saturn/rstage15/s27res.c',
    'src/saturn/rstage15/entcopp.c',
    'src/saturn/rstage15/s27gfx.c',
    'src/saturn/rstage15/s27part.c',
    'src/saturn/rstage15/s28res.c',
    'src/saturn/rstage15/entguard.c',
    'src/saturn/rstage15/s28gfx.c',
    'src/saturn/rstage15/bss.c',
    'src/saturn/stage_15.c',
    'src/saturn/stage_15/header.c',
    'src/saturn/stage_15/s16res.c',
    'src/saturn/stage_15/sprbank.c',
    'src/saturn/stage_15/entupd.c',
    'src/saturn/stage_15/hlay.c',
    'src/saturn/stage_15/vlay.c',
    'src/saturn/stage_15/laydata.c',
    'src/saturn/stage_15/metadata.c',
    'src/saturn/stage_15/stdata.c',
    'src/saturn/stage_15/prcfg.c',
    'src/saturn/stage_15/gold.c',
    'src/saturn/stage_15/przan.c',
    'src/saturn/stage_15/ent04.c',
    'src/saturn/stage_15/ent09.c',
    'src/saturn/stage_15/expl.c',
    'src/saturn/stage_15/ent05.c',
    'src/saturn/stage_15/ent06.c',
    'src/saturn/stage_15/ent07.c',
    'src/saturn/stage_15/3dcoord.c',
    'src/saturn/stage_15/3dindex.c',
    'src/saturn/stage_15/ent15.c',
    'src/saturn/stage_15/s23res.c',
    'src/saturn/stage_15/entskbst.c',
    'src/saturn/stage_15/s23gfx.c',
    'src/saturn/stage_15/s23part.c',
    'src/saturn/stage_15/s24res.c',
    'src/saturn/stage_15/entgarg.c',
    'src/saturn/stage_15/s24gfx.c',
    'src/saturn/stage_15/s24part.c',
    'src/saturn/stage_15/s25res.c',
    'src/saturn/stage_15/entbreed.c',
    'src/saturn/stage_15/s25gfx.c',
    'src/saturn/stage_15/s25part.c',
    'src/saturn/stage_15/s26res.c',
    'src/saturn/stage_15/enthface.c',
    'src/saturn/stage_15/s26gfx.c',
    'src/saturn/stage_15/s26part.c',
    'src/saturn/stage_15/s27res.c',
    'src/saturn/stage_15/entwlpr.c',
    'src/saturn/stage_15/s27gfx.c',
    'src/saturn/stage_15/s27part.c',
    'src/saturn/stage_15/s28res.c',
    'src/saturn/stage_15/entvenus.c',
    'src/saturn/stage_15/s28gfx.c',
    'src/saturn/stage_15/s28part.c',
    'src/saturn/stage_15/s29res.c',
    'src/saturn/stage_15/ent58.c',
    'src/saturn/stage_15/s29gfx.c',
    'src/saturn/stage_15/s29part.c',
    'src/saturn/stage_15/s30res.c',
    'src/saturn/stage_15/entgard.c',
    'src/saturn/stage_15/s30gfx.c',
    'src/saturn/stage_15/s30part.c',
    'src/saturn/stage_15/s31res.c',
    'src/saturn/stage_15/entlead.c',
    'src/saturn/stage_15/s31gfx.c',
    'src/saturn/stage_15/bss.c',
    'src/saturn/rstage16.c',
    'src/saturn/rstage16/s16res.c',
    'src/saturn/rstage16/header.c',
    'src/saturn/rstage16/sprbank.c',
    'src/saturn/rstage16/entupd.c',
    'src/saturn/rstage16/hlay.c',
    'src/saturn/rstage16/vlay.c',
    'src/saturn/rstage16/laydata.c',
    'src/saturn/rstage16/metadata.c',
    'src/saturn/rstage16/stdata.c',
    'src/saturn/rstage16/prcfg.c',
    'src/saturn/rstage16/gold.c',
    'src/saturn/rstage16/przan.c',
    'src/saturn/rstage16/ent04.c',
    'src/saturn/rstage16/ent09.c',
    'src/saturn/rstage16/expl.c',
    'src/saturn/rstage16/ent05.c',
    'src/saturn/rstage16/ent06.c',
    'src/saturn/rstage16/ent07.c',
    'src/saturn/rstage16/3dcoord.c',
    'src/saturn/rstage16/3dindex.c',
    'src/saturn/rstage16/ent15.c',
    'src/saturn/rstage16/s17part.c',
    'src/saturn/rstage16/s18res.c',
    'src/saturn/rstage16/ent20.c',
    'src/saturn/rstage16/s18gfx.c',
    'src/saturn/rstage16/s18part.c',
    'src/saturn/rstage16/s19res.c',
    'src/saturn/rstage16/entwrth.c',
    'src/saturn/rstage16/s19gfx.c',
    'src/saturn/rstage16/s19part.c',
    'src/saturn/rstage16/s20res.c',
    'src/saturn/rstage16/entwight.c',
    'src/saturn/rstage16/s20gfx.c',
    'src/saturn/rstage16/s20part.c',
    'src/saturn/rstage16/s21res.c',
    'src/saturn/rstage16/entgarg.c',
    'src/saturn/rstage16/s21gfx.c',
    'src/saturn/rstage16/s21part.c',
    'src/saturn/rstage16/s22res.c',
    'src/saturn/rstage16/ent34.c',
    'src/saturn/rstage16/s22gfx.c',
    'src/saturn/rstage16/s22part.c',
    'src/saturn/rstage16/s23res.c',
    'src/saturn/rstage16/ent37.c',
    'src/saturn/rstage16/s23gfx.c',
    'src/saturn/rstage16/bss.c',
    'src/saturn/stage_16.c',
    'src/saturn/stage_16/s16res.c',
    'src/saturn/stage_16/header.c',
    'src/saturn/stage_16/sprbank.c',
    'src/saturn/stage_16/entupd.c',
    'src/saturn/stage_16/hlay.c',
    'src/saturn/stage_16/vlay.c',
    'src/saturn/stage_16/laydata.c',
    'src/saturn/stage_16/metadata.c',
    'src/saturn/stage_16/stdata.c',
    'src/saturn/stage_16/prcfg.c',
    'src/saturn/stage_16/gold.c',
    'src/saturn/stage_16/przan.c',
    'src/saturn/stage_16/ent04.c',
    'src/saturn/stage_16/ent09.c',
    'src/saturn/stage_16/expl.c',
    'src/saturn/stage_16/ent05.c',
    'src/saturn/stage_16/ent06.c',
    'src/saturn/stage_16/ent07.c',
    'src/saturn/stage_16/3dcoord.c',
    'src/saturn/stage_16/3dindex.c',
    'src/saturn/stage_16/ent15.c',
    'src/saturn/stage_16/s20res.c',
    'src/saturn/stage_16/ent23.c',
    'src/saturn/stage_16/s20gfx.c',
    'src/saturn/stage_16/s20part.c',
    'src/saturn/stage_16/s21res.c',
    'src/saturn/stage_16/ent25.c',
    'src/saturn/stage_16/s21gfx.c',
    'src/saturn/stage_16/s21part.c',
    'src/saturn/stage_16/s22res.c',
    'src/saturn/stage_16/entskbst.c',
    'src/saturn/stage_16/s22gfx.c',
    'src/saturn/stage_16/s22part.c',
    'src/saturn/stage_16/s23res.c',
    'src/saturn/stage_16/entspec.c',
    'src/saturn/stage_16/s23gfx.c',
    'src/saturn/stage_16/s23part.c',
    'src/saturn/stage_16/s24res.c',
    'src/saturn/stage_16/entgarg.c',
    'src/saturn/stage_16/s24gfx.c',
    'src/saturn/stage_16/s24part.c',
    'src/saturn/stage_16/s25res.c',
    'src/saturn/stage_16/entbreed.c',
    'src/saturn/stage_16/s25gfx.c',
    'src/saturn/stage_16/s25part.c',
    'src/saturn/stage_16/s26res.c',
    'src/saturn/stage_16/entwisp.c',
    'src/saturn/stage_16/s26gfx.c',
    'src/saturn/stage_16/bss.c',
    'src/saturn/stage_14.c',
    'src/saturn/stage_14/header.c',
    'src/saturn/stage_14/s16res.c',
    'src/saturn/stage_14/sprbank.c',
    'src/saturn/stage_14/entupd.c',
    'src/saturn/stage_14/hlay.c',
    'src/saturn/stage_14/vlay.c',
    'src/saturn/stage_14/laydata.c',
    'src/saturn/stage_14/metadata.c',
    'src/saturn/stage_14/elev.c',
    'src/saturn/stage_14/prio.c',
    'src/saturn/stage_14/cutscn.c',
    'src/saturn/stage_14/ent22.c',
    'src/saturn/stage_14/prcfg.c',
    'src/saturn/stage_14/gold.c',
    'src/saturn/stage_14/przan.c',
    'src/saturn/stage_14/ent04.c',
    'src/saturn/stage_14/ent09.c',
    'src/saturn/stage_14/expl.c',
    'src/saturn/stage_14/ent05.c',
    'src/saturn/stage_14/ent06.c',
    'src/saturn/stage_14/ent07.c',
    'src/saturn/stage_14/mariadat.c',
    'src/saturn/stage_14/s21res.c',
    'src/saturn/stage_14/entmaria.c',
    'src/saturn/stage_14/s22res.c',
    'src/saturn/stage_14/entmeff.c',
    'src/saturn/stage_14/s21gfx.c',
    'src/saturn/stage_14/s22gfx.c',
    'src/saturn/t_bat.c',
    'src/saturn/t_bat/bathead.c',
    'src/saturn/t_bat/batmeta.c',
    'src/saturn/t_bat/batbss.c',
    'src/saturn/t_fairy2.c',
    'src/saturn/t_fairy2/header.c',
    'src/saturn/t_fairy2/data.c',
    'src/saturn/sub.c',
    'src/saturn/sub/header.c',
    'src/saturn/sub/data.c',
    'src/saturn/logo.c',
    'src/saturn/logo/header.c',
    'src/saturn/logo/data.c',
    'src/saturn/title.c',
    'src/saturn/title/header.c',
    'src/saturn/title/data.c',
    'src/saturn/warp.c',
    'src/saturn/warp/obtain.c',
    'src/saturn/warp/warpmid.c',
    'src/saturn/warp/rockspr.c',
    'src/saturn/warp/roomspr.c',
    'src/saturn/warp/header.c',
    'src/saturn/warp/locbank.c',
    'src/saturn/warp/sprbank.c',
    'src/saturn/warp/entupd.c',
    'src/saturn/warp/laydef.c',
    'src/saturn/warp/hlaydat.c',
    'src/saturn/warp/hempty.c',
    'src/saturn/warp/vlaydat.c',
    'src/saturn/warp/vempty.c',
    'src/saturn/warp/layres.c',
    'src/saturn/warp/roomtbl.c',
    'src/saturn/warp/lookup.c',
    'src/saturn/warp/locent.c',
    'src/saturn/warp/state.c',
    'src/saturn/warp/collect.c',
    'src/saturn/warp/entstd.c',
    'src/saturn/warp/prizecfg.c',
    'src/saturn/warp/relicdat.c',
    'src/saturn/warp/reddoor.c',
    'src/saturn/warp/expldat.c',
    'src/saturn/warp/effect.c',
    'src/saturn/warp/particle.c',
    'src/saturn/maria.c',
    'src/saturn/maria/header.c',
    'src/saturn/maria/hdrstub.c',
    'src/saturn/maria/colpal.c',
    'src/saturn/maria/statefx.c',
    'src/saturn/maria/sensors.c',
    'src/saturn/maria/bpdefs.c',
    'src/saturn/maria/effects.c',
    'src/saturn/maria/blink.c',
    'src/saturn/maria/ring.c',
    'src/saturn/maria/ice.c',
    'src/saturn/maria/light.c',
    'src/saturn/maria/anims.c',
    'src/saturn/maria/hitboxes.c',
    'src/saturn/maria/palette.c',
    'src/saturn/maria/frames.c',
    'src/saturn/maria/images.c',
    'src/saturn/maria/sprpkg1.c',
    'src/saturn/maria/sprpkg2.c',
    'src/saturn/maria/sprpkg3.c',
    'src/saturn/maria/sprpkg4.c',
    'src/saturn/maria/sprpkg5.c',
    'src/saturn/maria/sprpkg6.c',
    'src/saturn/maria/sprpkg7.c',
    'src/saturn/maria/sprpkg8.c',
    'src/saturn/maria/sprpkg9.c',
    'src/saturn/maria/sprpkg10.c',
    'src/saturn/maria/sprpkg11.c',
    'src/saturn/maria/sprpkg12.c',
    'src/saturn/maria/resarray.c',
    'src/saturn/maria/sprbanks.c',
    'src/saturn/maria/gfxloads.c',
    'src/saturn/maria/ent87dat.c',
    'src/saturn/maria/subwpdat.c',
    'src/saturn/maria/entanims.c',
    'src/saturn/maria/enddata.c',
    'src/saturn/maria/castmap.c',
    'src/saturn/maria/mapcmd.c',
    'src/saturn/maria/mapui.c',
    'src/saturn/maria/deathgfx.c',
    'src/saturn/maria/coffsyms.c',
]

o2_srcs = [
        'src/saturn/lib/gfs/gfs.c',
        'src/saturn/lib/gfs/gfs_cdf.c',
        'src/saturn/lib/gfs/gfs_mmf.c',
        'src/saturn/lib/gfs/gfs_sff.c',
        'src/saturn/lib/gfs/gfs_dir.c',
        'src/saturn/lib/gfs/gfs_trn.c',
        'src/saturn/lib/gfs/gfs_buf.c',
        'src/saturn/lib/gfs/gfs_cdb.c',
        'src/saturn/lib/gfs/gfs_cdc.c',
        'src/saturn/lib/gfs/gfs_mmb.c',
        'src/saturn/lib/gfs/gfs_mmc.c',
        'src/saturn/lib/gfs/gfs_sfb.c',
]

lib_srcs = [
    'src/saturn/lib/bup.c',
    'src/saturn/lib/cdc/cdc_drv.c',
    'src/saturn/lib/cdc/cdc_cmn.c',
    'src/saturn/lib/cdc/cdc_reg.c',
    'src/saturn/lib/cdc/cdc_cfs.c',
    'src/saturn/lib/cdc/cdc_bio.c',
    'src/saturn/lib/cdc/cdc_sel.c',
    'src/saturn/lib/cdc/cdc_bif.c',
    'src/saturn/lib/cdc/cdc_dev.c',
    'src/saturn/lib/cdc/cdc_sub.c',
    'src/saturn/lib/csh.c',
    'src/saturn/lib/dma/dma_cpum.c',
    'src/saturn/lib/dma/dma_scu1.c',
    'src/saturn/lib/dma/dma_scu0.c',
    'src/saturn/lib/dma/dma_cpu0.c',
    'src/saturn/lib/mth.c',
    'src/saturn/lib/int.c',
    'src/saturn/lib/per.c',
    'src/saturn/lib/scl.c',
    'src/saturn/lib/spr/spr_1c.c',
    'src/saturn/lib/spr/spr_2c.c',
    'src/saturn/lib/spr/spr_slv.c',
    'src/saturn/lib/sys.c',
    
    'src/saturn/lib/sys_3.c',
    'src/saturn/lib/sound_driver.c',
    'src/saturn/zero/workbuf.c',
    'src/saturn/lib/sys_tail.c',
]

asm_srcs = [
    'src/saturn/lib/mth/mth_fixd.s',
    'src/saturn/lib/mth/mth_mtrx.s',
    'src/saturn/lib/mth/mth_ps2d.s',
    'src/saturn/lib/mth/mth_tri.s',
    'src/saturn/lib/spr/spr_2a.s',
    'src/saturn/lib/sys/sys_mac1.s',
    'src/saturn/lib/sys_2.s',
]

# O0 srcs
add_srcs(lib_srcs, build_base_path, "O0")

add_srcs(o2_srcs, build_base_path, "O2")

WEAPON_OPT = "O3"
add_srcs(snd_srcs, build_base_path, "O3")

def elf_srcs(srcs, output_dir):
    for src in srcs:
        filename_without_extension = os.path.splitext(os.path.basename(src))[0]
        relative_path = os.path.relpath(src, 'src/saturn')
        obj_dir = os.path.join(output_dir, os.path.dirname(relative_path))
        input_name = os.path.join(obj_dir, f"{filename_without_extension}.cof")
        obj_name = os.path.join(obj_dir, f"{filename_without_extension}.o")
        ninja.build(
            obj_name,
            'coff2elf',
            inputs=[input_name])

elf_srcs(snd_srcs, build_base_path)
elf_srcs(o2_srcs, build_base_path)
elf_srcs(lib_srcs, build_base_path)

def add_asm_srcs(srcs, output_dir):
    for src in srcs:
        filename_without_extension = os.path.splitext(os.path.basename(src))[0]
        relative_path = os.path.relpath(src, 'src/saturn')
        obj_dir = os.path.join(output_dir, os.path.dirname(relative_path))
        cof_name = os.path.join(obj_dir, f"{filename_without_extension}.cof")
        obj_name = os.path.join(obj_dir, f"{filename_without_extension}.o")
        ninja.build(cof_name, 'as', inputs=[src])
        ninja.build(obj_name, 'coff2elf', inputs=[cof_name])

# The objdiff unit list is derived from the splat configs, which include the
# hand-written .text subsegments, so these objects must exist in the report
# tree too.
add_asm_srcs(asm_srcs, build_base_path)

if sotn_progress_report: # skip link step
    ninja.close()
    raise SystemExit(0)

def inherited_symbol_files(target):
    files = ['config/saturn/zero_syms.gen.txt']
    if target != 'zero':
        files.append('config/saturn/game_syms.gen.txt')
        files.append('config/saturn/game_user_syms.txt')
    files.append('config/saturn/zero_user_syms.txt')
    if target not in {'zero', 'game'}:
        files.append(f'config/saturn/{target}_user_syms.txt')
        files.append(f'config/saturn/{target}_syms.gen.txt')
    files.append(f'config/saturn/{target}_data_syms.gen.txt')
    if target != 'zero':
        files.append('build/saturn/zero_link_syms.txt')
    if target not in {'zero', 'game'}:
        files.append('build/saturn/game_link_syms.txt')
    return files

def target_alias_options(target):
    aliases = {
    }
    return ' '.join(
        f'--defsym {name}=0x{address:08X}'
        for name, address in aliases.get(target, {}).items()
    )

def link_objs(srcs, output_dir):
    for src in srcs:
        filename_without_extension = os.path.splitext(os.path.basename(src))[0]
        obj_name = f"{output_dir}/{filename_without_extension}.o"
        elf_name = f"{output_dir}/{filename_without_extension}.elf"
        ld_file = f'{filename_without_extension}.ld'
        symbol_files = inherited_symbol_files(filename_without_extension)

        ninja.build(
            elf_name,
            'link',
            inputs=[obj_name],
            implicit=[SYMBOL_OWNERSHIP_STAMP,
                      f'config/saturn/{ld_file}'] + symbol_files,
            variables={
                'ld_file': ld_file,
                'map_file': f"{output_dir}/{filename_without_extension}.map",
                'symbol_scripts': ' '.join(
                    f'-T {symbol_file}' for symbol_file in symbol_files),
                'target_aliases': target_alias_options(
                    filename_without_extension)})

objs = []

link_objs(objs, 'build/saturn')

def link_multi(multi_objs, output_dir):
    for main_obj, sub_objs in multi_objs.items():
        filename_without_extension = os.path.splitext(os.path.basename(main_obj))[0]
        elf_name = f"{output_dir}/{filename_without_extension}.elf"
        ld_file = f'{filename_without_extension}.ld'
        symbol_files = inherited_symbol_files(filename_without_extension)

        ninja.build(
            elf_name,
            'link_multi',
            inputs=[main_obj],
            implicit=[x for x in sub_objs if x] +
                     [SYMBOL_OWNERSHIP_STAMP,
                      f'config/saturn/{ld_file}'] + symbol_files,
            variables={
                'ld_file': ld_file,
                'map_file': f"{output_dir}/{filename_without_extension}.map",
                'symbol_scripts': ' '.join(
                    f'-T {symbol_file}' for symbol_file in symbol_files),
                'target_aliases': target_alias_options(
                    filename_without_extension),
                'objs': sub_objs})

multi_objs = {
    'build/saturn/alucard.o' : [
        'build/saturn/alucard/animstrm.o',
        'build/saturn/alucard2.o',
        'build/saturn/alucard/header.o',
        'build/saturn/alucard/hdrstub.o',
        'build/saturn/alucard/coredata.o',
        'build/saturn/alucard/animdata.o',
        'build/saturn/alucard/palettes.o',
        'build/saturn/alucard/frames.o',
        'build/saturn/alucard/images.o',
        'build/saturn/alucard/resanim.o',
        'build/saturn/alucard/fxpal.o',
        'build/saturn/alucard/fxmeta.o',
        'build/saturn/alucard/fximgs.o',
        'build/saturn/alucard/cmdanim.o',
        'build/saturn/alucard/sprpkg2.o',
        'build/saturn/alucard/images2.o',
        'build/saturn/alucard/fxframes.o',
        'build/saturn/alucard/fx2imgs.o',
        'build/saturn/alucard/fx2pal.o',
        'build/saturn/alucard/frames3.o',
        'build/saturn/alucard/sprpkg3.o',
        'build/saturn/alucard/frames4.o',
        'build/saturn/alucard/sprpkg4.o',
        'build/saturn/alucard/pkg4pad.o',
        'build/saturn/alucard/frames5.o',
        'build/saturn/alucard/sprpkg5.o',
        'build/saturn/alucard/frames6.o',
        'build/saturn/alucard/sprpkg6.o',
        'build/saturn/alucard/frames7.o',
        'build/saturn/alucard/sprpkg7.o',
        'build/saturn/alucard/frames8.o',
        'build/saturn/alucard/sprpkg8.o',
        'build/saturn/alucard/frames9.o',
        'build/saturn/alucard/pkg9img.o',
        'build/saturn/alucard/pkg9pal.o',
        'build/saturn/alucard/frames10.o',
        'build/saturn/alucard/sprpkg10.o',
        'build/saturn/alucard/resrc.o',
        'build/saturn/alucard/restbl.o',
        'build/saturn/alucard/gfxloads.o',
        'build/saturn/alucard/sensors.o',
        'build/saturn/alucard/reserve.o',
        'build/saturn/alucard/wolfdata.o',
        'build/saturn/alucard/wolfbody.o',
        'build/saturn/alucard/batdata.o',
        'build/saturn/alucard/mischbox.o',
        'build/saturn/alucard/fctanim.o',
        'build/saturn/alucard/entfunc.o',
        'build/saturn/alucard/bpdefs.o',
        'build/saturn/alucard/entrange.o',
        'build/saturn/alucard/fxanim.o',
        'build/saturn/alucard/wepanim.o',
        'build/saturn/alucard/fxmotion.o',
        'build/saturn/alucard/swpanim.o',
        'build/saturn/alucard/subzero.o',
        'build/saturn/alucard/subweap.o',
        'build/saturn/alucard/colors.o',
        'build/saturn/alucard/combat.o',
        'build/saturn/alucard/anims11.o',
        'build/saturn/alucard/lightpal.o',
        'build/saturn/alucard/offsets.o',
        'build/saturn/alucard/lookup.o',
        'build/saturn/alucard/efseq.o',
        'build/saturn/alucard/effect.o',
        'build/saturn/alucard/crash.o',
        'build/saturn/alucard/crossdat.o',
        'build/saturn/alucard/cranim.o',
        'build/saturn/alucard/crmove.o',
        'build/saturn/alucard/crtbl.o',
        'build/saturn/alucard/crmesh.o',
        'build/saturn/alucard/crossgfx.o',
        'build/saturn/alucard/crosscfg.o',
    ],
    'build/saturn/maria.o' : [
        'build/saturn/maria/header.o',
        'build/saturn/maria/hdrstub.o',
        'build/saturn/maria/colpal.o',
        'build/saturn/maria/statefx.o',
        'build/saturn/maria/sensors.o',
        'build/saturn/maria/bpdefs.o',
        'build/saturn/maria/effects.o',
        'build/saturn/maria/blink.o',
        'build/saturn/maria/ring.o',
        'build/saturn/maria/ice.o',
        'build/saturn/maria/light.o',
        'build/saturn/maria/anims.o',
        'build/saturn/maria/hitboxes.o',
        'build/saturn/maria/palette.o',
        'build/saturn/maria/frames.o',
        'build/saturn/maria/images.o',
        'build/saturn/maria/sprpkg1.o',
        'build/saturn/maria/sprpkg2.o',
        'build/saturn/maria/sprpkg3.o',
        'build/saturn/maria/sprpkg4.o',
        'build/saturn/maria/sprpkg5.o',
        'build/saturn/maria/sprpkg6.o',
        'build/saturn/maria/sprpkg7.o',
        'build/saturn/maria/sprpkg8.o',
        'build/saturn/maria/sprpkg9.o',
        'build/saturn/maria/sprpkg10.o',
        'build/saturn/maria/sprpkg11.o',
        'build/saturn/maria/sprpkg12.o',
        'build/saturn/maria/resarray.o',
        'build/saturn/maria/sprbanks.o',
        'build/saturn/maria/gfxloads.o',
        'build/saturn/maria/ent87dat.o',
        'build/saturn/maria/subwpdat.o',
        'build/saturn/maria/entanims.o',
        'build/saturn/maria/enddata.o',
        'build/saturn/maria/castmap.o',
        'build/saturn/maria/mapcmd.o',
        'build/saturn/maria/mapui.o',
        'build/saturn/maria/deathgfx.o',
        'build/saturn/maria/coffsyms.o',
    ],
    'build/saturn/stage_02.o' : [
        'build/saturn/stage_02/sthead.o',
        'build/saturn/stage_02/stprolo.o',
        'build/saturn/stage_02/stbrkgfx.o',
        'build/saturn/stage_02/stglobe.o',
        'build/saturn/stage_02/stlife.o',
        'build/saturn/stage_02/stblue.o',
        'build/saturn/stage_02/stsubgfx.o',
        'build/saturn/stage_02/stelevgf.o',
        'build/saturn/stage_02/st74gfx.o',
        'build/saturn/stage_02/stmargfx.o',
        'build/saturn/stage_02/stsprbnk.o',
        'build/saturn/stage_02/stentupd.o',
        'build/saturn/stage_02/sthlay.o',
        'build/saturn/stage_02/stvlay.o',
        'build/saturn/stage_02/stprize.o',
        'build/saturn/stage_02/sthlaydt.o',
        'build/saturn/stage_02/stvlaydt.o',
        'build/saturn/stage_02/stlayer.o',
        'build/saturn/stage_02/strmgfx.o',
        'build/saturn/stage_02/stprops.o',
        'build/saturn/stage_02/strooms.o',
        'build/saturn/stage_02/stbreak.o',
        'build/saturn/stage_02/stent00.o',
        'build/saturn/stage_02/stent08.o',
        'build/saturn/stage_02/stcont.o',
        'build/saturn/stage_02/stpuff.o',
        'build/saturn/stage_02/stent01.o',
        'build/saturn/stage_02/stsubwp.o',
        'build/saturn/stage_02/stent15.o',
        'build/saturn/stage_02/stent20.o',
        'build/saturn/stage_02/stent02.o',
        'build/saturn/stage_02/stwalls.o',
        'build/saturn/stage_02/stent16.o',
        'build/saturn/stage_02/stent21.o',
        'build/saturn/stage_02/stent22.o',
        'build/saturn/stage_02/stcutdat.o',
        'build/saturn/stage_02/stent17.o',
        'build/saturn/stage_02/stcutst.o',
        'build/saturn/stage_02/stcutsc.o',
        'build/saturn/stage_02/stcuttrl.o',
        'build/saturn/stage_02/stent03.o',
        'build/saturn/stage_02/stmaria.o',
        'build/saturn/stage_02/stlookup.o',
        'build/saturn/stage_02/stprcfg.o',
        'build/saturn/stage_02/stgold.o',
        'build/saturn/stage_02/stprzan.o',
        'build/saturn/stage_02/stent04.o',
        'build/saturn/stage_02/stent09.o',
        'build/saturn/stage_02/stexpl.o',
        'build/saturn/stage_02/stent05.o',
        'build/saturn/stage_02/stent06.o',
        'build/saturn/stage_02/stent07.o',
        'build/saturn/stage_02/st3dco.o',
        'build/saturn/stage_02/st3didx.o',
        'build/saturn/stage_02/stent18.o',
        'build/saturn/stage_02/stdata37.o',
        'build/saturn/stage_02/stbank28.o',
        'build/saturn/stage_02/stent19.o',
        'build/saturn/stage_02/stdata38.o',
        'build/saturn/stage_02/stspr37.o',
        'build/saturn/stage_02/stfrm38.o',
        'build/saturn/stage_02/stspr37b.o',
        'build/saturn/stage_02/stanim38.o',
        'build/saturn/stage_02/stdat38.o',
        'build/saturn/stage_02/stbank29.o',
        'build/saturn/stage_02/stent11.o',
        'build/saturn/stage_02/stsa38.o',
        'build/saturn/stage_02/stspr38.o',
        'build/saturn/stage_02/stfrm38a.o',
        'build/saturn/stage_02/stfp38.o',
        'build/saturn/stage_02/stspr38b.o',
        'build/saturn/stage_02/stbank30.o',
        'build/saturn/stage_02/stent14.o',
        'build/saturn/stage_02/stsa40.o',
        'build/saturn/stage_02/stspr40.o',
        'build/saturn/stage_02/stfrm40.o',
        'build/saturn/stage_02/stfp40.o',
        'build/saturn/stage_02/stspr40b.o',
        'build/saturn/stage_02/stbank31.o',
        'build/saturn/stage_02/stent13.o',
        'build/saturn/stage_02/stsa42.o',
        'build/saturn/stage_02/stspr42.o',
        'build/saturn/stage_02/stfrm42.o',
        'build/saturn/stage_02/stfp42.o',
        'build/saturn/stage_02/stspr42b.o',
        'build/saturn/stage_02/stbank32.o',
        'build/saturn/stage_02/stent12.o',
        'build/saturn/stage_02/stsa45.o',
        'build/saturn/stage_02/stspr45.o',
        'build/saturn/stage_02/stfrm45.o',
        'build/saturn/stage_02/stfp45.o',
        'build/saturn/stage_02/stspr45b.o',
        'build/saturn/stage_02/stbank33.o',
        'build/saturn/stage_02/stent10.o',
        'build/saturn/stage_02/stdat48.o',
        'build/saturn/stage_02/stspr48.o',
        'build/saturn/stage_02/stfrm48.o',
        'build/saturn/stage_02/stfp48.o',
        'build/saturn/stage_02/stspr48b.o',
    ],
    'build/saturn/rstage15.o' : [
        'build/saturn/rstage15/header.o',
        'build/saturn/rstage15/s16res.o',
        'build/saturn/rstage15/sprbank.o',
        'build/saturn/rstage15/entupd.o',
        'build/saturn/rstage15/hlay.o',
        'build/saturn/rstage15/vlay.o',
        'build/saturn/rstage15/laydata.o',
        'build/saturn/rstage15/metadata.o',
        'build/saturn/rstage15/stdata.o',
        'build/saturn/rstage15/prcfg.o',
        'build/saturn/rstage15/gold.o',
        'build/saturn/rstage15/przan.o',
        'build/saturn/rstage15/ent04.o',
        'build/saturn/rstage15/ent09.o',
        'build/saturn/rstage15/expl.o',
        'build/saturn/rstage15/ent05.o',
        'build/saturn/rstage15/ent06.o',
        'build/saturn/rstage15/ent07.o',
        'build/saturn/rstage15/3dcoord.o',
        'build/saturn/rstage15/3dindex.o',
        'build/saturn/rstage15/ent15.o',
        'build/saturn/rstage15/s22res.o',
        'build/saturn/rstage15/ent29.o',
        'build/saturn/rstage15/s22gfx.o',
        'build/saturn/rstage15/s22part.o',
        'build/saturn/rstage15/s23res.o',
        'build/saturn/rstage15/ent32.o',
        'build/saturn/rstage15/s23gfx.o',
        'build/saturn/rstage15/s23part.o',
        'build/saturn/rstage15/s24res.o',
        'build/saturn/rstage15/ent34.o',
        'build/saturn/rstage15/s24gfx.o',
        'build/saturn/rstage15/s24part.o',
        'build/saturn/rstage15/s25res.o',
        'build/saturn/rstage15/ent43.o',
        'build/saturn/rstage15/s25gfx.o',
        'build/saturn/rstage15/s25part.o',
        'build/saturn/rstage15/s26res.o',
        'build/saturn/rstage15/ent50.o',
        'build/saturn/rstage15/s26gfx.o',
        'build/saturn/rstage15/s26part.o',
        'build/saturn/rstage15/s27res.o',
        'build/saturn/rstage15/entcopp.o',
        'build/saturn/rstage15/s27gfx.o',
        'build/saturn/rstage15/s27part.o',
        'build/saturn/rstage15/s28res.o',
        'build/saturn/rstage15/entguard.o',
        'build/saturn/rstage15/s28gfx.o',
        'build/saturn/rstage15/bss.o',
    ],
    'build/saturn/stage_15.o' : [
        'build/saturn/stage_15/header.o',
        'build/saturn/stage_15/s16res.o',
        'build/saturn/stage_15/sprbank.o',
        'build/saturn/stage_15/entupd.o',
        'build/saturn/stage_15/hlay.o',
        'build/saturn/stage_15/vlay.o',
        'build/saturn/stage_15/laydata.o',
        'build/saturn/stage_15/metadata.o',
        'build/saturn/stage_15/stdata.o',
        'build/saturn/stage_15/prcfg.o',
        'build/saturn/stage_15/gold.o',
        'build/saturn/stage_15/przan.o',
        'build/saturn/stage_15/ent04.o',
        'build/saturn/stage_15/ent09.o',
        'build/saturn/stage_15/expl.o',
        'build/saturn/stage_15/ent05.o',
        'build/saturn/stage_15/ent06.o',
        'build/saturn/stage_15/ent07.o',
        'build/saturn/stage_15/3dcoord.o',
        'build/saturn/stage_15/3dindex.o',
        'build/saturn/stage_15/ent15.o',
        'build/saturn/stage_15/s23res.o',
        'build/saturn/stage_15/entskbst.o',
        'build/saturn/stage_15/s23gfx.o',
        'build/saturn/stage_15/s23part.o',
        'build/saturn/stage_15/s24res.o',
        'build/saturn/stage_15/entgarg.o',
        'build/saturn/stage_15/s24gfx.o',
        'build/saturn/stage_15/s24part.o',
        'build/saturn/stage_15/s25res.o',
        'build/saturn/stage_15/entbreed.o',
        'build/saturn/stage_15/s25gfx.o',
        'build/saturn/stage_15/s25part.o',
        'build/saturn/stage_15/s26res.o',
        'build/saturn/stage_15/enthface.o',
        'build/saturn/stage_15/s26gfx.o',
        'build/saturn/stage_15/s26part.o',
        'build/saturn/stage_15/s27res.o',
        'build/saturn/stage_15/entwlpr.o',
        'build/saturn/stage_15/s27gfx.o',
        'build/saturn/stage_15/s27part.o',
        'build/saturn/stage_15/s28res.o',
        'build/saturn/stage_15/entvenus.o',
        'build/saturn/stage_15/s28gfx.o',
        'build/saturn/stage_15/s28part.o',
        'build/saturn/stage_15/s29res.o',
        'build/saturn/stage_15/ent58.o',
        'build/saturn/stage_15/s29gfx.o',
        'build/saturn/stage_15/s29part.o',
        'build/saturn/stage_15/s30res.o',
        'build/saturn/stage_15/entgard.o',
        'build/saturn/stage_15/s30gfx.o',
        'build/saturn/stage_15/s30part.o',
        'build/saturn/stage_15/s31res.o',
        'build/saturn/stage_15/entlead.o',
        'build/saturn/stage_15/s31gfx.o',
        'build/saturn/stage_15/bss.o',
    ],
    'build/saturn/rstage16.o' : [
        'build/saturn/rstage16/header.o',
        'build/saturn/rstage16/s16res.o',
        'build/saturn/rstage16/sprbank.o',
        'build/saturn/rstage16/entupd.o',
        'build/saturn/rstage16/hlay.o',
        'build/saturn/rstage16/vlay.o',
        'build/saturn/rstage16/laydata.o',
        'build/saturn/rstage16/metadata.o',
        'build/saturn/rstage16/stdata.o',
        'build/saturn/rstage16/prcfg.o',
        'build/saturn/rstage16/gold.o',
        'build/saturn/rstage16/przan.o',
        'build/saturn/rstage16/ent04.o',
        'build/saturn/rstage16/ent09.o',
        'build/saturn/rstage16/expl.o',
        'build/saturn/rstage16/ent05.o',
        'build/saturn/rstage16/ent06.o',
        'build/saturn/rstage16/ent07.o',
        'build/saturn/rstage16/3dcoord.o',
        'build/saturn/rstage16/3dindex.o',
        'build/saturn/rstage16/ent15.o',
        'build/saturn/rstage16/s17part.o',
        'build/saturn/rstage16/s18res.o',
        'build/saturn/rstage16/ent20.o',
        'build/saturn/rstage16/s18gfx.o',
        'build/saturn/rstage16/s18part.o',
        'build/saturn/rstage16/s19res.o',
        'build/saturn/rstage16/entwrth.o',
        'build/saturn/rstage16/s19gfx.o',
        'build/saturn/rstage16/s19part.o',
        'build/saturn/rstage16/s20res.o',
        'build/saturn/rstage16/entwight.o',
        'build/saturn/rstage16/s20gfx.o',
        'build/saturn/rstage16/s20part.o',
        'build/saturn/rstage16/s21res.o',
        'build/saturn/rstage16/entgarg.o',
        'build/saturn/rstage16/s21gfx.o',
        'build/saturn/rstage16/s21part.o',
        'build/saturn/rstage16/s22res.o',
        'build/saturn/rstage16/ent34.o',
        'build/saturn/rstage16/s22gfx.o',
        'build/saturn/rstage16/s22part.o',
        'build/saturn/rstage16/s23res.o',
        'build/saturn/rstage16/ent37.o',
        'build/saturn/rstage16/s23gfx.o',
        'build/saturn/rstage16/bss.o',
    ],
    'build/saturn/stage_16.o' : [
        'build/saturn/stage_16/header.o',
        'build/saturn/stage_16/s16res.o',
        'build/saturn/stage_16/sprbank.o',
        'build/saturn/stage_16/entupd.o',
        'build/saturn/stage_16/hlay.o',
        'build/saturn/stage_16/vlay.o',
        'build/saturn/stage_16/laydata.o',
        'build/saturn/stage_16/metadata.o',
        'build/saturn/stage_16/stdata.o',
        'build/saturn/stage_16/prcfg.o',
        'build/saturn/stage_16/gold.o',
        'build/saturn/stage_16/przan.o',
        'build/saturn/stage_16/ent04.o',
        'build/saturn/stage_16/ent09.o',
        'build/saturn/stage_16/expl.o',
        'build/saturn/stage_16/ent05.o',
        'build/saturn/stage_16/ent06.o',
        'build/saturn/stage_16/ent07.o',
        'build/saturn/stage_16/3dcoord.o',
        'build/saturn/stage_16/3dindex.o',
        'build/saturn/stage_16/ent15.o',
        'build/saturn/stage_16/s20res.o',
        'build/saturn/stage_16/ent23.o',
        'build/saturn/stage_16/s20gfx.o',
        'build/saturn/stage_16/s20part.o',
        'build/saturn/stage_16/s21res.o',
        'build/saturn/stage_16/ent25.o',
        'build/saturn/stage_16/s21gfx.o',
        'build/saturn/stage_16/s21part.o',
        'build/saturn/stage_16/s22res.o',
        'build/saturn/stage_16/entskbst.o',
        'build/saturn/stage_16/s22gfx.o',
        'build/saturn/stage_16/s22part.o',
        'build/saturn/stage_16/s23res.o',
        'build/saturn/stage_16/entspec.o',
        'build/saturn/stage_16/s23gfx.o',
        'build/saturn/stage_16/s23part.o',
        'build/saturn/stage_16/s24res.o',
        'build/saturn/stage_16/entgarg.o',
        'build/saturn/stage_16/s24gfx.o',
        'build/saturn/stage_16/s24part.o',
        'build/saturn/stage_16/s25res.o',
        'build/saturn/stage_16/entbreed.o',
        'build/saturn/stage_16/s25gfx.o',
        'build/saturn/stage_16/s25part.o',
        'build/saturn/stage_16/s26res.o',
        'build/saturn/stage_16/entwisp.o',
        'build/saturn/stage_16/s26gfx.o',
        'build/saturn/stage_16/bss.o',
    ],
    'build/saturn/stage_14.o' : [
        'build/saturn/stage_14/header.o',
        'build/saturn/stage_14/s16res.o',
        'build/saturn/stage_14/sprbank.o',
        'build/saturn/stage_14/entupd.o',
        'build/saturn/stage_14/hlay.o',
        'build/saturn/stage_14/vlay.o',
        'build/saturn/stage_14/laydata.o',
        'build/saturn/stage_14/metadata.o',
        'build/saturn/stage_14/elev.o',
        'build/saturn/stage_14/prio.o',
        'build/saturn/stage_14/cutscn.o',
        'build/saturn/stage_14/ent22.o',
        'build/saturn/stage_14/prcfg.o',
        'build/saturn/stage_14/gold.o',
        'build/saturn/stage_14/przan.o',
        'build/saturn/stage_14/ent04.o',
        'build/saturn/stage_14/ent09.o',
        'build/saturn/stage_14/expl.o',
        'build/saturn/stage_14/ent05.o',
        'build/saturn/stage_14/ent06.o',
        'build/saturn/stage_14/ent07.o',
        'build/saturn/stage_14/mariadat.o',
        'build/saturn/stage_14/s21res.o',
        'build/saturn/stage_14/entmaria.o',
        'build/saturn/stage_14/s22res.o',
        'build/saturn/stage_14/entmeff.o',
        'build/saturn/stage_14/s21gfx.o',
        'build/saturn/stage_14/s22gfx.o',
    ],
    'build/saturn/t_bat.o' : [
        'build/saturn/t_bat/bathead.o',
        'build/saturn/t_bat/batmeta.o',
        'build/saturn/t_bat/batbss.o',
    ],
    'build/saturn/t_fairy2.o' : [
        'build/saturn/t_fairy2/header.o',
        'build/saturn/t_fairy2/data.o',
    ],
    'build/saturn/sub.o' : [
        'build/saturn/sub/header.o',
        'build/saturn/sub/data.o',
    ],
    'build/saturn/richter.o' : [
        'build/saturn/ric/pl_main.o',
        'build/saturn/ric/pl_steps.o',
        'build/saturn/ric/pl_setstep.o',
        'build/saturn/ric/pl_utils.o',
        'build/saturn/ric/pl_collision.o',
        'build/saturn/ric/pl_blueprints.o',
        'build/saturn/ric/pl_whip.o',
        'build/saturn/ric/pl_subweapon_dummy.o',
        'build/saturn/ric/2F8E8.o',
        'build/saturn/ric/319C4.o',
        'build/saturn/ric/pl_subweapons.o',
        'build/saturn/ric/pl_subweapon_cross.o',
        'build/saturn/ric/pl_subweapon_holywater.o',
        'build/saturn/ric/pl_crash_cross.o',
        'build/saturn/ric/header.o',
        'build/saturn/ric/hdrstub.o',
        'build/saturn/ric/d54568.o',
        'build/saturn/ric/gprolog.o',
        'build/saturn/ric/timers.o',
        'build/saturn/ric/sensors.o',
        'build/saturn/ric/subwdata.o',
        'build/saturn/ric/bpdefs.o',
        'build/saturn/ric/anims.o',
        'build/saturn/ric/hitboxes.o',
        'build/saturn/ric/sprpal1.o',
        'build/saturn/ric/sprfrm1.o',
        'build/saturn/ric/sprimg1.o',
        'build/saturn/ric/sprpkg2.o',
        'build/saturn/ric/sprpkg3.o',
        'build/saturn/ric/sprpkg4.o',
        'build/saturn/ric/sprpkg5.o',
        'build/saturn/ric/sprpkg6.o',
        'build/saturn/ric/sprpkg7.o',
        'build/saturn/ric/sprpkg8.o',
        'build/saturn/ric/sprpkg9.o',
        'build/saturn/ric/sprpkg10.o',
        'build/saturn/ric/sprres.o',
        'build/saturn/ric/gfxloads.o',
        'build/saturn/ric/whipdata.o',
        'build/saturn/ric/whipdat.o',
        'build/saturn/ric/vibanim.o',
        'build/saturn/ric/subwpfx.o',
        'build/saturn/ric/hwdata.o',
        'build/saturn/ric/crossdat.o',
        'build/saturn/ric/castmap.o',
        'build/saturn/ric/mapcmd.o',
        'build/saturn/ric/mapui.o',
        'build/saturn/ric/deathgfx.o',
        'build/saturn/ric/coffres.o',
        'build/saturn/ric/rictail.o',
        'build/saturn/ric/rictl2.o',
    ],
    'build/saturn/game.o' : [
        'build/saturn/game/header.o',
        'build/saturn/game/hdrstub.o',
        'build/saturn/game_2a.o',
        'build/saturn/game/statlbl.o',
        'build/saturn/game_2b.o',
        'build/saturn/game_0.o',
        'build/saturn/game_1.o',
        'build/saturn/game_3a.o',
        'build/saturn/game/primuv.o',
        'build/saturn/game_3b.o',
        'build/saturn/game/cfgjp.o',
        'build/saturn/game/cfgrw1.o',
        'build/saturn/game/cfgrw1b.o',
        'build/saturn/game/cfgrw1c.o',
        'build/saturn/game/cfgrw1d.o',
        'build/saturn/game/jewel.o',
        'build/saturn/game/cfgrw4.o',
        'build/saturn/game/btnmask.o',
        'build/saturn/game/cfgrw2.o',
        'build/saturn/game/lvlhp.o',
        'build/saturn/game/cfgrw3.o',
        'build/saturn/game/mnstate.o',
        'build/saturn/game/cfgrw5.o',
        'build/saturn/game/eqhelp.o',
        'build/saturn/game/mnscroll.o',
        'build/saturn/game/cfgrest.o',
        'build/saturn/game/capetbl.o',
        'build/saturn/game/capepal.o',
        'build/saturn/game/miscend.o',
        'build/saturn/game/sinetbl.o',
        'build/saturn/game/bss.o',
    ],
    'build/saturn/logo.o' : [
        'build/saturn/logo/header.o',
        'build/saturn/logo/data.o',
    ],
    'build/saturn/title.o' : [
        'build/saturn/title/header.o',
        'build/saturn/title/data.o',
    ],
    'build/saturn/warp.o' : [
        'build/saturn/warp/obtain.o',
        'build/saturn/warp/warpmid.o',
        'build/saturn/warp/rockspr.o',
        'build/saturn/warp/roomspr.o',
        'build/saturn/warp/header.o',
        'build/saturn/warp/locbank.o',
        'build/saturn/warp/sprbank.o',
        'build/saturn/warp/entupd.o',
        'build/saturn/warp/laydef.o',
        'build/saturn/warp/hlaydat.o',
        'build/saturn/warp/hempty.o',
        'build/saturn/warp/vlaydat.o',
        'build/saturn/warp/vempty.o',
        'build/saturn/warp/layres.o',
        'build/saturn/warp/roomtbl.o',
        'build/saturn/warp/lookup.o',
        'build/saturn/warp/locent.o',
        'build/saturn/warp/state.o',
        'build/saturn/warp/collect.o',
        'build/saturn/warp/entstd.o',
        'build/saturn/warp/prizecfg.o',
        'build/saturn/warp/relicdat.o',
        'build/saturn/warp/reddoor.o',
        'build/saturn/warp/expldat.o',
        'build/saturn/warp/effect.o',
        'build/saturn/warp/particle.o',
    ],
    'build/saturn/zero.o' : [
        'build/saturn/zero_0.o',
        'build/saturn/zero_1.o',
        'build/saturn/lib/snd.o',
        'build/saturn/zero_2.o',
        'build/saturn/zero_3.o',
        'build/saturn/lib/bup.o',
        'build/saturn/lib/cdc/cdc_drv.o',
        'build/saturn/lib/cdc/cdc_cmn.o',
        'build/saturn/lib/cdc/cdc_reg.o',
        'build/saturn/lib/cdc/cdc_cfs.o',
        'build/saturn/lib/cdc/cdc_bio.o',
        'build/saturn/lib/cdc/cdc_sel.o',
        'build/saturn/lib/cdc/cdc_bif.o',
        'build/saturn/lib/cdc/cdc_dev.o',
        'build/saturn/lib/cdc/cdc_sub.o',
        'build/saturn/lib/csh.o',
        'build/saturn/lib/dma/dma_cpum.o',
        'build/saturn/lib/dma/dma_scu1.o',
        'build/saturn/lib/dma/dma_scu0.o',
        'build/saturn/lib/dma/dma_cpu0.o',
        'build/saturn/lib/gfs/gfs.o',
        'build/saturn/lib/gfs/gfs_cdf.o',
        'build/saturn/lib/gfs/gfs_mmf.o',
        'build/saturn/lib/gfs/gfs_sff.o',
        'build/saturn/lib/gfs/gfs_dir.o',
        'build/saturn/lib/gfs/gfs_trn.o',
        'build/saturn/lib/gfs/gfs_buf.o',
        'build/saturn/lib/gfs/gfs_cdb.o',
        'build/saturn/lib/gfs/gfs_cdc.o',
        'build/saturn/lib/gfs/gfs_mmb.o',
        'build/saturn/lib/gfs/gfs_mmc.o',
        'build/saturn/lib/gfs/gfs_sfb.o',
        'build/saturn/lib/mth/mth_fixd.o',
        'build/saturn/lib/mth/mth_mtrx.o',
        'build/saturn/lib/mth/mth_ps2d.o',
        'build/saturn/lib/mth/mth_tri.o',
        'build/saturn/lib/mth.o',
        'build/saturn/lib/int.o',
        'build/saturn/lib/per.o',
        'build/saturn/lib/scl.o',
        'build/saturn/lib/spr/spr_1c.o',
        'build/saturn/lib/spr/spr_2c.o',
        'build/saturn/lib/spr/spr_slv.o',
        'build/saturn/lib/spr/spr_2a.o',
        'build/saturn/lib/sys/sys_mac1.o',
        'build/saturn/lib/sys.o',
        'build/saturn/lib/sys_2.o',
        'build/saturn/lib/sys_3.o',
        'build/saturn/zero/zero_data_0.o',
        'build/saturn/zero/zero_data.o',
        'build/saturn/lib/sound_driver.o',
        'build/saturn/zero/workbuf.o',
        'build/saturn/zero/snddata.o',
        'build/saturn/zero/adpcm.o',
        'build/saturn/zero/sndlut.o',
        'build/saturn/zero/sndcmd.o',
        'build/saturn/zero/stgspr0.o',
        'build/saturn/zero/stgspr1.o',
        'build/saturn/zero/stgspr2.o',
        'build/saturn/zero/stgspr3.o',
        'build/saturn/zero/stgspr4.o',
        'build/saturn/zero/stgspr5.o',
        'build/saturn/zero/stgspr6.o',
        'build/saturn/zero/stgspr7.o',
        'build/saturn/zero/stgspr8.o',
        'build/saturn/zero/stgspr9.o',
        'build/saturn/zero/stgspr10.o',
        'build/saturn/zero/stgspr11.o',
        'build/saturn/zero/stgspr12.o',
        'build/saturn/zero/stgspr13.o',
        'build/saturn/zero/stgspr14.o',
        'build/saturn/zero/fontmap.o',
        'build/saturn/zero/stgfiles.o',
        'build/saturn/zero/sysflag.o',
        'build/saturn/lib/sys_tail.o',
        'build/saturn/zero/bss_0.o',
        'build/saturn/zero/bss.o',
    ]
}

link_multi(multi_objs, 'build/saturn')

ninja.rule('elf2prg',
           command="sh-elf-objcopy -O binary $in $out",
           description='Converting $out from $in')

ninja.rule('elf2prg_fixed',
           command="sh-elf-objcopy -O binary $in $out && truncate -c -s $size $out",
           description='Converting fixed-size $out from $in')

prgs = {
    'zero.elf': '0.BIN',
    'game.elf': 'GAME.PRG',
    'alucard.elf': 'ALUCARD.PRG',
    'richter.elf': 'RICHTER.PRG',
    'stage_02.elf': 'STAGE_02.PRG',
    'rstage15.elf': 'RSTAGE15.PRG',
    'stage_15.elf': 'STAGE_15.PRG',
    'rstage16.elf': 'RSTAGE16.PRG',
    'stage_16.elf': 'STAGE_16.PRG',
    'stage_14.elf': 'STAGE_14.PRG',
    'warp.elf': 'WARP.PRG',
    'title.elf': 'TITLE.PRG',
    'logo.elf': 'LOGO.PRG',
    't_bat.elf': 'T_BAT.PRG',
    't_fairy2.elf': 'T_FAIRY2.PRG',
    'sub.elf': 'SUB.PRG',
    'maria.elf': 'MARIA.PRG'
}

ninja.rule('check_bss_layout',
           command='python3 tools/saturn/check_bss_layout.py $map $object $syms && touch $out',
           description='Checking bss placement in $object')

bss_objects = {
    'zero': ['zero/bss_0', 'zero/bss'],
    'game': ['game/bss'],
    'rstage15': ['rstage15/bss'],
    'stage_15': ['stage_15/bss'],
    'rstage16': ['rstage16/bss'],
    'stage_16': ['stage_16/bss'],
}

def bss_checks(target, output_dir):
    stamps = []
    for obj in bss_objects.get(target, []):
        syms = [f'config/saturn/{name}_user_syms.txt'
                for name in dict.fromkeys([target, 'zero', 'game'])]
        stamp = f'{output_dir}/{obj}.bss.ok'
        ninja.build(
            stamp,
            'check_bss_layout',
            inputs=[f'{output_dir}/{target}.elf', f'{output_dir}/{obj}.o'],
            implicit=['tools/saturn/check_bss_layout.py'] + syms,
            variables={
                'map': f'{output_dir}/{target}.map',
                'object': f'{output_dir}/{obj}.o',
                'syms': ' '.join(syms)})
        stamps.append(stamp)
    return stamps

def make_prgs(prgs, output_dir):
    for elf, prg in prgs.items():
        checks = bss_checks(elf[:-len('.elf')], output_dir)
        if prg in ('T_BAT.PRG', 'T_FAIRY2.PRG'):
            ninja.build(
                f"{output_dir}/{prg}",
                'elf2prg_fixed',
                inputs=[f"{output_dir}/{elf}"],
                implicit=checks,
                variables={'size': 0x7000})
            continue
        ninja.build(
            f"{output_dir}/{prg}",
            'elf2prg',
            inputs=[f"{output_dir}/{elf}"],
            implicit=checks)

make_prgs(prgs, 'build/saturn')

ninja.rule('pad_slot',
           command='sh-elf-objcopy -O binary $in $out && truncate -s $size $out',
           description='Padding $out')
ninja.rule('concat', command='cat $in > $out', description='Joining $out')
weapon_slots = []
for n in range(64):
    name = f'w_{n:02}'
    config = f'config/saturn/weapon/{name}.prg.yaml'
    if not os.path.exists(config):
        continue
    with open(config) as f:
        subs = yaml.safe_load(f)['segments'][0]['subsegments']
    files = list(dict.fromkeys(s['file'] if isinstance(s, dict) else s[2] for s in subs))
    srcs = [f'src/saturn/weapon/{file}.c' for file in files]
    add_srcs(srcs, build_base_path, WEAPON_OPT)
    elf_srcs(srcs, build_base_path)
    objs = [f'build/saturn/weapon/{file}.o' for file in files]
    symbol_files = ['config/saturn/zero_syms.gen.txt', 'config/saturn/game_syms.gen.txt',
                    'config/saturn/game_user_syms.txt', 'config/saturn/zero_user_syms.txt',
                    f'config/saturn/weapon/{name}_data_syms.gen.txt',
                    'build/saturn/zero_link_syms.txt', 'build/saturn/game_link_syms.txt']
    elf = f'build/saturn/weapon/{name}.elf'
    ninja.build(elf, 'link_multi', inputs=[objs[0]], implicit=objs[1:] + [f'config/saturn/weapon/{name}.ld'] + symbol_files,
                variables={'ld_file': f'weapon/{name}.ld', 'map_file': f'build/saturn/weapon/{name}.map',
                           'symbol_scripts': ' '.join(f'-T {x}' for x in symbol_files), 'target_aliases': '',
                           'objs': ' '.join(objs[1:])})
    ninja.build(f'build/saturn/weapon/{name}.bin', 'pad_slot', inputs=[elf], variables={'size': 0x3000})
    weapon_slots.append(f'build/saturn/weapon/{name}.bin')
if len(weapon_slots) == 64:
    ninja.build('build/saturn/WEAPON0.PRG', 'concat', inputs=weapon_slots)

ninja.close()

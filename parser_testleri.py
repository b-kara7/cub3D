#!/usr/bin/env python3
"""cub3D parser: hatali girdileri otomatik, gecerli girdileri elle kontrol et.

Kullanim (proje klasorunde): python3 parser_testleri.py ./cub3D
Sadece dosya uret: python3 parser_testleri.py ./cub3D --generate-only
Harici paket gerektirmez. Mevcut proje dosyalarini degistirmez.
"""

import argparse
import json
import os
from pathlib import Path
import shlex
import subprocess
import sys
import tempfile


def generate(root):
    texture = root / "valid.xpm"
    texture.write_text(
        '/* XPM */\nstatic char *tile[] = {\n'
        '"2 2 2 1",\n"a c #ffffff",\n"b c #444444",\n'
        '"ab",\n"ba"\n};\n', encoding="ascii"
    )
    config = ["NO " + str(texture), "SO " + str(texture),
              "WE " + str(texture), "EA " + str(texture),
              "F 220,100,0", "C 0,0,0"]
    header = "\n".join(config) + "\n\n"
    grid = "11111\n1N001\n11111\n"
    base = header + grid
    bad = []
    good = []
    protected = []

    def save(name, text, valid=False, suffix=".cub"):
        path = root / (name + suffix)
        path.write_bytes(text.encode("utf-8"))
        (good if valid else bad).append({"name": name, "args": [str(path)]})
        return path

    save("valid_base", base, True)
    save("valid_no_final_newline", base.rstrip("\n"), True)
    save("valid_shuffled", "\n\n".join(reversed(config)) + "\n\n" + grid, True)
    save("valid_config_tabs", base.replace("NO ", "\tNO\t  "), True)
    save("valid_trailing_path_space", base.replace(config[0], config[0] + " \t"), True)
    save("valid_before_after_blanks", "\n \t\n" + base + "\n \t\n", True)
    save("valid_rgb_spaces", base.replace("220,100,0", "220, 100, 0"), True)
    save("valid_rgb_bounds", base.replace("220,100,0", "255,255,255"), True)
    save("valid_minimal", header + "111\n1N1\n111\n", True)
    save("valid_irregular", header + "111111\n1N01\n1111\n", True)
    save("valid_enclosed_space", header + "1111111\n1N11111\n111 111\n1111111\n", True)
    for direction in "SEW":
        save("valid_direction_" + direction, base.replace("1N001", "1" + direction + "001"), True)
    # Filename '.cub' alone is a compatibility probe, not an automatic failure.
    dot = root / ".cub"
    dot.write_text(base, encoding="utf-8")

    bad.extend([{"name": "args_none", "args": []},
                {"name": "args_two", "args": [str(root / "valid_base.cub")] * 2},
                {"name": "missing_file", "args": [str(root / "not_exists.cub")]}])
    save("bad_extension", base, suffix=".cub.txt")
    save("empty", "")
    save("only_blanks", "\n \t\n")
    save("no_map", header)
    folder = root / "directory.cub"
    folder.mkdir()
    bad.append({"name": "directory_as_map", "args": [str(folder)]})

    for index, line in enumerate(config):
        key = line.split()[0]
        save("duplicate_" + key, line + "\n" + base)
        remaining = config[:index] + config[index + 1:]
        save("missing_" + key, "\n".join(remaining) + "\n\n" + grid)
    save("unknown_identifier", "XX unknown\n" + base)
    save("identifier_without_separator", base.replace("NO ", "NO"))
    save("empty_texture_path", base.replace(config[0], "NO \t"))
    save("map_before_config", grid + header)
    save("config_inside_map", header + "11111\n1N001\nNO x\n11111\n")
    save("config_after_map", base + "NO x\n")
    save("garbage_after_map", base + "GARBAGE\n")
    save("garbage_after_blank", base + "\nGARBAGE\n")

    bad_colors = ["220,100", "220,100,0,5", "256,0,0", "-1,0,0",
                  "a,b,c", "220,,0", "220,100,", ",220,100", "   ",
                  ",,", "1 2,0,0", "999999999999999999999,0,0"]
    for key, old in [("F", "F 220,100,0"), ("C", "C 0,0,0")]:
        for index, value in enumerate(bad_colors, 1):
            save("bad_rgb_" + key + "_" + str(index), base.replace(old, key + " " + value))

    maps = {
        "no_player": "11111\n10001\n11111\n",
        "two_players": "11111\n1NS01\n11111\n",
        "invalid_character": "11111\n1N201\n11111\n",
        "tab_in_map": "11111\n1N\t01\n11111\n",
        "player_on_edge": "1N111\n10001\n11111\n",
        "open_right": "11111\n1N000\n11111\n",
        "open_bottom": "11111\n1N001\n11011\n",
        "space_neighbor": "11111\n1N 11\n11111\n",
        "irregular_open": "111111\n1N0001\n111\n",
        "disconnected_open": "1111111\n1N11110\n1111111\n",
        "empty_line_inside": "11111\n1N001\n\n11111\n",
        "spaces_line_inside": "11111\n1N001\n   \n11111\n",
        "one_row": "1N1\n",
        "one_column": "1\nN\n1\n",
    }
    for name, content in maps.items():
        save("map_" + name, header + content)

    missing = root / "missing.xpm"
    empty = root / "empty.xpm"
    empty.touch()
    broken = root / "broken.xpm"
    broken.write_text("This is not an XPM file.\n", encoding="ascii")
    for name, path in [("missing", missing), ("empty", empty),
                       ("directory", root), ("broken", broken)]:
        save("texture_" + name, base.replace(str(texture), str(path)))

    if hasattr(os, "geteuid") and os.geteuid() != 0:
        locked_map = save("permission_map", base)
        locked_map.chmod(0)
        protected.append(locked_map)
        locked_texture = root / "locked.xpm"
        locked_texture.write_bytes(texture.read_bytes())
        locked_texture.chmod(0)
        protected.append(locked_texture)
        save("permission_texture", base.replace(str(texture), str(locked_texture)))

    # Probes: no mandatory pass/fail judgment for these format policies.
    (root / "probe_crlf.cub").write_bytes(base.replace("\n", "\r\n").encode())
    return bad, good, protected


def check(binary, case, timeout):
    try:
        result = subprocess.run([str(binary)] + case["args"],
                                capture_output=True, timeout=timeout)
    except subprocess.TimeoutExpired:
        return False, "Zaman asimi: hatali girdi reddedilmemis olabilir; islem sonlandirildi."
    if result.returncode < 0:
        return False, "CRASH/sinyal: " + str(-result.returncode)
    if result.returncode == 0:
        return False, "Hatali girdi basarili kabul edildi (exit 0)."
    if not result.stderr.startswith(b"Error\n"):
        return False, "stderr 'Error\\n' ile baslamiyor: " + repr(result.stderr[:180])
    if not result.stderr[len(b"Error\n"):].strip():
        return False, "Error var, aciklayici mesaj yok."
    output = result.stderr.decode("utf-8", errors="replace").strip()
    return True, output.replace("\n", " | ")[:180]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("binary", nargs="?", default="./cub3D")
    parser.add_argument("--generate-only", action="store_true")
    parser.add_argument("--timeout", type=float, default=5.0)
    args = parser.parse_args()
    binary = Path(args.binary).expanduser().resolve()
    if not args.generate_only and (not binary.is_file() or not os.access(binary, os.X_OK)):
        parser.error("Calistirilabilir cub3D bulunamadi. Once make calistir.")
    if args.timeout <= 0:
        parser.error("timeout pozitif olmali.")
    tests = Path.cwd() / "tests"
    tests.mkdir(exist_ok=True)
    root = Path(tempfile.mkdtemp(prefix="parser_kontrol_", dir=str(tests)))
    protected = []
    failures = 0
    try:
        bad, good, protected = generate(root)
        commands = [shlex.join([str(binary)] + case["args"]) for case in good]
        manual = root / "MANUEL_TESTLER.txt"
        manual.write_text(
            "Her komutu tek tek calistir. Gecerli dosya Error vermeden pencere acmali.\n"
            "Pencerenin bos olmasi yalniz parser testinde hata sayilmaz.\n"
            "Ilk testte ESC, ikinci denemede pencere carpisi ile cik.\n"
            "Parser konum/yon ciktisi varsa N=(0,-1), S=(0,1), E=(1,0), W=(-1,0).\n"
            "\n" + "\n".join(commands) + "\n", encoding="utf-8")
        print("Test klasoru:", root)
        if args.generate_only:
            print("Yalniz dosyalar uretildi; testler calistirilmadi.")
        else:
            report = []
            for case in bad:
                passed, detail = check(binary, case, args.timeout)
                failures += not passed
                report.append({"name": case["name"], "passed": passed, "detail": detail})
                print(("[OK] " if passed else "[FAIL] ") + case["name"] + ": " + detail, flush=True)
            (root / "sonuclar.json").write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8")
            print("\nOtomatik sonuc:", len(bad) - failures, "/", len(bad), "gecti.")
        print("\nSIMDI GECERLI TEMEL HARITAYI ELLE DENE:")
        print(commands[0])
        print("Tum", len(good), "gecerli testin komutlari:", manual)
        print("CRLF ve yalniz '.cub' adi probe dosyalaridir; otomatik hata sayilmaz.")
        print("ONEMLI: Gecerli haritalar acilmadan parser gecti denemez.")
        print("Bu testler leak, Norm, read/malloc hata enjeksiyonu veya relink kontrolu yapmaz.")
        if hasattr(os, "geteuid") and os.geteuid() == 0:
            print("Izin testleri root kullanicida atlandi.")
        return 1 if failures else 0
    finally:
        # Locked fixtures remain available for inspection; restore normal access.
        for path in protected:
            path.chmod(0o600)


if __name__ == "__main__":
    sys.exit(main())

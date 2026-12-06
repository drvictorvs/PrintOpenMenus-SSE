"""Prints what SKSE will see in the built plugin and fails if anything it needs is missing.

Usage: python check_plugin.py <path to PrintOpenMenus.dll>
"""

import struct
import sys

import pefile


def unpack_version(packed):
    # REL::Version::pack(): major 8 bits, minor 8 bits, patch 12 bits, build 4 bits
    return f"{packed >> 24 & 0xFF}.{packed >> 16 & 0xFF}.{packed >> 4 & 0xFFF}.{packed & 0xF}"


def c_string(raw):
    return raw.split(b"\0", 1)[0].decode("utf-8", "replace")


def main(path):
    pe = pefile.PE(path)
    exports = {e.name.decode(): e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}
    print("exports:", ", ".join(sorted(exports)))

    problems = [name for name in ("SKSEPlugin_Load", "SKSEPlugin_Version") if name not in exports]

    if "SKSEPlugin_Version" in exports:
        data = pe.get_data(exports["SKSEPlugin_Version"], 848)
        data_version, plugin_version = struct.unpack_from("<II", data, 0)
        name = c_string(data[8:264])
        author = c_string(data[264:520])
        independence_ex, independence = struct.unpack_from("<II", data, 772)
        compatible = [v for v in struct.unpack_from("<16I", data, 780) if v]
        xse_minimum = struct.unpack_from("<I", data, 844)[0]
        print(f"SKSEPlugin_Version: data version {data_version}, plugin {unpack_version(plugin_version)}")
        print(f"  name {name!r}, author {author!r}")
        uses_address_library = bool(independence & 1 << 0)  # kVersionIndependent_AddressLibraryPostAE
        if not uses_address_library:
            problems.append("address library flag not set")
        print(f"  address library flag {'set' if uses_address_library else 'NOT set'}"
              f" (versionIndependence 0x{independence:X}, Ex 0x{independence_ex:X})")
        print(f"  compatible runtimes {[unpack_version(v) for v in compatible]}, minimum SKSE {unpack_version(xse_minimum)}")
        if name != "PrintOpenMenus":
            problems.append(f"plugin name is {name!r}")

    with open(path, "rb") as f:
        image = f.read()
    for text in (b"PrintOpenMenus", b"ToggleESRAM", b"BetaComment"):
        found = text in image
        print(f"string {text.decode()!r}: {'present' if found else 'MISSING'}")
        if not found:
            problems.append(f"string {text.decode()} missing")

    if problems:
        print("PROBLEMS:", "; ".join(problems))
        return 1
    print("plugin looks complete")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))

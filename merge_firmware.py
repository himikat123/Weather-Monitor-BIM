import os

try:
    Import("env")  # type: ignore
except NameError:
    from SCons.Script import Import, DefaultEnvironment
    Import("env")
    env = DefaultEnvironment()

def merge_bin(source, target, env):
    build_dir = env.subst("$BUILD_DIR")
    firmware = os.path.join(build_dir, "firmware.bin")
    littlefs = os.path.join(build_dir, "littlefs.bin")
    
    os.makedirs("Binaries", exist_ok=True)
    output_bin = os.path.join("Binaries", "BIM.bin")

    if not os.path.exists(firmware):
        print("WARNING: firmware.bin not found!")
        return

    if not os.path.exists(littlefs):
        print("WARNING: littlefs.bin not found! Run 'Build Filesystem Image' first.")
        return

    fs_offset = 0x200000

    with open(firmware, "rb") as f_fw:
        fw_data = f_fw.read()

    if len(fw_data) > fs_offset:
        print(f"ERROR: firmware.bin ({len(fw_data)} bytes) overlaps LittleFS at 0x{fs_offset:X}!")
        return

    with open(littlefs, "rb") as f_fs:
        fs_data = f_fs.read()

    with open(output_bin, "wb") as f_out:
        f_out.write(fw_data)
        f_out.write(b"\xFF" * (fs_offset - len(fw_data)))
        f_out.write(fs_data)

    print(f"SUCCESS: Merged firmware saved to {output_bin} ({os.path.getsize(output_bin)} bytes)")

env.AddPostAction("$BUILD_DIR/${PROGNAME}.bin", merge_bin)
env.AddPostAction("$BUILD_DIR/littlefs.bin", merge_bin)

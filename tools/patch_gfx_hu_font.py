# PlatformIO pre-build helper: replace Adafruit GFX built-in 5x7 font with yoRadio HU font.
# This is needed because Adafruit_GFX includes glcdfont.c from its own library folder.
from pathlib import Path
from shutil import copyfile
Import("env")

project_dir = Path(env.subst("$PROJECT_DIR"))
env_name = env.subst("$PIOENV")
src = project_dir / "fonts" / "glcdfont_HU.c"

patched = False
# Normal destination for this environment
candidates = [project_dir / ".pio" / "libdeps" / env_name / "Adafruit GFX Library" / "glcdfont.c"]
# Also patch any existing libdeps copy, useful after env rename or a previous build
candidates += list((project_dir / ".pio" / "libdeps").glob("*/Adafruit GFX Library/glcdfont.c")) if (project_dir / ".pio" / "libdeps").exists() else []

if src.exists():
    for dst in dict.fromkeys(candidates):
        if dst.parent.exists():
            try:
                copyfile(src, dst)
                print(f"[HU FONT] patched: {dst}")
                patched = True
            except Exception as e:
                print(f"[HU FONT] patch failed for {dst}: {e}")

if not patched:
    print("[HU FONT] Adafruit GFX Library not found yet. If this is the first dependency install, run the same build once more.")
    print(f"[HU FONT] expected destination: {candidates[0]}")

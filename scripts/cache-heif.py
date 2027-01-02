#!/usr/bin/env python3
"""Prepare a portable PNG cache for a device-specific asset catalog on a Mac.

Run this once at build time. The helper only reads the app bundle. The
resulting directory can travel with the app to a Linux or macOS runner.
"""
import argparse
import hashlib
from pathlib import Path
import shlex
import subprocess
import tempfile


def prepare(vamp, catalogs, cache):
    count = 0
    with tempfile.TemporaryDirectory(dir=cache) as folder:
        temp = Path(folder)
        for catalog in catalogs:
            subprocess.run([vamp, "catalog-heif", catalog, temp], check=True)
        for source in sorted(temp.glob("*.heic")):
            # Only the file contents decide the name. An app can have
            # multiple catalogs with different images under the same name.
            key = hashlib.sha256(source.read_bytes()).hexdigest()
            if source.stem != key:
                raise ValueError("unexpected catalog image key")
            target = temp / (key + ".png")
            subprocess.run(
                ["/usr/bin/sips", "-s", "format", "png", source, "--out", target],
                check=True, stdout=subprocess.DEVNULL,
            )
            with target.open("rb") as png:
                if png.read(8) != b"\x89PNG\r\n\x1a\n":
                    raise ValueError("image conversion failed")
            target.replace(cache / target.name)
            count += 1
    return count


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path, help="simulator .app or Assets.car")
    parser.add_argument("--output", type=Path, required=True, help="separate cache directory")
    parser.add_argument("--vamp", type=Path, default=Path("build/vamp"))
    args = parser.parse_args()
    source = args.source.resolve()
    cache = args.output.resolve()
    if source.is_file():
        catalogs = [source]
    elif source.is_dir():
        catalogs = sorted(p for p in source.rglob("Assets.car") if p.is_file() and not p.is_symlink())
    else:
        parser.error("expected an app or a catalog")
    if not catalogs:
        parser.error("no asset catalogs found")
    if cache == source or source in cache.parents or any(p.suffix == ".app" for p in (cache, *cache.parents)):
        parser.error("put the cache outside the app")
    if not Path("/usr/bin/sips").is_file():
        parser.error("prepare the cache on a Mac with sips")
    cache.mkdir(mode=0o700, parents=True, exist_ok=True)
    try:
        count = prepare(args.vamp.resolve(), catalogs, cache)
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        parser.error(str(error))
    print(f"Prepared {count} HEIF images from {len(catalogs)} catalogs")
    print(f"export VAMP_HEIF_CACHE={shlex.quote(str(cache))}")


if __name__ == "__main__":
    main()

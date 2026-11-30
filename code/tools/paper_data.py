#!/usr/bin/env python3
"""Verify the paper's bundled data before an extraction or comparison run.

SPDX-License-Identifier: BSD-3-Clause
Copyright (c) 2026 Yipei Xu
"""

import argparse
import hashlib
import json
from pathlib import Path, PurePosixPath
import re


def sha256(path):
    with Path(path).open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def data_path(root, name):
    relative = PurePosixPath(name)
    if not name or relative.is_absolute() or any(p in {".", ".."} for p in name.split("/")):
        raise ValueError(f"invalid dataset-relative path: {name}")
    path = root
    for part in relative.parts:
        path = path / part
        if path.is_symlink():
            raise ValueError(f"dataset symlink is not accepted: {name}")
    if not path.is_file():
        raise ValueError(f"missing dataset file: {name}")
    return path


def verify_data(root):
    root = Path(root)
    if root.is_symlink() or not root.is_dir():
        raise ValueError("dataset root must be a real directory")
    manifest = json.loads(data_path(root, "manifest.json").read_text())
    if manifest.get("schema") != 1 or not isinstance(manifest.get("files"), dict):
        raise ValueError("unsupported paper dataset manifest")
    if not manifest["files"]:
        raise ValueError("paper dataset has no inputs")
    total = 0
    for name, entry in manifest["files"].items():
        path = data_path(root, name)
        expected = entry.get("sha256", "")
        size = entry.get("bytes")
        if not re.fullmatch(r"[0-9a-f]{64}", expected) or type(size) is not int or size < 0:
            raise ValueError(f"invalid dataset identity: {name}")
        if path.stat().st_size != size:
            raise ValueError(f"dataset size differs: {name}")
        if sha256(path) != expected:
            raise ValueError(f"dataset SHA-256 differs: {name}")
        total += size
    return {
        "verified_files": len(manifest["files"]),
        "verified_bytes": total,
        "manifest_sha256": sha256(root / "manifest.json"),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "root", type=Path, nargs="?", default=Path(__file__).resolve().parents[1] / "data/paper"
    )
    args = parser.parse_args()
    print(json.dumps(verify_data(args.root), indent=2))


if __name__ == "__main__":
    main()

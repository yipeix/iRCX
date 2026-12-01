#!/usr/bin/env python3
"""Build a source-and-data zip after checking every file, including untracked files."""
import argparse
import codecs
import hashlib
import json
import os
from pathlib import Path
import re
import stat
import zipfile

ROOT = Path(__file__).resolve().parents[1]
TEXT_SUFFIXES = {
    ".cc",
    ".cpp",
    ".c",
    ".h",
    ".hh",
    ".hpp",
    ".l",
    ".yy",
    ".py",
    ".sh",
    ".tcl",
    ".cmake",
    ".txt",
    ".md",
    ".json",
    ".csv",
    ".tex",
    ".bib",
    ".samples",
    ".captab",
    ".itf",
    ".map",
    ".lst",
    ".log",
    ".def",
    ".spef",
    ".lef",
    ".jsonl",
    ".cmd",
    ".template",
    ".sdc",
}
TEXT_NAMES = {
    "LICENSE",
    "NOTICE",
    ".gitignore",
    "Makefile",
    ".clang-format",
    "pyproject.toml",
    "CITATION.cff",
}
INTERFACES = {
    f"library_generation/solver_interface/{name}"
    for name in ("FDM2D.hpp", "FDMConductor.hpp", "FDMDielectricLayer.hpp")
}
FORBIDDEN_DIRS = {
    ".git",
    ".aws",
    ".codex",
    ".agents",
    "__pycache__",
    "node_modules",
    "build",
    ".build",
}
MAGICS = (
    b"\x7fELF",
    b"!<arch>\n",
    b"!<thin>\n",
    b"MZ",
    b"PK\x03\x04",
    b"\x1f\x8b",
    b"\xfd7zXZ",
    b"\xcf\xfa\xed\xfe",
    b"\xfe\xed\xfa\xcf",
    b"\xca\xfe\xba\xbe",
    b"\0asm",
)


def sha(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def scan_tree(root):
    """Return all regular text files or raise; never follow a symlink."""
    root = Path(root)
    if root.is_symlink() or not root.is_dir():
        raise ValueError("release root must be a real directory")
    files = []
    for directory, dirs, names in os.walk(root, followlinks=False):
        for name in dirs + names:
            path = Path(directory) / name
            rel = path.relative_to(root).as_posix()
            mode = path.lstat().st_mode
            if stat.S_ISLNK(mode):
                raise ValueError(f"symlink is not releasable: {rel}")
            if stat.S_ISDIR(mode):
                if name in FORBIDDEN_DIRS:
                    raise ValueError(f"private/generated directory: {rel}")
                continue
            if not stat.S_ISREG(mode):
                raise ValueError(f"not a regular file: {rel}")
            if name not in TEXT_NAMES and path.suffix.lower() not in TEXT_SUFFIXES:
                raise ValueError(f"file type outside source allowlist: {rel}")
            if ("fdm" in name.lower() or "hypre" in name.lower()) and rel not in INTERFACES:
                raise ValueError(f"private solver file: {rel}")
            is_code = path.suffix in {".cpp", ".cc", ".c", ".hpp", ".hh", ".h"}
            decoder = codecs.getincrementaldecoder("utf-8")()
            source_parts = []
            source_size = 0
            try:
                with path.open("rb") as stream:
                    first = True
                    for raw in iter(lambda: stream.read(1 << 20), b""):
                        if (first and raw.startswith(MAGICS)) or b"\0" in raw:
                            raise ValueError(f"compiled/archive content: {rel}")
                        first = False
                        decoded = decoder.decode(raw)
                        if is_code:
                            source_size += len(raw)
                            if source_size > 32 << 20:
                                raise ValueError(f"unexpectedly large implementation file: {rel}")
                            source_parts.append(decoded)
                    tail = decoder.decode(b"", final=True)
                    if is_code:
                        source_parts.append(tail)
            except UnicodeDecodeError as error:
                raise ValueError(f"not UTF-8 source: {rel}") from error
            if is_code:
                text = "".join(source_parts)
                if re.search(
                    r"FDM2D\s*::\s*(?:run|Implement)\s*\(|class\s+FDM2D\s*::\s*Implement", text
                ):
                    raise ValueError(f"solver implementation definition: {rel}")
            files.append(rel)
    return sorted(files)


def make_manifest(root):
    root = Path(root)
    files = {name: sha(root / name) for name in scan_tree(root) if name != "MANIFEST.json"}
    (root / "MANIFEST.json").write_text(
        json.dumps({"format": 1, "files": files}, indent=2, sort_keys=True) + "\n", encoding="utf-8"
    )
    return files


def verify_manifest(root):
    root = Path(root)
    names = set(scan_tree(root)) - {"MANIFEST.json"}
    recorded = json.loads((root / "MANIFEST.json").read_text(encoding="utf-8"))["files"]
    if names != set(recorded):
        raise ValueError(f"manifest inventory differs: {sorted(names ^ set(recorded))}")
    changed = [name for name in names if sha(root / name) != recorded[name]]
    if changed:
        raise ValueError(f"manifest hash mismatch: {sorted(changed)}")
    return len(names)


def archive(root, output):
    root, output = Path(root).resolve(), Path(output).resolve()
    if output.is_relative_to(root):
        raise ValueError("write the archive outside the source release directory")
    count = verify_manifest(root)
    if output.exists() or output.is_symlink():
        raise FileExistsError(output)
    recorded = json.loads((root / "MANIFEST.json").read_text())["files"]
    recorded["MANIFEST.json"] = sha(root / "MANIFEST.json")
    temporary = output.with_name(output.name + ".incomplete")
    # Bounded-memory writing also verifies the exact bytes put into the archive.
    with zipfile.ZipFile(
        temporary, "x", compression=zipfile.ZIP_DEFLATED, compresslevel=6
    ) as bundle:
        for name in sorted(recorded):
            entry = zipfile.ZipInfo("ircx-paper-code/" + name, (2026, 11, 21, 0, 0, 0))
            entry.compress_type = zipfile.ZIP_DEFLATED
            mode = 0o755 if name.endswith(".sh") else 0o644
            entry.external_attr = (stat.S_IFREG | mode) << 16
            digest = hashlib.sha256()
            with (root / name).open("rb") as source, bundle.open(
                entry, "w", force_zip64=True
            ) as target:
                for chunk in iter(lambda: source.read(1 << 20), b""):
                    target.write(chunk)
                    digest.update(chunk)
            if digest.hexdigest() != recorded[name]:
                raise ValueError(f"source changed during packaging: {name}")
    os.link(temporary, output)
    temporary.unlink()
    return count


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=["scan", "manifest", "verify", "zip"])
    parser.add_argument("--root", type=Path, default=ROOT)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    if args.action == "scan":
        print(f"Source/data scan: {len(scan_tree(args.root))} files")
    elif args.action == "manifest":
        print(f"Manifest: {len(make_manifest(args.root))} files")
    elif args.action == "verify":
        print(f"Manifest and disclosure scan passed: {verify_manifest(args.root)} files")
    else:
        if args.output is None:
            parser.error("zip requires --output")
        print(f"Archived {archive(args.root, args.output)} checked files: {args.output}")


if __name__ == "__main__":
    main()

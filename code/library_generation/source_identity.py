"""Content identities independent of installation paths and timestamps.

SPDX-License-Identifier: BSD-3-Clause
Copyright (c) 2026 Yipei Xu
"""

import hashlib
import json
from pathlib import Path


def source_identity(root, compiled_only=False):
    suffixes = {".cpp", ".cc", ".c", ".h", ".hh", ".hpp", ".l", ".yy"}
    if not compiled_only:
        suffixes.update({".py", ".sh"})
    files = {
        path.relative_to(root).as_posix(): hashlib.sha256(path.read_bytes()).hexdigest()
        for path in sorted(Path(root).rglob("*"))
        if path.is_file() and (path.name == "CMakeLists.txt" or path.suffix in suffixes)
    }
    digest = hashlib.sha256(json.dumps(files, sort_keys=True).encode()).hexdigest()
    return {"sha256": digest, "files": files}

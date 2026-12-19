from __future__ import annotations

import hashlib
import os
import sys
from pathlib import Path


def main() -> int:
    root = Path(__file__).resolve().parents[2]
    tools = Path(os.environ["REGISTRY_TOOLS"])
    sys.path.insert(0, str(tools))

    import build
    import check
    import registry

    result = check.check_plugin(
        root,
        expected_id="ll.demostration",
        label="ll.demostration",
        unreviewed_native=True,
    )
    for warning in result.warnings:
        print(f"warning: {warning}")
    for error in result.errors:
        print(f"error: {error}")

    manifest = result.manifest or {}
    version = manifest.get("version")
    if not isinstance(version, str) or not registry.PLAIN_VERSION_RE.fullmatch(version):
        result.error("plugin.json", f"version {version} must have three numeric parts")
    if result.errors:
        return 1

    output = Path(os.environ["OUT_DIR"])
    target = output / f"{manifest['id']}-{version}.wsplugin"
    build.pack(root, target)
    digest = hashlib.sha256(target.read_bytes()).hexdigest()
    display_name = build.pick(manifest["name"]).strip() or manifest["id"]

    values = {
        "id": manifest["id"],
        "version": version,
        "file": target.name,
        "sha256": digest,
        "name": " ".join(display_name.split()),
    }
    with open(os.environ["GITHUB_OUTPUT"], "a", encoding="utf-8", newline="\n") as stream:
        for key, value in values.items():
            stream.write(f"{key}={value}\n")

    print(f"packaged {target.name}: {target.stat().st_size} bytes, sha256 {digest}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

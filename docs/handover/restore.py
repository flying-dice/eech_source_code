"""Restore sealed EECH run folders to a new location using Python 3.11+."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import tempfile
import zipfile


def checked_path(root, relative):
    path = root / relative
    if not path.resolve().is_relative_to(root) or path == root:
        raise ValueError(relative)
    return path


def restore(archive, output, selection):
    expected = archive.with_name("verified.sha256").read_text().strip()
    with archive.open("rb") as stream:
        if hashlib.file_digest(stream, "sha256").hexdigest() != expected:
            raise ValueError("Archive checksum mismatch")
    with zipfile.ZipFile(archive) as saved:
        manifest = json.loads(saved.read("manifest.json"))
        if output is None:
            print("\n".join(sorted(manifest)))
            return
        output = output.resolve()
        if os.name == 'nt' and output.drive.endswith(':'):
            output = Path('\\\\?\\' + str(output))
        output.mkdir(parents=True, exist_ok=True)
        for name in selection or manifest:
            rows = manifest[name]
            destination = checked_path(output, name)
            if destination.exists():
                raise FileExistsError(destination)
            destination.parent.mkdir(parents=True, exist_ok=True)
            stage = Path(tempfile.mkdtemp(dir=destination.parent))
            try:
                for relative, digest, timestamp in rows:
                    path = checked_path(stage, relative)
                    if digest is None:
                        path.mkdir(parents=True, exist_ok=True)
                        continue
                    path.parent.mkdir(parents=True, exist_ok=True)
                    data = saved.read(digest)
                    if hashlib.sha256(data).hexdigest() != digest:
                        raise ValueError(relative)
                    with path.open("xb") as file:
                        file.write(data)
                    os.utime(path, ns=(timestamp, timestamp))
                for relative, digest, timestamp in reversed(rows):
                    if digest is None:
                        os.utime(checked_path(stage, relative), ns=(timestamp, timestamp))
                stage.rename(destination)
            finally:
                if stage.exists():
                    shutil.rmtree(stage)
            print("Restored", name)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, help="Fresh destination. Omit to list runs.")
    parser.add_argument("runs", nargs="*", help="Exact run paths. Defaults to all.")
    args = parser.parse_args()
    restore(Path(__file__).with_name("historical-runs.zip"), args.output, args.runs)

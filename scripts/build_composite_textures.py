#!/usr/bin/env python3
"""Build Doom composite wall textures from decompiled TEXTURE1/TEXTURE2 files.

Reads the decompiled Freedoom texture definitions (the readable ``WallTexture``
format), resolves every referenced patch to a PNG, composites the patches onto
a transparent canvas and writes the result to
``assets/textures/freedoom/composites``.

Requirements:
    Python 3.8+ and Pillow (``python3 -m pip install pillow``).

Usage:
    python3 scripts/build_composite_textures.py
    python3 scripts/build_composite_textures.py --list
    python3 scripts/build_composite_textures.py --only FREEDOOM2
"""

from __future__ import annotations

import argparse
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path

try:
    from PIL import Image
except ImportError:  # pragma: no cover - handled for a friendly message
    sys.exit(
        "Pillow is required: install it with 'python3 -m pip install pillow'"
    )


REPO_ROOT = Path(__file__).resolve().parent.parent
TEXTURE_DIR = REPO_ROOT / "assets" / "textures" / "freedoom"
PATCH_DIR = TEXTURE_DIR / "patches"
OUTPUT_DIR = TEXTURE_DIR / "composites"

# Processed in order: later definitions override earlier ones with the same name
# (Freedoom 2 is the final/last game, so its definitions win).
TEXTURE_FILES = [
    ("freedoom1", TEXTURE_DIR / "freedoom1.textures.1"),
    ("freedoom1", TEXTURE_DIR / "freedoom1.textures.2"),
    ("freedoom2", TEXTURE_DIR / "freedoom2.textures.1"),
]

WALL_TEXTURE_RE = re.compile(
    r'^WallTexture\s+"?(?P<name>[^",\s]+)"?\s*,\s*(?P<width>-?\d+)\s*,\s*(?P<height>-?\d+)',
    re.IGNORECASE,
)
PATCH_RE = re.compile(
    r'^Patch\s+"?(?P<name>[^",\s]+)"?\s*,\s*(?P<x>-?\d+)\s*,\s*(?P<y>-?\d+)',
    re.IGNORECASE,
)
NULL_TEXTURE_RE = re.compile(r"^NullTexture\b", re.IGNORECASE)


@dataclass
class CompositeTexture:
    name: str
    width: int
    height: int
    patches: list[tuple[str, int, int]] = field(default_factory=list)
    null_texture: bool = False
    source: str = ""


def parse_texture_file(path: Path, source: str) -> list[CompositeTexture]:
    """Parse one decompiled texture definition file."""
    textures: list[CompositeTexture] = []
    current: CompositeTexture | None = None

    for raw_line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        line = raw_line.strip()
        if not line or line.startswith("//"):
            continue

        if current is None:
            match = WALL_TEXTURE_RE.match(line)
            if match:
                current = CompositeTexture(
                    name=match.group("name"),
                    width=int(match.group("width")),
                    height=int(match.group("height")),
                    source=source,
                )
            continue

        if line == "}":
            textures.append(current)
            current = None
            continue

        if NULL_TEXTURE_RE.match(line):
            current.null_texture = True
            continue

        match = PATCH_RE.match(line)
        if match:
            current.patches.append(
                (match.group("name"), int(match.group("x")), int(match.group("y")))
            )

    if current is not None:
        raise ValueError(f"{path}: unterminated texture definition for {current.name!r}")

    return textures


def index_patches(root: Path) -> dict[str, Path]:
    """Index patch PNGs by lowercase stem.

    The first file found wins; patches live in a flat directory in practice.
    """
    index: dict[str, Path] = {}
    for path in sorted(root.rglob("*.png")):
        index.setdefault(path.stem.lower(), path)
    return index


def load_patch(path: Path) -> Image.Image:
    """Load a patch as RGBA, applying palette transparency if present."""
    with Image.open(path) as image:
        return image.convert("RGBA")


def compose_texture(
    texture: CompositeTexture, patch_index: dict[str, Path]
) -> tuple[Image.Image | None, list[str]]:
    """Render a composite texture.

    Returns the image (or ``None`` when nothing could be rendered) and a list of
    missing patch names.
    """
    canvas = Image.new("RGBA", (texture.width, texture.height), (0, 0, 0, 0))
    missing: list[str] = []
    drawn = 0

    for patch_name, x, y in texture.patches:
        patch_path = patch_index.get(patch_name.lower())
        if patch_path is None:
            missing.append(patch_name)
            continue

        patch = load_patch(patch_path)
        # Crop the parts of the patch that fall outside the texture canvas.
        left = max(0, -x)
        top = max(0, -y)
        right = min(patch.width, texture.width - x)
        bottom = min(patch.height, texture.height - y)
        if right <= left or bottom <= top:
            continue

        if (left, top, right, bottom) != (0, 0, patch.width, patch.height):
            patch = patch.crop((left, top, right, bottom))

        dest_x = max(0, x)
        dest_y = max(0, y)
        canvas.alpha_composite(patch, dest=(dest_x, dest_y))
        drawn += 1

    if drawn == 0 and not texture.null_texture:
        return None, missing
    return canvas, missing


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Build Doom composite wall textures into PNG files."
    )
    parser.add_argument(
        "--list",
        action="store_true",
        help="only list the parsed composite textures, do not write files",
    )
    parser.add_argument(
        "--only",
        choices=["freedoom1", "freedoom2"],
        help="only process definitions from one game",
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=OUTPUT_DIR,
        help=f"output directory (default: {OUTPUT_DIR})",
    )
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)

    if not PATCH_DIR.is_dir():
        print(f"error: patch directory not found: {PATCH_DIR}", file=sys.stderr)
        return 1

    definitions: dict[str, CompositeTexture] = {}
    duplicates: dict[str, list[str]] = {}

    for source, path in TEXTURE_FILES:
        if args.only and source != args.only:
            continue
        if not path.is_file():
            print(f"warning: texture file not found: {path}", file=sys.stderr)
            continue

        parsed = parse_texture_file(path, source)
        print(f"parsed {len(parsed):4d} textures from {path.name} ({source})")
        for texture in parsed:
            key = texture.name.lower()
            if key in definitions:
                duplicates.setdefault(key, [definitions[key].source]).append(source)
            definitions[key] = texture

    if not definitions:
        print("error: no texture definitions found", file=sys.stderr)
        return 1

    if args.list:
        for texture in sorted(definitions.values(), key=lambda item: item.name.lower()):
            patch_names = ", ".join(name for name, _, _ in texture.patches) or "(none)"
            print(f"{texture.name:12s} {texture.width:4d}x{texture.height:<4d} [{patch_names}]")
        return 0

    patch_index = index_patches(PATCH_DIR)
    print(f"indexed {len(patch_index)} patch PNGs from {PATCH_DIR.relative_to(REPO_ROOT)}")

    args.output.mkdir(parents=True, exist_ok=True)

    built = 0
    skipped: list[tuple[CompositeTexture, list[str]]] = []

    for texture in sorted(definitions.values(), key=lambda item: item.name.lower()):
        image, missing = compose_texture(texture, patch_index)
        if image is None:
            skipped.append((texture, missing))
            continue

        # Lowercase names match the runtime TextureStore lookup (case-insensitive).
        output_path = args.output / f"{texture.name.lower()}.png"
        image.save(output_path)
        built += 1

    print(f"wrote {built} composite textures to {args.output.relative_to(REPO_ROOT)}")

    if skipped:
        print(f"skipped {len(skipped)} textures that could not be rendered:")
        for texture, missing in skipped[:20]:
            reason = f"missing patches: {', '.join(missing)}" if missing else "no patches"
            print(f"  {texture.name}: {reason}")
        if len(skipped) > 20:
            print(f"  ... and {len(skipped) - 20} more")

    if duplicates:
        print(f"{len(duplicates)} texture names were defined more than once (last definition used)")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())

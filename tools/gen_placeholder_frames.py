#!/usr/bin/env python3
"""
gen_placeholder_frames.py
=========================
Generates placeholder frame PNGs for every animation state referenced in
data/enemies/*.json and data/weapons/*.json.

Each PNG is 64x64 pixels: solid background color (derived from the entity id)
with the label "id/state" and the frame index printed using a built-in 3x5
pixel font — no external dependencies, pure Python 3 stdlib.

Usage:
    python tools/gen_placeholder_frames.py

Run from the project root. Safe to re-run — existing files are skipped.
"""

import os
import glob
import json
import struct
import zlib

# ---------------------------------------------------------------------------
# Minimal PNG writer (no Pillow / external libs)
# ---------------------------------------------------------------------------

def _make_png(width: int, height: int, pixels: list) -> bytes:
    """
    Return a valid PNG file as bytes.
    pixels: flat list of (r, g, b) tuples, row-major, length == width * height.
    """
    def _chunk(tag: bytes, data: bytes) -> bytes:
        c = struct.pack('>I', len(data)) + tag + data
        crc = zlib.crc32(tag + data) & 0xFFFF_FFFF
        return c + struct.pack('>I', crc)

    ihdr_data = struct.pack('>IIBBBBB', width, height, 8, 2, 0, 0, 0)  # RGB, 8-bit

    raw = bytearray()
    for y in range(height):
        raw.append(0)  # filter type: None
        for x in range(width):
            r, g, b = pixels[y * width + x]
            raw += bytes([r & 0xFF, g & 0xFF, b & 0xFF])

    compressed = zlib.compress(bytes(raw), level=9)

    return (
        b'\x89PNG\r\n\x1a\n'
        + _chunk(b'IHDR', ihdr_data)
        + _chunk(b'IDAT', compressed)
        + _chunk(b'IEND', b'')
    )


def write_png(path: str, width: int, height: int, pixels: list):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'wb') as f:
        f.write(_make_png(width, height, pixels))


# ---------------------------------------------------------------------------
# Tiny 3x5 pixel font (digits 0-9, slash, letters A-Z and a-z for labels)
# Each glyph is 5 rows of a 3-bit mask (MSB = leftmost pixel).
# ---------------------------------------------------------------------------

_FONT_3x5 = {
    '0': [0b111, 0b101, 0b101, 0b101, 0b111],
    '1': [0b010, 0b110, 0b010, 0b010, 0b111],
    '2': [0b111, 0b001, 0b111, 0b100, 0b111],
    '3': [0b111, 0b001, 0b111, 0b001, 0b111],
    '4': [0b101, 0b101, 0b111, 0b001, 0b001],
    '5': [0b111, 0b100, 0b111, 0b001, 0b111],
    '6': [0b111, 0b100, 0b111, 0b101, 0b111],
    '7': [0b111, 0b001, 0b001, 0b001, 0b001],
    '8': [0b111, 0b101, 0b111, 0b101, 0b111],
    '9': [0b111, 0b101, 0b111, 0b001, 0b111],
    '/': [0b001, 0b001, 0b010, 0b100, 0b100],
    '_': [0b000, 0b000, 0b000, 0b000, 0b111],
    '-': [0b000, 0b000, 0b111, 0b000, 0b000],
    ' ': [0b000, 0b000, 0b000, 0b000, 0b000],
    # Uppercase letters
    'A': [0b010, 0b101, 0b111, 0b101, 0b101],
    'B': [0b110, 0b101, 0b110, 0b101, 0b110],
    'C': [0b111, 0b100, 0b100, 0b100, 0b111],
    'D': [0b110, 0b101, 0b101, 0b101, 0b110],
    'E': [0b111, 0b100, 0b111, 0b100, 0b111],
    'F': [0b111, 0b100, 0b111, 0b100, 0b100],
    'G': [0b111, 0b100, 0b101, 0b101, 0b111],
    'H': [0b101, 0b101, 0b111, 0b101, 0b101],
    'I': [0b111, 0b010, 0b010, 0b010, 0b111],
    'J': [0b001, 0b001, 0b001, 0b101, 0b111],
    'K': [0b101, 0b101, 0b110, 0b101, 0b101],
    'L': [0b100, 0b100, 0b100, 0b100, 0b111],
    'M': [0b101, 0b111, 0b111, 0b101, 0b101],
    'N': [0b101, 0b111, 0b111, 0b111, 0b101],
    'O': [0b111, 0b101, 0b101, 0b101, 0b111],
    'P': [0b111, 0b101, 0b111, 0b100, 0b100],
    'Q': [0b111, 0b101, 0b101, 0b111, 0b001],
    'R': [0b110, 0b101, 0b110, 0b101, 0b101],
    'S': [0b111, 0b100, 0b111, 0b001, 0b111],
    'T': [0b111, 0b010, 0b010, 0b010, 0b010],
    'U': [0b101, 0b101, 0b101, 0b101, 0b111],
    'V': [0b101, 0b101, 0b101, 0b010, 0b010],
    'W': [0b101, 0b101, 0b111, 0b111, 0b101],
    'X': [0b101, 0b101, 0b010, 0b101, 0b101],
    'Y': [0b101, 0b101, 0b010, 0b010, 0b010],
    'Z': [0b111, 0b001, 0b010, 0b100, 0b111],
}

# Lowercase aliases — map to uppercase glyph
for _c in 'abcdefghijklmnopqrstuvwxyz':
    _FONT_3x5[_c] = _FONT_3x5[_c.upper()]


def _draw_char(pixels: list, width: int, x: int, y: int,
               char: str, color: tuple, scale: int = 2):
    """Draw one character into pixels at (x, y) using the built-in font."""
    glyph = _FONT_3x5.get(char, _FONT_3x5.get('?', [0b000] * 5))
    for row_idx, row_bits in enumerate(glyph):
        for col in range(3):
            if row_bits & (0b100 >> col):
                for sy in range(scale):
                    for sx in range(scale):
                        px = x + col * scale + sx
                        py = y + row_idx * scale + sy
                        if 0 <= px < width and 0 <= py < (len(pixels) // width):
                            pixels[py * width + px] = color


def _draw_text(pixels: list, width: int, x: int, y: int,
               text: str, color: tuple, scale: int = 2):
    """Draw a string left-to-right."""
    char_width = 3 * scale + scale  # glyph width + 1-pixel gap
    cx = x
    for ch in text:
        _draw_char(pixels, width, cx, y, ch, color, scale)
        cx += char_width


# ---------------------------------------------------------------------------
# Color helpers
# ---------------------------------------------------------------------------

def _bg_color(entity_id: str) -> tuple:
    """
    Derive a distinct pastel background color from the entity id.
    Matches the C++ FallbackColor() hash logic closely enough
    (uses Python's built-in hash — order of magnitude similar).
    """
    h = hash(entity_id) & 0xFFFF_FFFF
    r = 120 + (h        & 0x7F)
    g = 120 + ((h >> 8) & 0x7F)
    b = 120 + ((h >> 16)& 0x7F)
    return (r, g, b)


def _frame_shade(base: tuple, frame_idx: int, total: int) -> tuple:
    """
    Vary each channel slightly per frame so adjacent frames are visually distinct
    even without readable text — useful when the PNG is drawn small.
    """
    if total <= 1:
        return base
    shift = int(30 * frame_idx / max(total - 1, 1)) - 15
    return tuple(max(60, min(255, c + shift)) for c in base)


# ---------------------------------------------------------------------------
# PNG generation logic
# ---------------------------------------------------------------------------

IMG_SIZE = 64  # pixels — matches PRD §9 base resolution


def make_frame(entity_id: str, state: str, frame_number: int, total_frames: int) -> list:
    """Return a flat pixel list for one placeholder frame."""
    base  = _bg_color(entity_id)
    bg    = _frame_shade(base, frame_number - 1, total_frames)
    black = (0, 0, 0)

    pixels = [bg] * (IMG_SIZE * IMG_SIZE)

    # Label: "id/state" — same string as the C++ fallback label for easy cross-referencing
    label = f"{entity_id}/{state}"
    _draw_text(pixels, IMG_SIZE, 2, 2, label, black, scale=2)

    # Frame number below the label
    frame_str = f"f{frame_number}"
    _draw_text(pixels, IMG_SIZE, 2, 18, frame_str, black, scale=2)

    return pixels


def process_def(json_path: str) -> tuple:
    """Parse one def JSON and generate any missing placeholder frames. Returns (created, skipped)."""
    with open(json_path, 'r') as f:
        data = json.load(f)

    entity_id  = data.get('id', os.path.splitext(os.path.basename(json_path))[0])
    animations = data.get('animations', {})
    created = 0
    skipped = 0

    for state, clip in animations.items():
        folder      = clip.get('folder', '')
        frame_count = clip.get('frameCount', 1)

        if not folder:
            print(f"  [WARN] {entity_id}/{state}: no 'folder' field, skipping")
            continue

        for n in range(1, frame_count + 1):
            frame_path = os.path.join(folder, f'frame_{n:04d}.png')
            if os.path.exists(frame_path):
                skipped += 1
                continue

            pixels = make_frame(entity_id, state, n, frame_count)
            write_png(frame_path, IMG_SIZE, IMG_SIZE, pixels)
            print(f"  [CREATE] {frame_path}")
            created += 1

    return created, skipped


# ---------------------------------------------------------------------------
# Entry point
# ---------------------------------------------------------------------------

def main():
    script_dir  = os.path.dirname(os.path.abspath(__file__))
    project_root = os.path.dirname(script_dir)

    patterns = [
        os.path.join(project_root, 'data', 'enemies', '*.json'),
        os.path.join(project_root, 'data', 'weapons', '*.json'),
    ]

    total_created = 0
    total_skipped = 0

    for pattern in patterns:
        for json_path in sorted(glob.glob(pattern)):
            print(f"\nProcessing: {os.path.relpath(json_path, project_root)}")
            c, s = process_def(json_path)
            total_created += c
            total_skipped += s

    print(f"\nDone. Created: {total_created}  Skipped (already exist): {total_skipped}")


if __name__ == '__main__':
    main()

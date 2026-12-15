#!/usr/bin/env python3
import struct
import sys
import zlib

W, H, S = 35, 45, 8
BODY = (1.0, 6.0, 34.0, 39.0, 6.0)
ARROW = ((17.5, 12.0), (27.0, 33.0), (17.5, 27.5), (8.0, 33.0))
ICONS = ((28209, (255, 111, 1)), (28210, (128, 128, 128)), (28211, (255, 255, 255)))


def in_body(x, y):
    x0, y0, x1, y1, r = BODY
    if not (x0 <= x <= x1 and y0 <= y <= y1):
        return False
    cx = min(max(x, x0 + r), x1 - r)
    cy = min(max(y, y0 + r), y1 - r)
    return (x - cx) ** 2 + (y - cy) ** 2 <= r * r


def in_arrow(x, y):
    inside = False
    n = len(ARROW)
    for i in range(n):
        ax, ay = ARROW[i]
        bx, by = ARROW[(i + 1) % n]
        if (ay > y) != (by > y) and x < ax + (y - ay) * (bx - ax) / (by - ay):
            inside = not inside
    return inside


def chunk(tag, data):
    return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data))


def icon(colour):
    rows = bytearray()
    for py in range(H):
        rows.append(0)
        for px in range(W):
            body = arrow = 0
            for sy in range(S):
                for sx in range(S):
                    x = px + (sx + 0.5) / S
                    y = py + (sy + 0.5) / S
                    if in_body(x, y):
                        body += 1
                        arrow += in_arrow(x, y)
            if body == 0:
                rows += bytes((255, 255, 255, 0))
                continue
            rows += bytes(c * (body - arrow) // body for c in colour)
            rows.append(255 * body // (S * S))
    head = struct.pack(">IIBBBBB", W, H, 8, 6, 0, 0, 0)
    return b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", head) + chunk(b"IDAT", zlib.compress(bytes(rows), 9)) + chunk(b"IEND", b"")


for number, colour in ICONS:
    open("%s/%d.png" % (sys.argv[1], number), "wb").write(icon(colour))

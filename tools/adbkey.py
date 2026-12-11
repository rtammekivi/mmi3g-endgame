#!/usr/bin/env python3
"""Keep the RSA-2048 key adblink logs in to the phone's adbd with, and write it for the firmware image.

usage: adbkey.py <key file> <outdir>
The key file (n and d in hex) is made on first use and kept: a new key makes the phone ask again.
<outdir>/adbkey is n, d and R^2 mod n, 256 bytes little-endian each; <outdir>/adbkey.pub is the key in adbd's
format (base64 of the 524-byte RSAPublicKey: words, n0inv, n, R^2, e) and a name.
"""
import base64
import math
import os
import secrets
import struct
import sys

E = 65537
SMALL = [p for p in range(3, 2000, 2) if all(p % q for q in range(3, int(p ** 0.5) + 1, 2))]


def probable_prime(n):
    if any(n % p == 0 for p in SMALL):
        return False
    d, s = n - 1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for _ in range(40):
        x = pow(secrets.randbelow(n - 3) + 2, d, n)
        if x in (1, n - 1):
            continue
        for _ in range(s - 1):
            x = pow(x, 2, n)
            if x == n - 1:
                break
        else:
            return False
    return True


def prime(bits):
    while True:
        p = secrets.randbits(bits) | 3 << (bits - 2) | 1
        if p % E != 1 and probable_prime(p):
            return p


def generate():
    while True:
        p, q = prime(1024), prime(1024)
        n = p * q
        if p != q and n.bit_length() == 2048:
            lam = (p - 1) * (q - 1) // math.gcd(p - 1, q - 1)
            return n, pow(E, -1, lam)


def main():
    keyfile, out = sys.argv[1], sys.argv[2]
    if not os.path.exists(keyfile):
        n, d = generate()
        os.makedirs(os.path.dirname(keyfile) or ".", exist_ok=True)
        fd = os.open(keyfile, os.O_WRONLY | os.O_CREAT | os.O_EXCL, 0o600)
        with os.fdopen(fd, "w") as f:
            f.write(f"{n:x}\n{d:x}\n")
    with open(keyfile) as f:
        n, d = (int(line, 16) for line in f.read().split())
    m = secrets.randbelow(n)
    assert pow(pow(m, d, n), E, n) == m, "key does not round-trip"
    rr = pow(2, 4096, n)
    with open(os.path.join(out, "adbkey"), "wb") as f:
        f.write(n.to_bytes(256, "little") + d.to_bytes(256, "little") + rr.to_bytes(256, "little"))
    n0inv = (-pow(n, -1, 1 << 32)) % (1 << 32)
    blob = struct.pack("<II", 64, n0inv) + n.to_bytes(256, "little") + rr.to_bytes(256, "little") + struct.pack("<I", E)
    with open(os.path.join(out, "adbkey.pub"), "w") as f:
        f.write(base64.b64encode(blob).decode() + " mmi3g@adblink\n")


main()

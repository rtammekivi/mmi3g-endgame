#!/usr/bin/env python3
"""Extract the head unit certificate and key from aasdk's Cryptor.cpp into a C file."""
import re
import sys

src = open(sys.argv[1]).read()


def literal(name):
    m = re.search(name + r'\s*=\s*"(.*?)";', src, re.S)
    if not m:
        sys.exit(f"{name} not found")
    return m.group(1).replace("\\\n", "").replace("\\n", "\n")


cert, key = literal("Cryptor::cCertificate"), literal("Cryptor::cPrivateKey")
assert "BEGIN CERTIFICATE" in cert and "PRIVATE KEY" in key


def c(s):
    return "\n".join('\t"' + line + '\\n"' for line in s.strip("\n").split("\n"))


with open(sys.argv[2], "w") as f:
    f.write(f"const char aa_hu_cert[] =\n{c(cert)};\n\nconst char aa_hu_key[] =\n{c(key)};\n")

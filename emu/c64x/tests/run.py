#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""Runs the C64x core's tests: run.py BUILD_DIR [test...]. The image is $ELF, never a file of the repository."""
import importlib
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TESTS = ["decode", "translate", "manual", "semantics", "functions", "sbc", "aac", "h264", "speed", "boot", "audio", "play", "skip", "stall", "feed", "video"]


def main():
    build = os.path.abspath(sys.argv[1])
    chosen = sys.argv[2:] or TESTS
    elf = os.environ.get("ELF")
    failures = 0
    sys.path.insert(0, HERE)
    for name in chosen:
        if name == "decode":
            failures += subprocess.run([sys.executable, os.path.join(HERE, "decode_check.py"),
                                        os.path.join(build, "decode_check"), elf]).returncode
            continue
        failures += importlib.import_module("test_" + name).run(build, elf)
        sys.stdout.flush()
    print("FAILED" if failures else "all passed")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())

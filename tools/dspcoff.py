#!/usr/bin/env python3
import sys

import ticoff

RELOCS = {"abs32": "R_C6000_ABS32", "pcr21": "R_C6000_PCR_S21", "low16": "R_C6000_ABS_L16", "high16": "R_C6000_ABS_H16",
          "near8": "R_C6000_SBR_U15_B", "near16": "R_C6000_SBR_U15_H", "near32": "R_C6000_SBR_U15_W"}


def main():
    layout, source, path, folder = sys.argv[1:]
    listed = {section: (address, size) for address, size, name, section, _ in ticoff.functions(layout) if name == source}
    sections = {s.name: s for s in ticoff.read(path)}
    anchor = next((name for name in listed if name.startswith(".text=")), None)
    for name, (address, size) in listed.items():
        if name not in sections:
            raise SystemExit("%s: no section %s, only %s" % (source, name, " ".join(sections)))
        blob, relocs = sections[name].data, sections[name].relocs
        if blob is None:
            blob = bytes(sections[name].size)
        if size > len(blob) or any(blob[size:]):
            raise SystemExit("%s: %s has %x bytes, the layout %x" % (source, name, len(blob), size))
        fixes = {r.offset: r for r in relocs}
        unit = ticoff.unit_name(source, name)
        lines = [unit + ":"]
        marks = {}
        if (source, name) in ticoff.changed(layout):
            for at, label in sections[name].globals:
                marks.setdefault(at, []).extend(["\t.global " + label, label + ":"])
        whole = size & ~3
        placed = ticoff.moved(sections[name]._replace(data=blob), whole, address)
        for at in range(0, whole, 4):
            lines += marks.pop(at, [])
            word = placed[at // 4]
            if at in fixes:
                fix = fixes.pop(at)
                if fix.section == ".text" and anchor:
                    home = next((n for n in listed if n.startswith(".text=") and 0 <= fix.addend - sections[n].start < len(sections[n].data)), anchor)
                    fix = fix._replace(section=home, addend=fix.addend - sections[home].start)
                if fix.section and fix.section not in listed and not fix.section.startswith(".text:"):
                    raise SystemExit("%s: %s uses %s, which has no address in %s" % (source, name, fix.section, layout))
                target = ticoff.unit_name(source, fix.section) if fix.section else fix.symbol[1:]
                lines.append("\t.reloc ., %s, %s + %#x" % (RELOCS[fix.kind], target, fix.addend & 0xffffffff))
                word = 0 if fix.kind == "abs32" else word
            lines.append("\t.word 0x%08x" % word)
        lines += ["\t.byte 0x%02x" % b for b in blob[whole:size]]
        if fixes or marks:
            raise SystemExit("%s: %s: relocations or symbols past the end or unaligned" % (source, name))
        open("%s/%s.s" % (folder, unit), "w").write("\n".join(lines) + "\n")


main()

#!/usr/bin/env python3
import contextlib
import glob
import io
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
FW = "firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root/usr/apps/MMI3GApplication"

TARGET_CPPS = {
    "CBrowserFSM.cpp",
    "CCallListFSM.cpp",
    "CFSMMainPhoneFSM.cpp",
    "CPhonebookDownloadCtrlFSM.cpp",
    "CSmsGenOAIfFSM.cpp",
    "CSmsPcGenFSM.cpp",
    "CSmsPresCntrlFSM.cpp",
    "CSuppServicesFSM.cpp",
    "CTelephonyFSM.cpp",
}

HEADER = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
#define S(x) ((const char *)(x))
"""


def load_fw_segs():
    fw = open(FW, "rb").read()
    e_phoff, = struct.unpack_from("<I", fw, 28)
    e_phentsize, e_phnum = struct.unpack_from("<HH", fw, 42)
    segs = []
    for i in range(e_phnum):
        p_type, p_off, p_vaddr, p_paddr, p_filesz, p_memsz, p_flags, p_align = struct.unpack_from(
            "<8I", fw, e_phoff + i * e_phentsize
        )
        if p_type == 1:
            segs.append((p_vaddr, p_off, p_filesz))
    return fw, segs


def read_cstr(fw, segs, va):
    for v, o, sz in segs:
        if v <= va < v + sz:
            off = o + (va - v)
            end = fw.find(b"\x00", off, min(len(fw), off + 160))
            if end > off:
                s = fw[off:end]
                if all(32 <= b < 127 for b in s):
                    return s.decode("ascii")
    return None


def parse_insns(path):
    t = open(path).read()
    if "@function" not in t:
        return None
    ins = []
    for m in re.finditer(r"\.short 0x[0-9a-f]+\t! ([0-9a-f]{8}) (.*)", t):
        pc = int(m.group(1), 16)
        raw = m.group(2).strip()
        h = None
        cm = re.search(r"! ([0-9a-f]+)$", raw)
        if cm:
            h = int(cm.group(1), 16)
            asm = raw[: cm.start()].strip()
        else:
            asm = raw
        ins.append((pc, asm, h))
    return ins, t


def parse_trigger(addr, ins):
    idx_ctor = None
    idx_assert = None
    idx_err = None
    idx_fmt_dtor = None
    idx_isen = None
    idx_dtor = None

    regs = {"r4": ("arg", 0), "r5": ("arg", 1), "r6": ("arg", 2), "r7": ("arg", 3), "r15": ("sp", 0)}
    this_reg = None
    sub_reg = None
    sub_off = 0
    arg_regs = {}
    tr_addr = None
    fmt_enter = None
    trig_name = None
    state_off = None
    undef_state = None
    line1 = None
    file_str = None
    fmt_err = None
    cls_name = None
    err_name = None
    line2 = None
    names_addr = None
    fmt_notproc = None
    inact_off = None
    info_reg = None
    inact_branch_regs = None

    def eval_reg(r):
        return regs.get(r)

    def step_basic(asm, h):
        nonlocal this_reg, sub_reg, sub_off
        if asm.startswith("mov.l ") and ",@" not in asm and "@-" not in asm and "@r15+" not in asm:
            lhs, dst = asm[6:].rsplit(",", 1)
            if h is not None:
                regs[dst] = ("imm", h)
            elif lhs.startswith("@(") and ",r" in lhs:
                inner = lhs[2:-1]
                p1, p2 = inner.split(",")
                if p1 == "r0":
                    rv = regs.get("r0")
                    bv = regs.get(p2)
                    if rv and rv[0] == "imm" and bv and bv[0] == "this":
                        regs[dst] = ("mem_this", bv[1] + rv[1])
                    else:
                        regs[dst] = ("load_idx", bv, rv)
                else:
                    d = int(p1)
                    bv = regs.get(p2)
                    if bv and bv[0] == "this":
                        regs[dst] = ("mem_this", bv[1] + d)
                    elif bv and bv[0] == "vptr":
                        regs[dst] = ("vslot", bv[1], bv[2] + d)
                    elif bv and bv[0] == "fp":
                        regs[dst] = ("mem_fp", bv[1] + d)
                    else:
                        regs[dst] = ("mem", bv, d)
            elif lhs.startswith("@"):
                src = lhs[1:]
                bv = regs.get(src)
                if bv and bv[0] == "mem_this":
                    regs[dst] = ("vptr", bv[1], 0)
                else:
                    regs[dst] = ("deref", bv)
            else:
                regs.pop(dst, None)
        elif asm.startswith("mov.w ") and h is not None:
            lhs, dst = asm[6:].rsplit(",", 1)
            regs[dst] = ("imm", h)
        elif asm.startswith("mov #"):
            m = re.match(r"mov #(-?\d+),(r\d+)", asm)
            if m:
                regs[m.group(2)] = ("imm", int(m.group(1)))
        elif asm.startswith("mov "):
            m = re.match(r"mov (r\d+),(r\d+)", asm)
            if m:
                src, dst = m.group(1), m.group(2)
                if src in regs:
                    regs[dst] = regs[src]
                    if regs[src] == ("arg", 0) and dst in ("r8", "r9", "r10", "r11", "r12", "r13"):
                        this_reg = dst
                        regs[dst] = ("this", 0)
                    elif regs[src][0] == "arg" and regs[src][1] >= 1 and dst in ("r8", "r9", "r10", "r11", "r12", "r13"):
                        arg_regs[dst] = regs[src][1]
                    elif dst == "r14" and src == "r15":
                        regs["r14"] = ("fp", 0)
                else:
                    regs.pop(dst, None)
        elif asm.startswith("add #"):
            m = re.match(r"add #(-?\d+),(r\d+)", asm)
            if m:
                val, dst = int(m.group(1)), m.group(2)
                cur = regs.get(dst)
                if cur and cur[0] == "this":
                    regs[dst] = ("this", cur[1] + val)
                    if dst in ("r8", "r9", "r10", "r11", "r12", "r13") and cur[1] == 0:
                        sub_reg = dst
                        sub_off = val
                elif cur and cur[0] == "vptr":
                    regs[dst] = ("vptr", cur[1], cur[2] + val)
                elif cur and cur[0] == "fp":
                    regs[dst] = ("fp", cur[1] + val)
                elif cur and cur[0] == "imm":
                    regs[dst] = ("imm", cur[1] + val)
        elif asm.startswith("add r"):
            m = re.match(r"add (r\d+),(r\d+)", asm)
            if m:
                s, d = m.group(1), m.group(2)
                sv, dv = regs.get(s), regs.get(d)
                if sv and dv:
                    if dv[0] == "fp" and sv[0] == "imm":
                        regs[d] = ("fp", dv[1] + sv[1])
                    elif sv[0] == "fp" and dv[0] == "imm":
                        regs[d] = ("fp", sv[1] + dv[1])
                    elif dv[0] == "this" and sv[0] == "imm":
                        regs[d] = ("this", dv[1] + sv[1])
                    elif sv[0] == "this" and dv[0] == "imm":
                        regs[d] = ("this", sv[1] + dv[1])

    call_targets = {}
    i = 0
    while i < len(ins):
        pc, asm, h = ins[i]
        if asm.startswith("jsr @"):
            treg = asm[5:]
            tv = regs.get(treg)
            if i + 1 < len(ins):
                step_basic(ins[i + 1][1], ins[i + 1][2])
            if tv and tv[0] == "imm":
                callee = tv[1]
                call_targets[i] = callee
                if callee == 0x08079758 and idx_ctor is None:
                    idx_ctor = i
                    r5v = regs.get("r5")
                    if r5v and r5v[0] == "imm":
                        tr_addr = r5v[1]
                elif callee == 0x08079ddc and fmt_enter is None and idx_ctor is not None:
                    if regs.get("r5") and regs["r5"][0] == "imm":
                        fmt_enter = regs["r5"][1]
                    if regs.get("r6") and regs["r6"][0] == "imm":
                        trig_name = regs["r6"][1]
                    if treg in ("r8", "r9", "r10", "r11", "r12", "r13"):
                        info_reg = treg
                elif callee == 0x08084cfc and idx_assert is None:
                    idx_assert = i
                    if regs.get("r4") and regs["r4"][0] == "imm":
                        line1 = regs["r4"][1]
                    if regs.get("r5") and regs["r5"][0] == "imm":
                        file_str = regs["r5"][1]
                elif callee == 0x0806dd60 and fmt_err is None:
                    if regs.get("r5") and regs["r5"][0] == "imm":
                        fmt_err = regs["r5"][1]
                    if regs.get("r6") and regs["r6"][0] == "imm":
                        cls_name = regs["r6"][1]
                    if regs.get("r7") and regs["r7"][0] == "imm":
                        err_name = regs["r7"][1]
                elif callee == 0x0807eebc and idx_err is None:
                    idx_err = i
                    if regs.get("r4") and regs["r4"][0] == "imm":
                        line2 = regs["r4"][1]
                elif callee == 0x0806da00 and idx_fmt_dtor is None:
                    idx_fmt_dtor = i
                elif callee == 0x080796b0:
                    idx_isen = i
                elif callee == 0x0807970c:
                    idx_dtor = i
            i += 2
            continue
        if asm.startswith("bt.s ") and idx_assert is not None and idx_err is None and inact_branch_regs is None:
            inact_branch_regs = dict(regs)
            if i + 1 < len(ins):
                tmp_r = dict(regs)
                step_basic(ins[i + 1][1], ins[i + 1][2])
                inact_branch_regs = dict(regs)
                regs.clear()
                regs.update(tmp_r)
        if asm.startswith("cmp/eq #") and idx_ctor is not None and idx_assert is None:
            m = re.match(r"cmp/eq #(-?\d+),r0", asm)
            if m and regs.get("r0") and regs["r0"][0] == "mem_this":
                state_off = regs["r0"][1]
                undef_state = int(m.group(1))
        step_basic(asm, h)
        i += 1

    if not all([tr_addr, fmt_enter, trig_name, state_off is not None, undef_state is not None, line1, file_str, fmt_err, cls_name, err_name, line2, idx_fmt_dtor, idx_isen]):
        return None

    inact_off = state_off + 4

    for k in range(idx_isen + 2, idx_dtor or len(ins)):
        pc, asm, h = ins[k]
        if h is not None and asm.startswith("mov.l "):
            if asm.endswith(",r1") and h != 0x08079ddc and h != 0x0807970c and names_addr is None:
                names_addr = h
            elif asm.endswith(",r5") and fmt_notproc is None:
                fmt_notproc = h
    if not names_addr or not fmt_notproc:
        return None

    body_start = idx_fmt_dtor + 2
    while body_start < idx_isen and ins[body_start][1].startswith(("bra ", "nop")):
        body_start += 1

    body_ins = ins[body_start:idx_isen]
    has_jsr = any(a.startswith("jsr ") for _, a, _ in body_ins)

    n_args = max(arg_regs.values()) if arg_regs else 0
    for pc, asm, h in ins[:idx_isen]:
        m = re.search(r"@\((\d+),r14\)", asm)
        if m and int(m.group(1)) >= 0x104:
            return None

    if not has_jsr:
        return {
            "addr": addr, "n_args": n_args, "tr": tr_addr, "fmt_enter": fmt_enter, "trig_name": trig_name,
            "state_off": state_off, "undef_state": undef_state, "line1": line1, "file_str": file_str,
            "fmt_err": fmt_err, "cls_name": cls_name, "err_name": err_name, "line2": line2,
            "names": names_addr, "fmt_notproc": fmt_notproc, "arms": [], "is_in_state": None,
            "sub_off": sub_off, "has_sub": sub_reg is not None,
        }

    pc_to_idx = {pc: idx for idx, (pc, _, _) in enumerate(ins)}

    bregs = {}
    if inact_branch_regs:
        for r in ("r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7"):
            if r in inact_branch_regs and inact_branch_regs[r][0] == "imm":
                bregs[r] = inact_branch_regs[r]
    if this_reg:
        bregs[this_reg] = ("this", 0)
    if sub_reg:
        bregs[sub_reg] = ("this", sub_off)
    if info_reg:
        bregs[info_reg] = ("imm", 0x08079ddc)
    for r, ai in arg_regs.items():
        bregs[r] = ("arg", ai)
    bregs["r14"] = ("fp", 0)
    if "r1" not in bregs:
        bregs["r1"] = ("imm", 1)

    isen_start = idx_isen
    for back in range(1, 5):
        if idx_isen - back >= body_start and ins[idx_isen - back][2] == 0x080796b0:
            isen_start = idx_isen - back
            break
    end_pc = ins[isen_start][0]
    is_in_state_fn = None
    arms = []
    cur = body_start
    processed_reg = None

    def sim_one(asm, h, st, stack_vals, fp_vals):
        if asm.startswith("mov.l ") and ",@" in asm:
            src, dst = asm[6:].split(",", 1)
            sv = st.get(src)
            if dst == "@r15":
                stack_vals[0] = sv
            elif dst.startswith("@(") and dst.endswith(")"):
                inner = dst[2:-1]
                p1, p2 = inner.split(",")
                if p1 == "r0":
                    rv = st.get("r0")
                    bv = st.get(p2)
                    if rv and rv[0] == "imm" and bv and bv[0] == "this":
                        off = bv[1] + rv[1]
                        if off != inact_off:
                            return ("store_this", off, sv)
                else:
                    d = int(p1)
                    bv = st.get(p2)
                    if bv and bv[0] == "this":
                        off = bv[1] + d
                        if off != inact_off:
                            return ("store_this", off, sv)
                    elif bv and bv[0] == "fp":
                        fp_vals[bv[1] + d] = sv
            elif dst.startswith("@r"):
                bv = st.get(dst[1:])
                if bv and bv[0] == "fp":
                    fp_vals[bv[1]] = sv
                elif bv and bv[0] == "this":
                    if bv[1] != inact_off:
                        return ("store_this", bv[1], sv)
            return None
        if asm.startswith("mov.l ") and "@-" not in asm and "@r15+" not in asm:
            lhs, dst = asm[6:].rsplit(",", 1)
            if h is not None:
                st[dst] = ("imm", h)
            elif lhs.startswith("@("):
                inner = lhs[2:-1]
                p1, p2 = inner.split(",")
                if p1 == "r0":
                    rv = st.get("r0")
                    bv = st.get(p2)
                    if bv and bv[0] == "vptr" and rv and rv[0] == "imm":
                        st[dst] = ("vslot", bv[1], bv[2] + rv[1])
                    elif rv and rv[0] == "vptr" and bv and bv[0] == "imm":
                        st[dst] = ("vslot", rv[1], rv[2] + bv[1])
                    elif rv and rv[0] == "imm" and bv and bv[0] == "this":
                        st[dst] = ("mem_this", bv[1] + rv[1])
                    else:
                        st[dst] = ("load_idx", bv, rv)
                else:
                    d = int(p1)
                    bv = st.get(p2)
                    if bv and bv[0] == "this":
                        st[dst] = ("mem_this", bv[1] + d)
                    elif bv and bv[0] == "vptr":
                        st[dst] = ("vslot", bv[1], bv[2] + d)
                    elif bv and bv[0] == "fp":
                        st[dst] = fp_vals.get(bv[1] + d, ("mem_fp", bv[1] + d))
                    else:
                        st[dst] = ("mem", bv, d)
            elif lhs.startswith("@"):
                bv = st.get(lhs[1:])
                if bv and bv[0] == "mem_this":
                    st[dst] = ("vptr", bv[1], 0)
                else:
                    st[dst] = ("deref", bv)
            else:
                st.pop(dst, None)
        elif asm.startswith("mov.w ") and h is not None:
            _, dst = asm[6:].rsplit(",", 1)
            st[dst] = ("imm", h)
        elif asm.startswith("mov #"):
            m = re.match(r"mov #(-?\d+),(r\d+)", asm)
            if m:
                st[m.group(2)] = ("imm", int(m.group(1)))
        elif asm.startswith("mov "):
            m = re.match(r"mov (r\d+),(r\d+)", asm)
            if m:
                src, dst = m.group(1), m.group(2)
                if src in st:
                    st[dst] = st[src]
                else:
                    st.pop(dst, None)
        elif asm.startswith("add #"):
            m = re.match(r"add #(-?\d+),(r\d+)", asm)
            if m:
                val, dst = int(m.group(1)), m.group(2)
                curv = st.get(dst)
                if curv and curv[0] in ("this", "fp", "imm"):
                    st[dst] = (curv[0], curv[1] + val)
                elif curv and curv[0] == "vptr":
                    st[dst] = ("vptr", curv[1], curv[2] + val)
        elif asm.startswith("add r"):
            m = re.match(r"add (r\d+),(r\d+)", asm)
            if m:
                s, d = m.group(1), m.group(2)
                sv, dv = st.get(s), st.get(d)
                if sv and dv:
                    if dv[0] in ("fp", "this") and sv[0] == "imm":
                        st[d] = (dv[0], dv[1] + sv[1])
                    elif sv[0] in ("fp", "this") and dv[0] == "imm":
                        st[d] = (sv[0], sv[1] + dv[1])
        return None

    st = dict(bregs)
    stack_vals = {}
    fp_vals = {}
    while cur < isen_start:
        pc, asm, h = ins[cur]
        if cur == isen_start - 1 and asm.startswith("mov #0,"):
            break
        arm_state = None
        arm_fail_pc = None
        while cur < isen_start:
            pc, asm, h = ins[cur]
            if asm.startswith("jsr @"):
                treg = asm[5:]
                tv = st.get(treg)
                if cur + 1 < len(ins):
                    sim_one(ins[cur + 1][1], ins[cur + 1][2], st, stack_vals, fp_vals)
                if not tv or tv[0] != "imm":
                    return None
                if is_in_state_fn is None:
                    is_in_state_fn = tv[1]
                elif tv[1] != is_in_state_fn:
                    return None
                r5v = st.get("r5")
                if not r5v or r5v[0] != "imm":
                    return None
                arm_state = r5v[1]
                cur += 2
                if cur + 1 >= idx_isen or ins[cur][1] != "tst r0,r0":
                    return None
                cur += 1
                br = ins[cur][1]
                m = re.match(r"bt(\.s)? 0x([0-9a-f]+)", br)
                if not m:
                    return None
                arm_fail_pc = int(m.group(2), 16)
                is_delay = bool(m.group(1))
                cur += 1
                if is_delay:
                    sim_one(ins[cur][1], ins[cur][2], st, stack_vals, fp_vals)
                    cur += 1
                break
            sim_one(asm, h, st, stack_vals, fp_vals)
            cur += 1
        if arm_state is None or arm_fail_pc not in pc_to_idx:
            return None
        fail_idx = pc_to_idx[arm_fail_pc]
        arm_ops = []
        ast = dict(st)
        astack = {}
        afp = {}
        k = cur
        while k < fail_idx:
            pc, asm, h = ins[k]
            if asm.startswith("bra "):
                m = re.match(r"bra 0x([0-9a-f]+)", asm)
                if not m or int(m.group(1), 16) != end_pc:
                    return None
                if k + 1 < fail_idx:
                    ev = sim_one(ins[k + 1][1], ins[k + 1][2], ast, astack, afp)
                    if ev:
                        arm_ops.append(ev)
                k += 2
                break
            if asm.startswith("bt") or asm.startswith("bf"):
                return None
            if asm.startswith("jsr @"):
                treg = asm[5:]
                tv = ast.get(treg)
                if k + 1 < fail_idx:
                    ev = sim_one(ins[k + 1][1], ins[k + 1][2], ast, astack, afp)
                    if ev:
                        arm_ops.append(ev)
                if not tv:
                    return None
                if tv[0] == "imm":
                    callee = tv[1]
                    if callee == 0x08079ddc:
                        fmt = ast.get("r5")
                        a1 = ast.get("r6")
                        a2 = ast.get("r7")
                        a3 = astack.get(0)
                        if not (fmt and fmt[0] == "imm" and a1 and a1[0] == "imm" and a2 and a2[0] == "imm" and a3 and a3[0] == "imm"):
                            return None
                        arm_ops.append(("trace_trans", fmt[1], a1[1], a2[1], a3[1]))
                    else:
                        if ast.get("r4") != ("this", 0):
                            return None
                        r5v = ast.get("r5")
                        r6v = ast.get("r6")
                        r7v = ast.get("r7")
                        if r5v and r5v[0] == "imm" and r6v and r6v[0] == "imm" and r7v and r7v[0] == "imm":
                            arm_ops.append(("call3", callee, r5v[1], r6v[1], r7v[1]))
                        elif r5v and r5v[0] == "imm":
                            arm_ops.append(("call1", callee, r5v[1]))
                        else:
                            return None
                elif tv[0] == "vslot":
                    owner_off, voff = tv[1], tv[2]
                    if ast.get("r4") != ("mem_this", owner_off):
                        return None
                    vargs = []
                    for areg in ("r5", "r6", "r7"):
                        av = ast.get(areg)
                        if av is None:
                            break
                        if av[0] == "arg":
                            vargs.append(("arg", av[1]))
                        elif av[0] == "fp":
                            if av[1] in afp and afp[av[1]] and afp[av[1]][0] == "imm":
                                vargs.append(("cref_imm", afp[av[1]][1]))
                            else:
                                return None
                        elif av[0] == "imm":
                            break
                        else:
                            return None
                    arm_ops.append(("vcall", owner_off, voff, tuple(vargs)))
                else:
                    return None
                for cr in ("r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7"):
                    ast.pop(cr, None)
                astack.clear()
                k += 2
                continue
            ev = sim_one(asm, h, ast, astack, afp)
            if ev:
                arm_ops.append(ev)
            k += 1
        if not arm_ops:
            return None
        arms.append((arm_state, arm_ops))
        cur = fail_idx

    if not arms:
        return None
    return {
        "addr": addr, "n_args": n_args, "tr": tr_addr, "fmt_enter": fmt_enter, "trig_name": trig_name,
        "state_off": state_off, "undef_state": undef_state, "line1": line1, "file_str": file_str,
        "fmt_err": fmt_err, "cls_name": cls_name, "err_name": err_name, "line2": line2,
        "names": names_addr, "fmt_notproc": fmt_notproc, "arms": arms, "is_in_state": is_in_state_fn,
        "sub_off": sub_off, "has_sub": sub_reg is not None,
    }


def emit_trigger(info, sub_mode="auto"):
    a = info["addr"]
    lines = []
    lines.append(f'extern const CHBTraceInfo tr{a} __asm__("d_{info["tr"]:08x}");')
    lines.append(f'extern const char *const names{a}[] __asm__("d_{info["names"]:08x}");')
    lines.append(f"class F{a} {{")
    lines.append("public:")
    arg_decl = ", ".join(f"int a{i}" for i in range(1, info["n_args"] + 1))
    lines.append(f'    void trigger({arg_decl}) __asm__("FUN_{a}");')
    if info["is_in_state"]:
        lines.append(f'    int isInState(int s) __asm__("FUN_{info["is_in_state"]:08x}");')
    calls3 = set()
    calls1 = set()
    owner_offs = set()
    store_offs = set()
    for _, ops in info["arms"]:
        for op in ops:
            if op[0] == "call3":
                calls3.add(op[1])
            elif op[0] == "call1":
                calls1.add(op[1])
            elif op[0] == "vcall":
                owner_offs.add(op[1])
            elif op[0] == "store_this":
                store_offs.add(op[1])
    for c in sorted(calls3):
        lines.append(f'    void call3_{c:08x}(int p, int f, int t) __asm__("FUN_{c:08x}");')
    for c in sorted(calls1):
        lines.append(f'    void call1_{c:08x}(int s) __asm__("FUN_{c:08x}");')

    fields = {}
    for oo in owner_offs:
        fields[oo] = (f"char *m_owner_{oo}", 4)
    for so in store_offs:
        fields[so] = (f"int m_act_{so}", 4)

    use_fsm_sub = False
    if sub_mode == "sub252" and info["state_off"] == 276:
        use_fsm_sub = True
        sub_base = 252
        sub_pad = 24
    elif sub_mode == "sub" and info["has_sub"] and info["sub_off"] > 0:
        use_fsm_sub = True
        sub_base = info["sub_off"]
        sub_pad = info["state_off"] - sub_base
    elif sub_mode == "auto":
        if not info["has_sub"] and info["state_off"] == 276:
            use_fsm_sub = True
            sub_base = 252
            sub_pad = 24
        else:
            use_fsm_sub = False

    if use_fsm_sub:
        fields[sub_base] = (f"struct {{ char p[{sub_pad}]; int m_state; int m_inAction; }} m_sub", sub_pad + 8)
        st_expr = "m_sub.m_state"
        in_expr = "m_sub.m_inAction"
    else:
        fields[info["state_off"]] = ("int m_state", 4)
        fields[info["state_off"] + 4] = ("int m_inAction", 4)
        st_expr = "m_state"
        in_expr = "m_inAction"

    pos = 0
    pad_i = 0
    for off in sorted(fields):
        if off > pos:
            lines.append(f"    char m_pad{pad_i}[{off - pos}];")
            pad_i += 1
            pos = off
        decl, sz = fields[off]
        lines.append(f"    {decl};")
        pos = off + sz
    lines.append("};")

    lines.append(f"void F{a}::trigger({arg_decl})")
    lines.append("{")
    lines.append(f"    CHBTrace trace(&tr{a});")
    lines.append(f'    trace.info(S(0x{info["fmt_enter"]:x}), S(0x{info["trig_name"]:x}));')
    lines.append(f'    if ({st_expr} == {info["undef_state"]}) {{')
    lines.append(f'        hbAssertFailed({info["line1"]}, S(0x{info["file_str"]:x}));')
    lines.append(f"    }} else if ({in_expr}) {{")
    lines.append(f'        CHBFormatString msg(S(0x{info["fmt_err"]:x}), S(0x{info["cls_name"]:x}), S(0x{info["err_name"]:x}));')
    lines.append(f'        hbErrorMsg({info["line2"]}, S(0x{info["file_str"]:x}), msg.c_str());')
    lines.append("    } else {")
    lines.append("        bool done = false;")
    lines.append("        do {")
    lines.append(f"            {in_expr} = 1;")
    if not info["arms"]:
        lines.append("            if (trace.isEnabled(8))")
        lines.append(f'                trace.info(S(0x{info["fmt_notproc"]:x}), names{a}[{st_expr}]);')
    else:
        lines.append("            bool processed = true;")
        for idx, (snum, ops) in enumerate(info["arms"]):
            kw = "if" if idx == 0 else "} else if"
            lines.append(f"            {kw} (isInState({snum})) {{")
            for op in ops:
                if op[0] == "trace_trans":
                    _, fmt, s1, s2, s3 = op
                    lines.append(f"                trace.info(S(0x{fmt:x}), S(0x{s1:x}), S(0x{s2:x}), S(0x{s3:x}));")
                elif op[0] == "call3":
                    _, fn, p, f, t = op
                    lines.append(f"                call3_{fn:08x}({p}, {f}, {t});")
                elif op[0] == "call1":
                    _, fn, s = op
                    lines.append(f"                call1_{fn:08x}({s});")
                elif op[0] == "vcall":
                    _, oo, vo, vargs = op
                    ptypes = ["char *"]
                    pvals = [f"m_owner_{oo}"]
                    for va in vargs:
                        if va[0] == "arg":
                            ptypes.append("int")
                            pvals.append(f"a{va[1]}")
                        elif va[0] == "cref_imm":
                            ptypes.append("const int &")
                            pvals.append(str(va[1]))
                    lines.append(
                        f'                (*(void (**)({", ".join(ptypes)}))(*(char **)m_owner_{oo} + {vo}))({", ".join(pvals)});'
                    )
                elif op[0] == "store_this":
                    _, off, sv = op
                    val = sv[1] if (sv and sv[0] == "imm") else 0
                    lines.append(f"                m_act_{off} = {val};")
        lines.append("            } else {")
        lines.append("                processed = false;")
        lines.append("            }")
        lines.append("            if (trace.isEnabled(8) && !processed)")
        lines.append(f'                trace.info(S(0x{info["fmt_notproc"]:x}), names{a}[{st_expr}]);')
    lines.append(f"            {in_expr} = 0;")
    lines.append("            done = true;")
    lines.append("        } while (!done);")
    lines.append("    }")
    lines.append("}")
    return "\n".join(lines)


def clscheck_diff(path):
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(path, None, True)
    t = buf.getvalue()
    if "error:" in t:
        print(t[:3000])
        sys.exit(1)
    return set(re.findall(r"differs: (FUN_[0-9a-f]{8})", t))


def main():
    out = sys.argv[1]
    fw, segs = load_fw_segs()
    cands = {}
    unparsed = []
    for f in sorted(glob.glob(D + "FUN_*.S")):
        a = os.path.basename(f)[4:12]
        res = parse_insns(f)
        if not res:
            continue
        ins, text = res
        if "FUN_0807eebc" not in text or "FUN_08084cfc" not in text:
            continue
        cpp = None
        for m in re.finditer(r"\.(?:u)?a?long (?:0x([0-9a-f]+)|[ds]_([0-9a-f]{8}))\t", text):
            va = int(m.group(1) or m.group(2), 16)
            s = read_cstr(fw, segs, va)
            if s and s in TARGET_CPPS:
                cpp = s
                break
        if not cpp:
            continue
        info = parse_trigger(a, ins)
        if info:
            cands[a] = info
        else:
            unparsed.append((a, cpp, len(ins)))

    print(f"Parsed {len(cands)} of {len(cands) + len(unparsed)} triggers")
    good = {}
    rem = dict(cands)
    tmp = "out/to_try_fsm.cc"
    for mode in ("auto", "sub"):
        if not rem:
            break
        chunks = {a: emit_trigger(rem[a], mode) for a in sorted(rem)}
        open(tmp, "w").write(HEADER + "\n\n".join(chunks[a] for a in sorted(chunks)) + "\n")
        bad = clscheck_diff(tmp)
        for a in list(rem):
            if "FUN_" + a not in bad:
                good[a] = chunks[a]
                del rem[a]
        print(f"mode={mode}: matched total {len(good)}, remaining parsed {len(rem)}")

    open(out, "w").write(HEADER + "\n\n".join(good[a] for a in sorted(good)) + "\n")
    print("Matched:", len(good))
    print("Failed parsed:", " ".join(sorted(rem)))
    print("Unparsed:", len(unparsed), [(x[0], x[1], x[2]) for x in unparsed[:20]])


if __name__ == "__main__":
    main()

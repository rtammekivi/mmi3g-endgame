#!/usr/bin/env python3
"""IBM J9 2.3 jar2jxe (WEME 6.1, Windows CE ARM) run in a user-mode emulator: the exe and its two DLLs on
unicorn, COREDLL served here, guest paths \\in and \\out mapped to host directories."""
import argparse
import os
import re
import struct
import subprocess
import sys
import time

import pefile
from unicorn import Uc, UcError, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_INTR, UC_HOOK_MEM_INVALID
from unicorn.arm_const import *

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WEME = os.path.join(ROOT, ".cache/jxe2jar/jvms/weme_wm50_arm_ppro11_6.1.0.20060317_111429_wince_arm/bin")
COREDLL_DEF_URL = "https://raw.githubusercontent.com/mingw-w64/mingw-w64/e4396da3186a5c2703af5509025d807648a57c42/mingw-w64-crt/libce/coredll.def"
COREDLL_DEF = os.path.join(ROOT, ".cache/coredll.def")
MODULES = ["jar2jxe.exe", "j9vmall23.dll", "j9jar2jxe23.dll"]

STUBS = 0x0F000000
KDATA = 0xFFFFC000
PUSERKDATA = 0xFFFFC800
STACKS = 0x01000000
STACK_SIZE = 0x100000
HEAP = 0x30000000
HEAP_END = 0x70000000
CHUNK = 0x1000000
SVC = 0xEF000000
BX_LR = 0xE12FFF1E

NOOPS = {"commctrl#1", "GetStockObject", "LoadCursorW", "LoadImageW", "SetCursor", "SetFocus", "MoveWindow", "ShowWindow",
         "UpdateWindow", "DestroyWindow", "DestroyIcon", "MessageBeep", "TranslateMessage", "DispatchMessageW",
         "PostMessageW", "PostQuitMessage", "GetForegroundWindow", "DefWindowProcW", "CallWindowProcW", "GetClassInfoW",
         "WSAStartup", "WSACleanup"}
NATIVE = {
    "memmove": [0xE1A0C000, 0xE1510000, 0x3A000004, 0xE2522001, 0x24D13001, 0x24CC3001, 0x2AFFFFFB, 0xE12FFF1E, 0xE0811002, 0xE08CC002, 0xE2522001, 0x25713001, 0x256C3001, 0x2AFFFFFB, 0xE12FFF1E],
    "memset": [0xE1A0C000, 0xE2522001, 0x24CC1001, 0x2AFFFFFC, 0xE12FFF1E],
    "memcmp": [0xE2522001, 0x33A00000, 0x312FFF1E, 0xE4D03001, 0xE4D1C001, 0xE053300C, 0x0AFFFFF8, 0xE1A00003, 0xE12FFF1E],
    "strcmp": [0xE4D02001, 0xE4D13001, 0xE052C003, 0x1A000001, 0xE3520000, 0x1AFFFFF9, 0xE1A0000C, 0xE12FFF1E],
    "strncmp": [0xE52D4004, 0xE2522001, 0x33A00000, 0x3A000007, 0xE4D03001, 0xE4D14001, 0xE053C004, 0x11A0000C, 0x1A000002, 0xE3530000, 0x1AFFFFF5, 0xE3A00000, 0xE49D4004, 0xE12FFF1E],
    "strlen": [0xE1A01000, 0xE4D12001, 0xE3520000, 0x1AFFFFFC, 0xE0410000, 0xE2400001, 0xE12FFF1E],
    "nop": [BX_LR],
}
NATIVE_ALIAS = {"memcpy": "memmove", "InitializeCriticalSection": "nop", "DeleteCriticalSection": "nop",
                "EnterCriticalSection": "nop", "LeaveCriticalSection": "nop"}
NATIVES = STUBS + 0x80000
PATCHES = {0x10076244: "tty_write"}
INVALID_HANDLE = 0xFFFFFFFF
WAIT_TIMEOUT = 0x102
INFINITE = 0xFFFFFFFF


class Block(Exception):
    pass


class Exit(Exception):
    def __init__(self, code):
        self.code = code


def coredll_names():
    if not os.path.exists(COREDLL_DEF):
        os.makedirs(os.path.dirname(COREDLL_DEF), exist_ok=True)
        subprocess.run(["curl", "-sfL", "-o", COREDLL_DEF, COREDLL_DEF_URL], check=True)
    names = {}
    for line in open(COREDLL_DEF):
        m = re.match(r"\s*(\w+)\s+@(\d+)", line)
        if m:
            names.setdefault(int(m.group(2)), m.group(1))
    return names


class Thread:
    def __init__(self, tid, handle):
        self.tid = tid
        self.handle = handle
        self.ctx = None
        self.done = False
        self.code = 0x103
        self.waiting = None
        self.tls = 0


class Emu:
    def __init__(self, mounts, verbose=False):
        self.mounts = mounts
        self.verbose = verbose
        self.uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
        self.names = coredll_names()
        self.stubs = []
        self.modules = {}
        self.exports = {}
        self.heap = HEAP
        self.heap_mapped = HEAP
        self.blocks = {}
        self.handles = {}
        self.next_handle = 0x100
        self.threads = []
        self.nthreads = 0
        self.cur = None
        self.last_error = 0
        self.tls_next = 4
        self.stdout = []
        self.uc.mem_map(STUBS, 0x100000)
        self.uc.mem_map(KDATA, 0x1000)
        self.natives = {}
        a = NATIVES
        for k, code in NATIVE.items():
            self.uc.mem_write(a, struct.pack("<%dI" % len(code), *code))
            self.natives[k] = a
            a += 4 * len(code)
        self.uc.hook_add(UC_HOOK_INTR, self.on_svc)
        self.uc.hook_add(UC_HOOK_MEM_INVALID, self.on_fault)
        for m in MODULES:
            self.load(m)
        for m in MODULES:
            self.link(m)
        for addr, name in PATCHES.items():
            self.uc.mem_write(addr, struct.pack("<II", SVC | len(self.stubs), BX_LR))
            self.stubs.append(name)

    def r(self, reg):
        return self.uc.reg_read(reg)

    def u32(self, a):
        return struct.unpack("<I", self.uc.mem_read(a, 4))[0]

    def w32(self, a, v):
        self.uc.mem_write(a, struct.pack("<I", v & 0xFFFFFFFF))

    def cstr(self, a):
        out = bytearray()
        while a:
            b = bytes(self.uc.mem_read(a, 64))
            i = b.find(b"\0")
            if i >= 0:
                out += b[:i]
                break
            out += b
            a += 64
        return bytes(out)

    def wstr(self, a):
        out = bytearray()
        while a:
            b = bytes(self.uc.mem_read(a, 2))
            if b == b"\0\0":
                break
            out += b
            a += 2
        return out.decode("utf-16-le")

    def put_wstr(self, a, s):
        self.uc.mem_write(a, s.encode("utf-16-le") + b"\0\0")

    def load(self, name):
        pe = pefile.PE(os.path.join(WEME, name))
        base = pe.OPTIONAL_HEADER.ImageBase
        size = (pe.OPTIONAL_HEADER.SizeOfImage + 0xFFF) & ~0xFFF
        self.uc.mem_map(base, size)
        self.uc.mem_write(base, pe.header)
        for s in pe.sections:
            self.uc.mem_write(base + s.VirtualAddress, s.get_data()[:max(s.Misc_VirtualSize, s.SizeOfRawData)])
        self.modules[name.lower().rsplit(".", 1)[0]] = (pe, base)
        if hasattr(pe, "DIRECTORY_ENTRY_EXPORT"):
            for s in pe.DIRECTORY_ENTRY_EXPORT.symbols:
                if s.name:
                    self.exports[s.name.decode()] = base + s.address

    def stub(self, name):
        a = STUBS + len(self.stubs) * 8
        self.uc.mem_write(a, struct.pack("<II", SVC | len(self.stubs), BX_LR))
        self.stubs.append(name)
        return a

    def link(self, name):
        pe, base = self.modules[name.lower().rsplit(".", 1)[0]]
        for e in getattr(pe, "DIRECTORY_ENTRY_IMPORT", []):
            dll = e.dll.decode().lower().rsplit(".", 1)[0]
            for i in e.imports:
                if dll in self.modules:
                    target = self.exports[i.name.decode()]
                else:
                    fn = i.name.decode() if i.name else self.names.get(i.ordinal, "%s#%d" % (dll, i.ordinal))
                    native = NATIVE_ALIAS.get(fn, fn)
                    target = self.natives[native] if native in NATIVE else self.stub(fn)
                self.w32(i.address, target)

    def alloc(self, size, zero=True):
        size = max(16, (size + 15) & ~15)
        a = self.heap
        self.heap += size
        if self.heap > HEAP_END:
            raise MemoryError("guest heap exhausted")
        while self.heap > self.heap_mapped:
            self.uc.mem_map(self.heap_mapped, CHUNK)
            self.heap_mapped += CHUNK
        self.blocks[a] = size
        return a

    def handle(self, obj):
        h = self.next_handle
        self.next_handle += 4
        self.handles[h] = obj
        return h

    def host_path(self, p):
        p = p.replace("/", "\\")
        for g, h in self.mounts.items():
            if p.lower() == g.lower() or p.lower().startswith(g.lower() + "\\"):
                return os.path.join(h, *[x for x in p[len(g):].split("\\") if x])
        return None

    def args(self, n):
        regs = [self.r(UC_ARM_REG_R0), self.r(UC_ARM_REG_R1), self.r(UC_ARM_REG_R2), self.r(UC_ARM_REG_R3)]
        sp = self.r(UC_ARM_REG_SP)
        return regs + [self.u32(sp + 4 * i) for i in range(max(0, n - 4))]

    def on_svc(self, uc, intno, _):
        pc = self.r(UC_ARM_REG_PC)
        name = self.stubs[self.uc.mem_read(pc - 4, 3)[0] | self.uc.mem_read(pc - 3, 1)[0] << 8]
        fn = (lambda: 0) if name in NOOPS else getattr(self, "api_" + name, None)
        if fn is None:
            self.fatal("unimplemented import %s (called from %#x)" % (name, self.r(UC_ARM_REG_LR)))
            return
        try:
            ret = fn()
        except Block:
            uc.reg_write(UC_ARM_REG_PC, pc - 4)
            self.switch = True
            uc.emu_stop()
            return
        except Exit as e:
            self.exit_code = e.code
            uc.emu_stop()
            return
        if self.verbose:
            print("  %s -> %r" % (name, ret), file=sys.stderr)
        if isinstance(ret, tuple):
            uc.reg_write(UC_ARM_REG_R0, ret[0] & 0xFFFFFFFF)
            uc.reg_write(UC_ARM_REG_R1, ret[1] & 0xFFFFFFFF)
            if len(ret) > 2:
                uc.reg_write(UC_ARM_REG_R2, ret[2] & 0xFFFFFFFF)
                uc.reg_write(UC_ARM_REG_R3, ret[3] & 0xFFFFFFFF)
        elif ret is not None:
            uc.reg_write(UC_ARM_REG_R0, ret & 0xFFFFFFFF)

    def on_fault(self, uc, access, addr, size, value, _):
        self.fatal("memory fault at %#x (access %d, size %d) pc %#x lr %#x" % (addr, access, size, self.r(UC_ARM_REG_PC), self.r(UC_ARM_REG_LR)))
        return False

    def fatal(self, msg):
        self.error = msg
        self.uc.emu_stop()

    # threads

    def new_thread(self, start, arg, ret_to_exit=True):
        self.nthreads += 1
        t = Thread(0x1000 + 4 * self.nthreads, 0)
        t.handle = self.handle(t)
        stack = STACKS + self.nthreads * STACK_SIZE
        self.uc.mem_map(stack, STACK_SIZE)
        t.tls = self.alloc(64 * 4)
        saved = self.uc.context_save()
        self.uc.reg_write(UC_ARM_REG_SP, stack + STACK_SIZE - 64)
        self.uc.reg_write(UC_ARM_REG_R0, arg)
        self.uc.reg_write(UC_ARM_REG_LR, self.exit_stub)
        self.uc.reg_write(UC_ARM_REG_PC, start)
        t.ctx = self.uc.context_save()
        self.uc.context_restore(saved)
        self.threads.append(t)
        return t

    def activate(self, t):
        self.cur = t
        self.w32(PUSERKDATA, t.tls)
        self.w32(PUSERKDATA + 4 + 4, t.handle)
        self.w32(PUSERKDATA + 4 + 8, 0x42)
        self.uc.context_restore(t.ctx)

    def runnable(self, t):
        if t.done:
            return False
        if t.waiting is None:
            return True
        objs, deadline = t.waiting
        return any(self.signaled(o) for o in objs) or (deadline is not None and time.monotonic() >= deadline)

    def run(self):
        self.exit_code = None
        self.error = None
        while self.exit_code is None and self.error is None:
            ready = [t for t in self.threads if self.runnable(t)]
            if not ready:
                live = [t for t in self.threads if not t.done and not getattr(t, "gui", False)]
                if not live:
                    return 0
                timed = [t.waiting[1] for t in live if t.waiting[1] is not None]
                if not timed:
                    self.error = "deadlock: all threads wait forever"
                    break
                time.sleep(max(0, min(timed) - time.monotonic()))
                continue
            order = self.threads[self.threads.index(self.cur) + 1:] + self.threads if self.cur in self.threads else self.threads
            t = next(x for x in order if x in ready)
            self.activate(t)
            self.switch = False
            try:
                self.uc.emu_start(self.r(UC_ARM_REG_PC), 0xFFFFFFFF)
            except UcError as e:
                if self.error is None:
                    self.error = "%s at pc %#x lr %#x" % (e, self.r(UC_ARM_REG_PC), self.r(UC_ARM_REG_LR))
            if not t.done:
                t.ctx = self.uc.context_save()
        if self.error:
            raise RuntimeError(self.error)
        return self.exit_code

    def call_dll_entries(self):
        for name in MODULES[1:]:
            pe, base = self.modules[name.lower().rsplit(".", 1)[0]]
            t = self.new_thread(base + pe.OPTIONAL_HEADER.AddressOfEntryPoint, base)
            ctx = self.uc.context_save()
            self.uc.context_restore(t.ctx)
            self.uc.reg_write(UC_ARM_REG_R1, 1)
            self.uc.reg_write(UC_ARM_REG_R2, 0)
            t.ctx = self.uc.context_save()
            self.uc.context_restore(ctx)
            self.run()

    # wait objects

    def signaled(self, h):
        o = self.handles.get(h)
        if isinstance(o, Thread):
            return o.done
        if isinstance(o, dict) and o["kind"] == "event":
            return o["state"]
        if isinstance(o, dict) and o["kind"] == "sem":
            return o["count"] > 0
        if isinstance(o, dict) and o["kind"] == "mutex":
            return o["owner"] in (None, self.cur)
        return True

    def acquire(self, h):
        o = self.handles.get(h)
        if isinstance(o, dict):
            if o["kind"] == "event" and not o["manual"]:
                o["state"] = False
            elif o["kind"] == "sem":
                o["count"] -= 1
            elif o["kind"] == "mutex":
                o["owner"] = self.cur
                o["depth"] += 1

    def wait(self, handles, timeout, all_=False):
        if self.cur.waiting is not None:
            objs, deadline = self.cur.waiting
            self.cur.waiting = None
        else:
            deadline = None if timeout == INFINITE else time.monotonic() + timeout / 1000.0
        ok = all(self.signaled(h) for h in handles) if all_ else any(self.signaled(h) for h in handles)
        if ok:
            if all_:
                for h in handles:
                    self.acquire(h)
                return 0
            i = next(i for i, h in enumerate(handles) if self.signaled(h))
            self.acquire(handles[i])
            return i
        if timeout == 0 or (deadline is not None and time.monotonic() >= deadline):
            return WAIT_TIMEOUT
        self.cur.waiting = (handles, deadline)
        raise Block()

    # COREDLL: kernel

    def api_InitializeCriticalSection(self):
        pass

    api_DeleteCriticalSection = api_EnterCriticalSection = api_LeaveCriticalSection = api_InitializeCriticalSection

    def api_DisableThreadLibraryCalls(self):
        return 1

    def api_GetLastError(self):
        return self.last_error

    def api_SetLastError(self):
        self.last_error = self.r(UC_ARM_REG_R0)

    def api_CreateThread(self):
        _, _, start, arg, flags, idp = self.args(6)
        t = self.new_thread(start, arg)
        if flags & 4:
            t.waiting = ([], None)
            t.suspended = True
        if idp:
            self.w32(idp, t.tid)
        return t.handle

    def api_ResumeThread(self):
        t = self.handles.get(self.r(UC_ARM_REG_R0))
        if getattr(t, "suspended", False):
            t.suspended = False
            t.waiting = None
            return 1
        return 0

    def api_ExitThread(self):
        self.cur.done = True
        self.cur.code = self.r(UC_ARM_REG_R0)
        raise Block()

    def api_thread_return(self):
        self.cur.done = True
        self.cur.code = self.r(UC_ARM_REG_R0)
        raise Block()

    def api_GetExitCodeThread(self):
        t = self.handles.get(self.r(UC_ARM_REG_R0))
        self.w32(self.r(UC_ARM_REG_R1), t.code if isinstance(t, Thread) else 0)
        return 1

    def api_SetThreadPriority(self):
        return 1

    def api_GetThreadPriority(self):
        return 3

    def api_CeSetThreadPriority(self):
        return 1

    def api_CeGetThreadPriority(self):
        return 251

    def api_CeSetThreadQuantum(self):
        return 1

    def api_Sleep(self):
        ms = self.r(UC_ARM_REG_R0)
        if self.cur.waiting is not None:
            self.cur.waiting = None
            return None
        self.cur.waiting = ([], time.monotonic() + ms / 1000.0)
        raise Block()

    def api_CreateEventW(self):
        _, manual, initial, _ = self.args(4)
        return self.handle({"kind": "event", "manual": bool(manual), "state": bool(initial)})

    def api_EventModify(self):
        h, op = self.args(2)[:2]
        o = self.handles[h]
        o["state"] = op in (1, 3)
        if op == 1:
            for t in self.threads:
                if t.waiting and h in t.waiting[0]:
                    pass
        return 1

    def api_CreateSemaphoreW(self):
        _, initial, maximum, _ = self.args(4)
        return self.handle({"kind": "sem", "count": initial, "max": maximum})

    def api_ReleaseSemaphore(self):
        h, n, prev = self.args(3)[:3]
        o = self.handles[h]
        if prev:
            self.w32(prev, o["count"])
        o["count"] += n
        return 1

    def api_CreateMutexW(self):
        _, owned, _ = self.args(3)[:3]
        return self.handle({"kind": "mutex", "owner": self.cur if owned else None, "depth": 1 if owned else 0})

    def api_ReleaseMutex(self):
        o = self.handles[self.r(UC_ARM_REG_R0)]
        o["depth"] -= 1
        if o["depth"] <= 0:
            o["owner"], o["depth"] = None, 0
        return 1

    def api_WaitForSingleObject(self):
        h, timeout = self.args(2)[:2]
        return self.wait([h], timeout)

    def api_WaitForMultipleObjects(self):
        n, arr, all_, timeout = self.args(4)
        return self.wait([self.u32(arr + 4 * i) for i in range(n)], timeout, bool(all_))

    def api_CloseHandle(self):
        h = self.r(UC_ARM_REG_R0)
        o = self.handles.get(h)
        if isinstance(o, dict) and o.get("kind") == "file" and o["f"]:
            o["f"].close()
            o["f"] = None
        if not isinstance(o, Thread):
            self.handles.pop(h, None)
        return 1

    def api_TlsCall(self):
        op, slot = self.args(2)[:2]
        if op == 0:
            s = self.tls_next
            self.tls_next += 1
            return s
        return 1

    def api_TlsGetValue(self):
        return self.u32(self.cur.tls + 4 * self.r(UC_ARM_REG_R0))

    def api_TlsSetValue(self):
        slot, v = self.args(2)[:2]
        self.w32(self.cur.tls + 4 * slot, v)
        return 1

    def api_GetTickCount(self):
        return int(time.monotonic() * 1000)

    def api_QueryPerformanceFrequency(self):
        a = self.r(UC_ARM_REG_R0)
        self.uc.mem_write(a, struct.pack("<Q", 1000000))
        return 1

    def api_QueryPerformanceCounter(self):
        a = self.r(UC_ARM_REG_R0)
        self.uc.mem_write(a, struct.pack("<Q", int(time.monotonic() * 1e6)))
        return 1

    def systemtime(self, t):
        return struct.pack("<8H", t.tm_year, t.tm_mon, (t.tm_wday + 1) % 7, t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec, 0)

    def api_GetSystemTime(self):
        self.uc.mem_write(self.r(UC_ARM_REG_R0), self.systemtime(time.gmtime()))

    def api_GetLocalTime(self):
        self.uc.mem_write(self.r(UC_ARM_REG_R0), self.systemtime(time.localtime()))

    def api_SystemTimeToFileTime(self):
        st, ft = self.args(2)[:2]
        y, mo, _, d, h, mi, s, ms = struct.unpack("<8H", self.uc.mem_read(st, 16))
        import calendar
        secs = calendar.timegm((y, mo, d, h, mi, s, 0, 0, 0))
        self.uc.mem_write(ft, struct.pack("<Q", (secs + 11644473600) * 10000000 + ms * 10000))
        return 1

    def api_FileTimeToSystemTime(self):
        ft, st = self.args(2)[:2]
        v = struct.unpack("<Q", self.uc.mem_read(ft, 8))[0]
        secs = v // 10000000 - 11644473600
        self.uc.mem_write(st, self.systemtime(time.gmtime(secs)))
        return 1

    def api_GetTimeZoneInformation(self):
        self.uc.mem_write(self.r(UC_ARM_REG_R0), bytes(172))
        return 0

    def api_GetSystemInfo(self):
        a = self.r(UC_ARM_REG_R0)
        self.uc.mem_write(a, struct.pack("<HHIIIIIIIHH", 5, 0, 0x1000, 0x10000, 0x7FFFFFFF, 1, 1, 2577, 0x10000, 4, 0))

    def api_GlobalMemoryStatus(self):
        a = self.r(UC_ARM_REG_R0)
        self.uc.mem_write(a, struct.pack("<8I", 32, 10, 0x10000000, 0x8000000, 0, 0, 0x20000000, 0x10000000))

    def api_GetVersionExW(self):
        a = self.r(UC_ARM_REG_R0)
        self.uc.mem_write(a + 4, struct.pack("<4I", 5, 1, 0, 3))
        return 1

    def api_GetModuleHandleW(self):
        n = self.r(UC_ARM_REG_R0)
        if not n:
            return self.modules["jar2jxe"][1]
        key = self.wstr(n).lower().rsplit("\\", 1)[-1].rsplit(".", 1)[0]
        return self.modules[key][1] if key in self.modules else 0

    def api_LoadLibraryW(self):
        key = self.wstr(self.r(UC_ARM_REG_R0)).lower().rsplit("\\", 1)[-1].rsplit(".", 1)[0]
        key = {"j9bcv23": "j9vmall23"}.get(key, key)
        if key in self.modules:
            return self.modules[key][1]
        self.last_error = 126
        return 0

    api_LoadLibraryExW = api_LoadLibraryW

    def api_FreeLibrary(self):
        return 1

    def api_GetProcAddressW(self):
        _, n = self.args(2)[:2]
        name = self.wstr(n)
        return self.exports.get(name, 0)

    def api_GetProcAddressA(self):
        _, n = self.args(2)[:2]
        return self.exports.get(self.cstr(n).decode(), 0)

    def api_GetModuleFileNameW(self):
        h, buf, n = self.args(3)[:3]
        name = next((k for k, (_, b) in self.modules.items() if b == h), "jar2jxe")
        s = "\\weme\\bin\\%s.%s" % (name, "exe" if name == "jar2jxe" else "dll")
        self.put_wstr(buf, s[:n - 1])
        return len(s)

    def api_GetCurrentProcessId(self):
        return 0x42

    def api_GetCurrentProcess(self):
        return 0x42

    def api_GetOwnerProcess(self):
        return 0x42

    def api_TerminateProcess(self):
        raise Exit(self.r(UC_ARM_REG_R1))

    def api_exit(self):
        raise Exit(self.r(UC_ARM_REG_R0))

    api__exit = api_exit

    def api_OutputDebugStringW(self):
        sys.stderr.write(self.wstr(self.r(UC_ARM_REG_R0)))

    def api_NKDbgPrintfW(self):
        sys.stderr.write(self.wstr(self.r(UC_ARM_REG_R0)))

    def api_MessageBoxW(self):
        _, text, cap, _ = self.args(4)
        print("MessageBox: %s %s" % (self.wstr(cap) if cap else "", self.wstr(text)), file=sys.stderr)
        return 1

    def api_tty_write(self):
        _, buf, n = self.args(3)[:3]
        d = self.cstr(buf) if n >= 0x80000000 else bytes(self.uc.mem_read(buf, n))
        sys.stdout.write(d.decode("latin-1"))
        sys.stdout.flush()

    def api_RegisterClassW(self):
        return 0xC001

    def api_CreateWindowExW(self):
        self.next_hwnd = getattr(self, "next_hwnd", 0x5000) + 4
        return self.next_hwnd

    def api_GetClientRect(self):
        self.uc.mem_write(self.args(2)[1], struct.pack("<4i", 0, 0, 240, 320))
        return 1

    api_GetWindowRect = api_GetClientRect

    def api_SendMessageW(self):
        hwnd, msg, wp, lp = self.args(4)
        if msg in (0xC2, 0x0C) and lp:
            sys.stdout.write(self.wstr(lp).replace("\r\n", "\n"))
            sys.stdout.flush()
        return 0

    def api_SetWindowTextW(self):
        hwnd, lp = self.args(2)[:2]
        return 1

    def api_GetWindowTextLengthW(self):
        return 0

    def api_GetWindowTextW(self):
        hwnd, buf, n = self.args(3)[:3]
        if n:
            self.put_wstr(buf, "")
        return 0

    def api_GetMessageW(self):
        self.cur.waiting = ([], None)
        self.cur.gui = True
        raise Block()

    def api_GetSystemPowerStatusEx(self):
        return 0

    def api_SetUnhandledExceptionFilter(self):
        return 0

    def api_RaiseException(self):
        self.fatal("RaiseException %#x" % self.r(UC_ARM_REG_R0))

    def api_FlushInstructionCache(self):
        return 1

    def api_GetCommandLineW(self):
        return self.cmdline

    def api_GetUserDefaultLCID(self):
        return 0x409

    api_GetSystemDefaultLCID = api_GetUserDefaultLCID

    def api_GetUserDefaultLangID(self):
        return 0x409

    api_GetSystemDefaultLangID = api_GetUserDefaultLangID

    def api_GetLocaleInfoW(self):
        _, typ, buf, n = self.args(4)
        val = {0x59: "en", 0x5A: "US", 0x3: "ENU", 0x7: "USA", 0x1004: "1252"}.get(typ & 0xFFFF, "")
        if n:
            self.put_wstr(buf, val[:n - 1])
        return len(val) + 1

    def api_GetACP(self):
        return 1252

    def api_GetOEMCP(self):
        return 437

    def api_GetCPInfo(self):
        cp, a = self.args(2)[:2]
        self.uc.mem_write(a, struct.pack("<I", 1) + b"?\0" + bytes(12))
        return 1

    def api_MultiByteToWideChar(self):
        cp, flags, src, n, dst, dn = self.args(6)
        s = self.cstr(src) + b"\0" if n == 0xFFFFFFFF else bytes(self.uc.mem_read(src, n))
        w = s.decode("latin-1" if cp != 65001 else "utf-8", "replace").encode("utf-16-le")
        if dn:
            self.uc.mem_write(dst, w[:2 * dn])
        return len(w) // 2

    def api_WideCharToMultiByte(self):
        cp, flags, src, n, dst, dn, _, _ = self.args(8)
        if n == 0xFFFFFFFF:
            s = (self.wstr(src) + "\0")
        else:
            s = bytes(self.uc.mem_read(src, 2 * n)).decode("utf-16-le")
        b = s.encode("utf-8" if cp == 65001 else "latin-1", "replace")
        if dn:
            self.uc.mem_write(dst, b[:dn])
        return len(b)

    # memory

    def api_VirtualAlloc(self):
        addr, size, typ, prot = self.args(4)
        if addr and addr in self.blocks:
            return addr
        return self.alloc(size + 0xFFF & ~0xFFF) if size else 0

    def api_VirtualFree(self):
        return 1

    def api_VirtualProtect(self):
        a, n, prot, old = self.args(4)
        if old:
            self.w32(old, 4)
        return 1

    def api_VirtualQuery(self):
        return 0

    def api_LocalAlloc(self):
        flags, size = self.args(2)[:2]
        return self.alloc(size)

    def api_LocalFree(self):
        a = self.r(UC_ARM_REG_R0)
        self.free(a)
        return 0

    def api_LocalReAlloc(self):
        a, size, flags = self.args(3)[:3]
        return self.realloc(a, size)

    def api_LocalSize(self):
        return self.blocks.get(self.r(UC_ARM_REG_R0), 0)

    def api_GetProcessHeap(self):
        return 0x4EA9

    def api_HeapCreate(self):
        return 0x4EA9

    def api_HeapDestroy(self):
        return 1

    def api_HeapAlloc(self):
        _, flags, size = self.args(3)[:3]
        return self.alloc(size)

    def api_HeapFree(self):
        self.free(self.args(3)[2])
        return 1

    def api_HeapReAlloc(self):
        _, flags, a, size = self.args(4)
        return self.realloc(a, size)

    def api_HeapSize(self):
        return self.blocks.get(self.args(3)[2], 0)

    def api_malloc(self):
        return self.alloc(self.r(UC_ARM_REG_R0))

    def api_calloc(self):
        n, s = self.args(2)[:2]
        return self.alloc(n * s)

    def api_free(self):
        self.free(self.r(UC_ARM_REG_R0))

    def api_realloc(self):
        a, size = self.args(2)[:2]
        return self.realloc(a, size)

    def free(self, a):
        if a in self.blocks and a + self.blocks[a] == self.heap:
            self.heap = a
            self.uc.mem_write(a, bytes(self.blocks.pop(a)))
        else:
            self.blocks.pop(a, None)

    def realloc(self, a, size):
        if not a:
            return self.alloc(size)
        old = self.blocks.get(a, 0)
        if a + old == self.heap:
            self.blocks.pop(a)
            self.heap = a
            n = self.alloc(size)
            if size < old:
                self.uc.mem_write(n + max(16, (size + 15) & ~15), bytes(old - max(16, (size + 15) & ~15)))
            return n
        n = self.alloc(size)
        self.uc.mem_write(n, bytes(self.uc.mem_read(a, min(old, size))))
        self.blocks.pop(a, None)
        return n

    # files

    def api_CreateFileW(self):
        name, access, share, sec, disp, flags, tmpl = self.args(7)
        p = self.wstr(name)
        hp = self.host_path(p)
        if self.verbose:
            print("CreateFileW %s -> %s disp %d access %#x" % (p, hp, disp, access), file=sys.stderr)
        if hp is None:
            self.last_error = 3
            return INVALID_HANDLE
        exists = os.path.isfile(hp)
        if disp == 1 and exists:
            self.last_error = 80
            return INVALID_HANDLE
        if disp in (3, 5) and not exists:
            self.last_error = 2
            return INVALID_HANDLE
        if disp in (1, 2, 5) or (disp == 4 and not exists):
            os.makedirs(os.path.dirname(hp), exist_ok=True)
            open(hp, "wb").close()
        if os.path.isdir(hp):
            self.last_error = 5
            return INVALID_HANDLE
        f = open(hp, "r+b" if access & 0x40000000 else "rb")
        return self.handle({"kind": "file", "f": f, "path": hp})

    def file(self, h):
        o = self.handles.get(h)
        return o["f"] if isinstance(o, dict) and o.get("kind") == "file" else None

    def api_ReadFile(self):
        h, buf, n, nread, _ = self.args(5)
        f = self.file(h)
        if f is None:
            return 0
        d = f.read(n)
        self.uc.mem_write(buf, d)
        if nread:
            self.w32(nread, len(d))
        return 1

    def api_WriteFile(self):
        h, buf, n, nw, _ = self.args(5)
        d = bytes(self.uc.mem_read(buf, n))
        f = self.file(h)
        if f is None:
            sys.stdout.write(d.decode("latin-1"))
            sys.stdout.flush()
        else:
            f.write(d)
        if nw:
            self.w32(nw, n)
        return 1

    def api_SetFilePointer(self):
        h, lo, hip, whence = self.args(4)
        off = lo if lo < 0x80000000 else lo - 0x100000000
        if hip:
            off = (self.u32(hip) << 32 | lo)
            if off >= 1 << 63:
                off -= 1 << 64
        f = self.file(h)
        f.seek(off, whence)
        pos = f.tell()
        if hip:
            self.w32(hip, pos >> 32)
        return pos & 0xFFFFFFFF

    def api_GetFileSize(self):
        h, hip = self.args(2)[:2]
        f = self.file(h)
        size = os.fstat(f.fileno()).st_size
        if hip:
            self.w32(hip, size >> 32)
        return size & 0xFFFFFFFF

    def api_SetEndOfFile(self):
        f = self.file(self.r(UC_ARM_REG_R0))
        f.truncate()
        return 1

    def api_FlushFileBuffers(self):
        f = self.file(self.r(UC_ARM_REG_R0))
        if f:
            f.flush()
        return 1

    def filetime(self, t):
        return struct.pack("<Q", int((t + 11644473600) * 10000000))

    def api_GetFileTime(self):
        h, c, a, w = self.args(4)
        st = os.fstat(self.file(h).fileno())
        for p in (c, a, w):
            if p:
                self.uc.mem_write(p, self.filetime(st.st_mtime))
        return 1

    def api_GetFileAttributesW(self):
        hp = self.host_path(self.wstr(self.r(UC_ARM_REG_R0)))
        if hp is None:
            return 0x10 if self.wstr(self.r(UC_ARM_REG_R0)).strip("\\") == "" else INVALID_HANDLE
        if os.path.isdir(hp):
            return 0x10
        if os.path.isfile(hp):
            return 0x80
        self.last_error = 2
        return INVALID_HANDLE

    def api_DeleteFileW(self):
        hp = self.host_path(self.wstr(self.r(UC_ARM_REG_R0)))
        if hp and os.path.isfile(hp):
            os.unlink(hp)
            return 1
        self.last_error = 2
        return 0

    def api_MoveFileW(self):
        a, b = self.args(2)[:2]
        ha, hb = self.host_path(self.wstr(a)), self.host_path(self.wstr(b))
        if ha and hb and os.path.exists(ha) and not os.path.exists(hb):
            os.rename(ha, hb)
            return 1
        self.last_error = 2
        return 0

    def api_CreateDirectoryW(self):
        hp = self.host_path(self.wstr(self.r(UC_ARM_REG_R0)))
        if hp is None or os.path.exists(hp):
            self.last_error = 183
            return 0
        os.mkdir(hp)
        return 1

    def api_RemoveDirectoryW(self):
        hp = self.host_path(self.wstr(self.r(UC_ARM_REG_R0)))
        try:
            os.rmdir(hp)
            return 1
        except OSError:
            return 0

    def find_data(self, buf, hp, name):
        st = os.stat(hp)
        attr = 0x10 if os.path.isdir(hp) else 0x80
        ft = self.filetime(st.st_mtime)
        self.uc.mem_write(buf, struct.pack("<I", attr) + ft * 3 + struct.pack("<III", 0, st.st_size >> 32, st.st_size & 0xFFFFFFFF))
        self.put_wstr(buf + 40, name[:259])

    def api_FindFirstFileW(self):
        pat, buf = self.args(2)[:2]
        p = self.wstr(pat)
        d, _, mask = p.rpartition("\\")
        hd = self.host_path(d)
        if hd is None or not os.path.isdir(hd):
            self.last_error = 3
            return INVALID_HANDLE
        rx = re.compile("^" + re.escape(mask).replace(r"\*", ".*").replace(r"\?", ".") + "$", re.I)
        names = sorted(n for n in os.listdir(hd) if rx.match(n) or mask in ("*", "*.*"))
        if not names:
            self.last_error = 2
            return INVALID_HANDLE
        h = self.handle({"kind": "find", "dir": hd, "names": names, "i": 1})
        self.find_data(buf, os.path.join(hd, names[0]), names[0])
        return h

    def api_FindNextFileW(self):
        h, buf = self.args(2)[:2]
        o = self.handles[h]
        if o["i"] >= len(o["names"]):
            self.last_error = 18
            return 0
        n = o["names"][o["i"]]
        o["i"] += 1
        self.find_data(buf, os.path.join(o["dir"], n), n)
        return 1

    def api_FindClose(self):
        self.handles.pop(self.r(UC_ARM_REG_R0), None)
        return 1

    def api_GetStdioPathW(self):
        return 0

    def api_SetStdioPathW(self):
        return 1

    # C runtime

    def api_strlen(self):
        return len(self.cstr(self.r(UC_ARM_REG_R0)))

    def api_wcslen(self):
        return len(self.wstr(self.r(UC_ARM_REG_R0)))

    def api_strcpy(self):
        d, s = self.args(2)[:2]
        self.uc.mem_write(d, self.cstr(s) + b"\0")
        return d

    def api_strcat(self):
        d, s = self.args(2)[:2]
        self.uc.mem_write(d + len(self.cstr(d)), self.cstr(s) + b"\0")
        return d

    def api_wcscpy(self):
        d, s = self.args(2)[:2]
        self.put_wstr(d, self.wstr(s))
        return d

    def api_wcscat(self):
        d, s = self.args(2)[:2]
        self.put_wstr(d, self.wstr(d) + self.wstr(s))
        return d

    def api_strncpy(self):
        d, s, n = self.args(3)[:3]
        b = self.cstr(s)[:n]
        self.uc.mem_write(d, b + bytes(n - len(b)))
        return d

    def api_strncat(self):
        d, s, n = self.args(3)[:3]
        self.uc.mem_write(d + len(self.cstr(d)), self.cstr(s)[:n] + b"\0")
        return d

    def cmp(self, a, b):
        return (a > b) - (a < b)

    def api_strcmp(self):
        a, b = self.args(2)[:2]
        return self.cmp(self.cstr(a), self.cstr(b))

    def api_strncmp(self):
        a, b, n = self.args(3)[:3]
        return self.cmp(self.cstr(a)[:n], self.cstr(b)[:n])

    def api__stricmp(self):
        a, b = self.args(2)[:2]
        return self.cmp(self.cstr(a).lower(), self.cstr(b).lower())

    def api__strnicmp(self):
        a, b, n = self.args(3)[:3]
        return self.cmp(self.cstr(a)[:n].lower(), self.cstr(b)[:n].lower())

    def api_wcscmp(self):
        a, b = self.args(2)[:2]
        return self.cmp(self.wstr(a), self.wstr(b))

    def api__wcsicmp(self):
        a, b = self.args(2)[:2]
        return self.cmp(self.wstr(a).lower(), self.wstr(b).lower())

    def api__wcsnicmp(self):
        a, b, n = self.args(3)[:3]
        return self.cmp(self.wstr(a)[:n].lower(), self.wstr(b)[:n].lower())

    def api_wcsncmp(self):
        a, b, n = self.args(3)[:3]
        return self.cmp(self.wstr(a)[:n], self.wstr(b)[:n])

    def api_strchr(self):
        s, c = self.args(2)[:2]
        b = self.cstr(s)
        c &= 0xFF
        if c == 0:
            return s + len(b)
        i = b.find(bytes([c]))
        return s + i if i >= 0 else 0

    def api_strrchr(self):
        s, c = self.args(2)[:2]
        b = self.cstr(s)
        c &= 0xFF
        if c == 0:
            return s + len(b)
        i = b.rfind(bytes([c]))
        return s + i if i >= 0 else 0

    def api_wcschr(self):
        s, c = self.args(2)[:2]
        w = self.wstr(s)
        i = w.find(chr(c & 0xFFFF)) if c else len(w)
        return s + 2 * i if i >= 0 else 0

    def api_wcsrchr(self):
        s, c = self.args(2)[:2]
        w = self.wstr(s)
        i = w.rfind(chr(c & 0xFFFF)) if c else len(w)
        return s + 2 * i if i >= 0 else 0

    def api_strstr(self):
        a, b = self.args(2)[:2]
        i = self.cstr(a).find(self.cstr(b))
        return a + i if i >= 0 else 0

    def api_strpbrk(self):
        a, b = self.args(2)[:2]
        s, cs = self.cstr(a), set(self.cstr(b))
        return next((a + i for i, c in enumerate(s) if c in cs), 0)

    def api_memcpy(self):
        d, s, n = self.args(3)[:3]
        if n:
            self.uc.mem_write(d, bytes(self.uc.mem_read(s, n)))
        return d

    api_memmove = api_memcpy

    def api_memset(self):
        d, c, n = self.args(3)[:3]
        if n:
            self.uc.mem_write(d, bytes([c & 0xFF]) * n)
        return d

    def api_memcmp(self):
        a, b, n = self.args(3)[:3]
        return self.cmp(bytes(self.uc.mem_read(a, n)), bytes(self.uc.mem_read(b, n))) if n else 0

    def api_memchr(self):
        s, c, n = self.args(3)[:3]
        i = bytes(self.uc.mem_read(s, n)).find(bytes([c & 0xFF])) if n else -1
        return s + i if i >= 0 else 0

    def api_toupper(self):
        c = self.r(UC_ARM_REG_R0)
        return ord(chr(c).upper()) if 97 <= c <= 122 else c

    def api_tolower(self):
        c = self.r(UC_ARM_REG_R0)
        return ord(chr(c).lower()) if 65 <= c <= 90 else c

    api_towupper = api_toupper
    api_towlower = api_tolower

    def api__isctype(self):
        c, mask = self.args(2)[:2]
        ch = chr(c & 0xFF)
        bits = (1 if ch.isupper() else 0) | (2 if ch.islower() else 0) | (4 if ch.isdigit() else 0) | \
               (8 if ch in " \t\n\r\v\f" else 0) | (0x10 if (ch.isprintable() and not ch.isalnum() and ch != " " and c < 128) else 0) | \
               (0x20 if c < 32 or c == 127 else 0) | (0x40 if ch == " " else 0) | (0x80 if ch in "0123456789abcdefABCDEF" else 0) | \
               (0x100 if ch.isalpha() and c < 128 else 0)
        return bits & mask

    api_iswctype = api__isctype

    def api_atoi(self):
        m = re.match(rb"\s*([+-]?\d+)", self.cstr(self.r(UC_ARM_REG_R0)))
        return int(m.group(1)) if m else 0

    api_atol = api_atoi

    def strto(self, signed):
        s, endp, base = self.args(3)[:3]
        b = self.cstr(s)
        m = re.match(rb"\s*([+-]?)(0[xX][0-9a-fA-F]+|[0-9a-zA-Z]+)?", b)
        txt = (m.group(1) + (m.group(2) or b"")).decode()
        try:
            v = int(txt, base if base else 0) if m.group(2) else 0
            end = m.end() if m.group(2) else 0
        except ValueError:
            v, end = 0, 0
        if endp:
            self.w32(endp, s + end)
        return v

    def api_strtol(self):
        return self.strto(True)

    def api_strtoul(self):
        return self.strto(False)

    def api_wcstol(self):
        s, endp, base = self.args(3)[:3]
        w = self.wstr(s)
        m = re.match(r"\s*[+-]?(0[xX][0-9a-fA-F]+|\d+)", w)
        v = int(m.group(0), base if base else 0) if m else 0
        if endp:
            self.w32(endp, s + 2 * (m.end() if m else 0))
        return v

    def call(self, fn, *args):
        ctx = self.uc.context_save()
        sp = self.r(UC_ARM_REG_SP) - 256
        for i, a in enumerate(args):
            if i < 4:
                self.uc.reg_write(UC_ARM_REG_R0 + i, a)
        self.uc.reg_write(UC_ARM_REG_SP, sp)
        self.uc.reg_write(UC_ARM_REG_LR, self.call_ret)
        self.uc.emu_start(fn, self.call_ret)
        r = self.r(UC_ARM_REG_R0)
        self.uc.context_restore(ctx)
        return r - (1 << 32) if r >= 1 << 31 else r

    def api_qsort(self):
        base, num, width, comp = self.args(4)
        if num < 2 or width == 0:
            return

        def cmp(a, b):
            return self.call(comp, a, b)

        def swap(a, b):
            if a != b:
                x, y = bytes(self.uc.mem_read(a, width)), bytes(self.uc.mem_read(b, width))
                self.uc.mem_write(a, y)
                self.uc.mem_write(b, x)

        stack = []
        lo, hi = base, base + width * (num - 1)
        while True:
            size = (hi - lo) // width + 1
            if size <= 8:
                while hi > lo:
                    mx = lo
                    p = lo + width
                    while p <= hi:
                        if cmp(p, mx) > 0:
                            mx = p
                        p += width
                    swap(mx, hi)
                    hi -= width
            else:
                mid = lo + (size // 2) * width
                swap(mid, lo)
                loguy, higuy = lo, hi + width
                while True:
                    loguy += width
                    while loguy <= hi and cmp(loguy, lo) <= 0:
                        loguy += width
                    higuy -= width
                    while higuy > lo and cmp(higuy, lo) >= 0:
                        higuy -= width
                    if higuy < loguy:
                        break
                    swap(loguy, higuy)
                swap(lo, higuy)
                if higuy - 1 - lo >= hi - loguy:
                    if lo + width < higuy:
                        stack.append((lo, higuy - width))
                    if loguy < hi:
                        lo = loguy
                        continue
                else:
                    if loguy < hi:
                        stack.append((loguy, hi))
                    if lo + width < higuy:
                        hi = higuy - width
                        continue
            if not stack:
                return
            lo, hi = stack.pop()

    def fmt(self, f, nextarg, wide=False):
        out = []
        i = 0
        while i < len(f):
            c = f[i]
            if c != "%":
                out.append(c)
                i += 1
                continue
            m = re.match(r"%([-+ #0]*)(\*|\d+)?(?:\.(\*|\d+))?(hh|h|ll|l|I64|L|w)?([diouxXcCsSpneEfgG%])", f[i:])
            if not m:
                out.append(c)
                i += 1
                continue
            i += m.end()
            flags, width, prec, size, conv = m.groups()
            if width == "*":
                width = str(nextarg())
            if prec == "*":
                prec = str(nextarg())
            if conv == "%":
                out.append("%")
                continue
            spec = "%" + flags + (width or "") + ("." + prec if prec is not None else "")
            if conv in "di":
                v = nextarg()
                if size in ("ll", "I64"):
                    v |= nextarg() << 32
                    v = v - (1 << 64) if v >= 1 << 63 else v
                else:
                    v = v - (1 << 32) if v >= 1 << 31 else v
                out.append((spec + "d") % v)
            elif conv in "ouxX":
                v = nextarg()
                if size in ("ll", "I64"):
                    v |= nextarg() << 32
                out.append((spec + conv) % v)
            elif conv == "p":
                out.append("%08X" % nextarg())
            elif conv in "cC":
                out.append(chr(nextarg() & 0xFFFF))
            elif conv in "sS":
                a = nextarg()
                isw = (conv == "S") != wide if size not in ("l", "w", "h") else size in ("l", "w")
                s = "(null)" if not a else (self.wstr(a) if isw else self.cstr(a).decode("latin-1"))
                out.append((spec + "s") % s)
            elif conv in "eEfgG":
                lo = nextarg()
                hi = nextarg()
                out.append((spec + conv) % struct.unpack("<d", struct.pack("<II", lo, hi))[0])
            elif conv == "n":
                nextarg()
        return "".join(out)

    def varargs(self, first, vlist=None):
        if vlist is not None:
            st = {"p": vlist}

            def nxt():
                v = self.u32(st["p"])
                st["p"] += 4
                return v
            return nxt
        regs = [self.r(UC_ARM_REG_R0), self.r(UC_ARM_REG_R1), self.r(UC_ARM_REG_R2), self.r(UC_ARM_REG_R3)]
        sp = self.r(UC_ARM_REG_SP)
        st = {"i": first}

        def nxt():
            i = st["i"]
            st["i"] += 1
            return regs[i] if i < 4 else self.u32(sp + 4 * (i - 4))
        return nxt

    def api_sprintf(self):
        d, f = self.args(2)[:2]
        s = self.fmt(self.cstr(f).decode("latin-1"), self.varargs(2))
        self.uc.mem_write(d, s.encode("latin-1", "replace") + b"\0")
        return len(s)

    def api__snprintf(self):
        d, n, f = self.args(3)[:3]
        s = self.fmt(self.cstr(f).decode("latin-1"), self.varargs(3)).encode("latin-1", "replace")
        if n:
            self.uc.mem_write(d, (s[:n - 1] if len(s) >= n else s) + b"\0")
        return len(s) if len(s) < n else -1

    def api_vsprintf(self):
        d, f, va = self.args(3)[:3]
        s = self.fmt(self.cstr(f).decode("latin-1"), self.varargs(0, va))
        self.uc.mem_write(d, s.encode("latin-1", "replace") + b"\0")
        return len(s)

    def api__vsnprintf(self):
        d, n, f, va = self.args(4)
        s = self.fmt(self.cstr(f).decode("latin-1"), self.varargs(0, va)).encode("latin-1", "replace")
        if n:
            self.uc.mem_write(d, (s[:n - 1] if len(s) >= n else s) + b"\0")
        return len(s) if len(s) < n else -1

    def api_swprintf(self):
        d, f = self.args(2)[:2]
        s = self.fmt(self.wstr(f), self.varargs(2), wide=True)
        self.put_wstr(d, s)
        return len(s)

    def api__snwprintf(self):
        d, n, f = self.args(3)[:3]
        s = self.fmt(self.wstr(f), self.varargs(3), wide=True)
        self.put_wstr(d, s[:max(0, n - 1)])
        return len(s) if len(s) < n else -1

    def api_vswprintf(self):
        d, f, va = self.args(3)[:3]
        s = self.fmt(self.wstr(f), self.varargs(0, va), wide=True)
        self.put_wstr(d, s)
        return len(s)

    def api__vsnwprintf(self):
        d, n, f, va = self.args(4)
        s = self.fmt(self.wstr(f), self.varargs(0, va), wide=True)
        self.put_wstr(d, s[:max(0, n - 1)])
        return len(s) if len(s) < n else -1

    def api_printf(self):
        sys.stdout.write(self.fmt(self.cstr(self.r(UC_ARM_REG_R0)).decode("latin-1"), self.varargs(1)))

    def api_vprintf(self):
        f, va = self.args(2)[:2]
        sys.stdout.write(self.fmt(self.cstr(f).decode("latin-1"), self.varargs(0, va)))

    def api_sscanf(self):
        self.fatal("sscanf not implemented")

    def api_time(self):
        t = int(time.time())
        a = self.r(UC_ARM_REG_R0)
        if a:
            self.w32(a, t)
        return t

    def api_rand(self):
        import random
        return random.randrange(0x8000)

    def api_srand(self):
        pass


    def api___rt_udiv(self):
        d, n = self.args(2)[:2]
        if d == 0:
            self.fatal("division by zero (called from %#x)" % self.r(UC_ARM_REG_LR))
            return 0
        return (n // d, n % d)

    def api___rt_sdiv(self):
        d, n = [x - (1 << 32) if x >= 1 << 31 else x for x in self.args(2)[:2]]
        if d == 0:
            self.fatal("division by zero (called from %#x)" % self.r(UC_ARM_REG_LR))
            return 0
        q = abs(n) // abs(d) * (1 if (n < 0) == (d < 0) else -1)
        return (q, n - q * d)

    def api___rt_udiv64by64(self):
        a = self.args(4)
        n, d = a[0] | a[1] << 32, a[2] | a[3] << 32
        if d == 0:
            self.fatal("division by zero (called from %#x)" % self.r(UC_ARM_REG_LR))
            return 0
        q, r = n // d, n % d
        return (q, q >> 32, r, r >> 32)

    def api___rt_sdiv64by64(self):
        a = self.args(4)
        n, d = a[0] | a[1] << 32, a[2] | a[3] << 32
        d = d - (1 << 64) if d >= 1 << 63 else d
        n = n - (1 << 64) if n >= 1 << 63 else n
        if d == 0:
            self.fatal("division by zero (called from %#x)" % self.r(UC_ARM_REG_LR))
            return 0
        q = abs(n) // abs(d) * (1 if (n < 0) == (d < 0) else -1)
        r = n - q * d
        return (q, q >> 32, r, r >> 32)

    def api___rt_urem64by64(self):
        q, qh, r, rh = self.api___rt_udiv64by64()
        return (r, rh)

    def api___rt_srem64by64(self):
        q, qh, r, rh = self.api___rt_sdiv64by64()
        return (r, rh)

    def api_CharLowerBuffW(self):
        a, n = self.args(2)[:2]
        w = bytes(self.uc.mem_read(a, 2 * n)).decode("utf-16-le")
        self.uc.mem_write(a, w.lower().encode("utf-16-le"))
        return n

    def api_FormatMessageW(self):
        flags, src, mid, lang, buf, n, _ = self.args(7)
        msg = "error %d" % mid
        if flags & 0x100:
            a = self.alloc(2 * len(msg) + 2)
            self.put_wstr(a, msg)
            self.w32(buf, a)
        else:
            self.put_wstr(buf, msg[:n - 1])
        return len(msg)

    def api_GetThreadTimes(self):
        h, c, e, k, u = self.args(5)
        for p in (c, e, k, u):
            self.uc.mem_write(p, bytes(8))
        return 1

    def api_SetFileAttributesW(self):
        return 1

    def api_TerminateThread(self):
        t = self.handles.get(self.r(UC_ARM_REG_R0))
        if isinstance(t, Thread):
            t.done = True
        return 1

    def api_CreateFileForMappingW(self):
        return self.api_CreateFileW()

    def api_CreateFileMappingW(self):
        h, _, prot, hi, lo, _ = self.args(6)
        return self.handle({"kind": "mapping", "file": h})

    def api_MapViewOfFile(self):
        h, access, hi, lo, n = self.args(5)
        o = self.handles[h]
        f = self.file(o["file"])
        f.seek(hi << 32 | lo)
        d = f.read(n) if n else f.read()
        a = self.alloc(len(d) + 0xFFF & ~0xFFF)
        self.uc.mem_write(a, d)
        return a

    def api_UnmapViewOfFile(self):
        return 1

    def api__purecall(self):
        self.fatal("pure virtual call")

    def d(self, i=0):
        a = self.args(4)
        return struct.unpack("<d", struct.pack("<II", a[i], a[i + 1]))[0]

    def f(self, i=0):
        return struct.unpack("<f", struct.pack("<I", self.args(4)[i]))[0]

    def rd(self, v):
        return struct.unpack("<II", struct.pack("<d", v))

    def rf(self, v):
        try:
            return struct.unpack("<I", struct.pack("<f", v))[0]
        except OverflowError:
            return 0x7F800000 if v > 0 else 0xFF800000

    def api___addd(self):
        return self.rd(self.d(0) + self.d(2))

    def api___subd(self):
        return self.rd(self.d(0) - self.d(2))

    def api___muld(self):
        return self.rd(self.d(0) * self.d(2))

    def api___divd(self):
        a, b = self.d(0), self.d(2)
        return self.rd(a / b if b else (float("nan") if a == 0 or a != a else float("inf") * (1 if (a > 0) == (str(b)[0] != "-") else -1)))

    def api___adds(self):
        return self.rf(self.f(0) + self.f(1))

    def api___subs(self):
        return self.rf(self.f(0) - self.f(1))

    def api___muls(self):
        return self.rf(self.f(0) * self.f(1))

    def api___divs(self):
        a, b = self.f(0), self.f(1)
        return self.rf(a / b if b else float("inf"))

    def toint(self, v, bits, signed):
        if v != v:
            return 0
        lo, hi = (-(1 << (bits - 1)), (1 << (bits - 1)) - 1) if signed else (0, (1 << bits) - 1)
        return min(max(int(v), lo), hi) & ((1 << bits) - 1)

    def api___dtoi(self):
        return self.toint(self.d(), 32, True)

    def api___dtou(self):
        return self.toint(self.d(), 32, False)

    def api___dtoi64(self):
        v = self.toint(self.d(), 64, True)
        return (v, v >> 32)

    def api___stoi(self):
        return self.toint(self.f(), 32, True)

    def api___stou(self):
        return self.toint(self.f(), 32, False)

    def api___stoi64(self):
        v = self.toint(self.f(), 64, True)
        return (v, v >> 32)

    def api___dtos(self):
        return self.rf(self.d())

    def api___stod(self):
        return self.rd(self.f())

    def api___itod(self):
        v = self.r(UC_ARM_REG_R0)
        return self.rd(float(v - (1 << 32) if v >= 1 << 31 else v))

    def api___utod(self):
        return self.rd(float(self.r(UC_ARM_REG_R0)))

    def api___utos(self):
        return self.rf(float(self.r(UC_ARM_REG_R0)))

    def api___i64tod(self):
        a = self.args(2)
        v = a[0] | a[1] << 32
        return self.rd(float(v - (1 << 64) if v >= 1 << 63 else v))

    def api___i64tos(self):
        a = self.args(2)
        v = a[0] | a[1] << 32
        return self.rf(float(v - (1 << 64) if v >= 1 << 63 else v))

    def api___ged(self):
        return int(self.d(0) >= self.d(2))

    def api___gtd(self):
        return int(self.d(0) > self.d(2))

    def api___led(self):
        return int(self.d(0) <= self.d(2))

    def api___ltd(self):
        return int(self.d(0) < self.d(2))

    def api___gts(self):
        return int(self.f(0) > self.f(1))

    def api___les(self):
        return int(self.f(0) <= self.f(1))

    def api___lts(self):
        return int(self.f(0) < self.f(1))

    def api_fabs(self):
        return self.rd(abs(self.d()))

    def api_fmod(self):
        import math
        return self.rd(math.fmod(self.d(0), self.d(2)))

    def api_wcsstr(self):
        a, b = self.args(2)[:2]
        i = self.wstr(a).find(self.wstr(b))
        return a + 2 * i if i >= 0 else 0

    def api__XcptFilter(self):
        return 0

    def api___C_specific_handler(self):
        return 1


def run(argv, mounts, verbose=False, build=None):
    emu = Emu(dict(mounts, **{"\\weme\\bin": WEME}), verbose)
    if build:
        pe, base = emu.modules["j9jar2jxe23"]
        data = pe.__data__[:]
        old = re.search(rb"\d{8}_\d{5}_\w{6}\0", data)
        assert len(build) == old.end() - old.start() - 1
        emu.uc.mem_write(base + pe.get_rva_from_offset(old.start()), build.encode())
    emu.exit_stub = emu.stub("thread_return")
    emu.call_ret = emu.stub("call_return")
    emu.call_dll_entries()
    for t in list(emu.threads):
        emu.threads.remove(t)
    pe, base = emu.modules["jar2jxe"]
    cmd = " ".join('"%s"' % a if " " in a else a for a in argv)
    emu.cmdline = emu.alloc(2 * len(cmd) + 2)
    emu.put_wstr(emu.cmdline, cmd)
    t = emu.new_thread(base + pe.OPTIONAL_HEADER.AddressOfEntryPoint, base)
    ctx = emu.uc.context_save()
    emu.uc.context_restore(t.ctx)
    emu.uc.reg_write(UC_ARM_REG_R1, 0)
    emu.uc.reg_write(UC_ARM_REG_R2, emu.cmdline)
    emu.uc.reg_write(UC_ARM_REG_R3, 1)
    t.ctx = emu.uc.context_save()
    emu.uc.context_restore(ctx)
    emu.cur = None
    return emu.run()


def main():
    ap = argparse.ArgumentParser(description="IBM J9 2.3 jar2jxe (WinCE ARM build) in an emulator. Guest paths: \\in\\... and \\out\\...")
    ap.add_argument("--in", dest="indir", required=True, help="host directory mounted as \\in")
    ap.add_argument("--out", dest="outdir", required=True, help="host directory mounted as \\out")
    ap.add_argument("-v", "--verbose", action="store_true")
    ap.add_argument("args", nargs=argparse.REMAINDER, help="jar2jxe arguments")
    a = ap.parse_args()
    os.makedirs(a.outdir, exist_ok=True)
    rc = run(a.args[1:] if a.args[:1] == ["--"] else a.args, {"\\in": os.path.abspath(a.indir), "\\out": os.path.abspath(a.outdir)}, a.verbose)
    sys.exit(rc or 0)


if __name__ == "__main__":
    main()

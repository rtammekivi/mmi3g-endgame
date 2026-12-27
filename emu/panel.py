#!/usr/bin/env python3
"""The MMI control panel in a window, on the emulator's IOC chardev.

QEMU: -chardev socket,id=ioc,path=QEMU.sock,server=on,wait=off
Usage: emu/run.sh with PANEL=1, or nix run .#emu-panel -- [-q QEMU.sock] [-l /tmp/ioc.sock]
  The panel is QEMU's one client; ioc-key.py and ioc-vehicle.py connect to
  the socket it listens on (-l) instead.
  Mouse: click or hold a key; scroll over a knob or drag the control knob's
  ring to turn it; click the knob's cap to push it, drag the cap for the
  joystick. Right click picks the panel.
  Keys: arrows up/down turn, Enter push, Backspace back, left/right previous/next,
  Home/End/PgUp/PgDn soft keys, +/- volume, 0 volume push,
  r m n t v i c s radio media name tel nav info car setup, numeric pad joystick.
"""
import argparse
import collections
import importlib
import math
import os
import socket
import sys

import gi

gi.require_version("Gdk", "3.0")
gi.require_version("Gtk", "3.0")
from gi.repository import Gdk, GLib, Gtk

ioc = importlib.import_module("ioc-key")

W, H = 640, 536
VOLUME_R = 32
CAP = 0.6
DETENT = 15
NUDGE = 10
HOLD_MS = 250
TAP_MS = 80
EXTRAS = (("EJECT", "eject"), ("DISPLAY", "display"), ("MFL MODE", "mfl-mode"), ("MFL LEFT", "mfl-left"),
          ("MFL RIGHT", "mfl-right"), ("MFL PTT", "mfl-ptt"), ("MFL INFO", "mfl-info"))
HINTS = {
    "ring": "Drag around, scroll or up/down keys: rotate",
    "cap": "Click or Enter: push    Drag or numeric pad: joystick    Scroll: rotate",
    "push": "Click or Enter: push    Scroll or up/down keys: rotate",
    "volume-push": "Scroll or +/- keys: volume    Click or 0: push, hold: on/off",
}
KEYBOARD = {
    "Return": "push", "KP_Enter": "push", "BackSpace": "back", "Escape": "back", "Left": "prev", "Right": "next",
    "Home": "sk-nw", "End": "sk-sw", "Page_Up": "sk-ne", "Page_Down": "sk-se", "0": "volume-push",
    "r": "radio", "m": "media", "n": "name", "t": "tel", "v": "nav", "i": "info", "c": "car", "s": "setup",
}
KEYBOARD_TURN = {"Up": ("turn", 1), "Down": ("turn", -1), "plus": ("volume", 1), "equal": ("volume", 1),
                 "minus": ("volume", -1), "KP_Add": ("volume", 1), "KP_Subtract": ("volume", -1)}
KEYBOARD_JOYSTICK = {"KP_8": "n", "KP_9": "ne", "KP_6": "e", "KP_3": "se", "KP_2": "s", "KP_1": "sw", "KP_4": "w",
                     "KP_7": "nw", "KP_Up": "n", "KP_Page_Up": "ne", "KP_Right": "e", "KP_Page_Down": "se",
                     "KP_Down": "s", "KP_End": "sw", "KP_Left": "w", "KP_Home": "nw"}

Layout = collections.namedtuple("Layout", "title body left right left_keys right_keys bottom soft knob knob_r volume metal")

EIGHT_LEFT = (("NAV", "nav"), ("INFO", "info"), ("CAR", "car"), ("SETUP", "setup"))
EIGHT_RIGHT = (("RADIO", "radio"), ("MEDIA", "media"), ("NAME", "name"), ("TEL", "tel"))


def flip(quad):
    return [(W - x, y) for x, y in reversed(quad)]


def soft_keys(nw, sw):
    return (("sk-nw", nw), ("sk-sw", sw), ("sk-ne", flip(nw)), ("sk-se", flip(sw)))


B8_BODY = [(34, 20), (606, 20), (622, 150), (600, 330), (540, 425), (420, 458), (220, 458), (100, 425), (40, 330), (18, 150)]
B8_SOFT = soft_keys([(206, 140), (316, 118), (316, 212), (176, 212)], [(176, 218), (316, 218), (316, 312), (206, 290)])
B8_COLUMN = ([(36, 150), (132, 158), (138, 198), (42, 196)], [(42, 200), (138, 202), (144, 240), (50, 244)],
             [(54, 262), (150, 258), (160, 296), (66, 306)], [(68, 310), (161, 300), (176, 338), (88, 354)])
C6_COLUMN = ([(46, 190), (140, 196), (142, 238), (50, 236)], [(50, 240), (142, 242), (144, 284), (54, 286)],
             [(54, 302), (146, 302), (148, 344), (58, 346)], [(58, 350), (148, 350), (150, 394), (62, 398)])
FACELIFT_COLUMN = ([(44, 170), (146, 176), (152, 220), (52, 220)], [(54, 224), (153, 224), (166, 268), (68, 276)])
B8_PREV = [(200, 390), (262, 402), (262, 438), (190, 424)]
C6_PREV = [(212, 364), (268, 364), (268, 394), (214, 394)]
FACELIFT_MENU = [(150, 350), (262, 378), (258, 424), (132, 390)]

LAYOUTS = {
    "b8": Layout("A4/A5 B8, Q5: 3G High and Basic", B8_BODY, B8_COLUMN, [flip(q) for q in B8_COLUMN],
                 EIGHT_LEFT, EIGHT_RIGHT,
                 (("<", "prev", B8_PREV), ("RETURN", "back", [(268, 403), (372, 403), (372, 439), (268, 439)]),
                  (">", "next", flip(B8_PREV))),
                 B8_SOFT, (320, 215), 72, (556, 88), False),
    "c6": Layout("A6 C6, Q7, A8 D3: 3G High and Basic",
                 [(30, 15), (150, 15), (160, 118), (480, 118), (490, 15), (610, 15), (592, 440), (48, 440)],
                 C6_COLUMN, [flip(q) for q in C6_COLUMN], EIGHT_LEFT, EIGHT_RIGHT,
                 (("<", "prev", C6_PREV), ("RETURN", "back", [(276, 360), (364, 360), (364, 398), (276, 398)]),
                  (">", "next", flip(C6_PREV))),
                 soft_keys([(190, 165), (316, 165), (316, 237), (184, 237)], [(184, 243), (316, 243), (316, 318), (196, 318)]),
                 (320, 240), 66, (548, 110), False),
    "b8-facelift": Layout("A4/A5 B8 facelift, Q5: 3G+", B8_BODY, FACELIFT_COLUMN, [flip(q) for q in FACELIFT_COLUMN],
                          (("NAV", "nav"), ("TEL", "tel")), (("RADIO", "radio"), ("MEDIA", "media")),
                          (("MENU", "setup", FACELIFT_MENU), ("BACK", "back", [(268, 380), (372, 380), (372, 426), (264, 426)]),
                           ("CAR", "car", flip(FACELIFT_MENU))),
                          B8_SOFT, (320, 215), 72, (556, 88), True),
}
CARS = {"b8": "b8", "q5": "b8"}


def inside(poly, x, y):
    hit = False
    for (x1, y1), (x2, y2) in zip(poly, poly[1:] + poly[:1]):
        if (y1 > y) != (y2 > y) and x < (x2 - x1) * (y - y1) / (y2 - y1) + x1:
            hit = not hit
    return hit


def split_frames(buf):
    frames = []
    while len(buf) >= 2 and len(buf) >= 2 + buf[1]:
        n = 2 + buf[1]
        frames.append(bytes(buf[:n]))
        del buf[:n]
    return frames


class Link:
    """QEMU's IOC chardev, shared with the clients of the listening socket."""

    def __init__(self, qemu, listen, pid, on_tx, on_keys):
        self.qemu, self.listen, self.pid = qemu, listen, pid
        self.on_tx, self.on_keys = on_tx, on_keys
        self.sock = self.server = None
        self.buf = bytearray()
        self.clients = {}
        self.clock = collections.deque()
        GLib.timeout_add(100, self.connect)

    def connect(self):
        """Return True while unconnected, so that GLib's timer tries again."""
        s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
        try:
            s.connect(self.qemu)
        except OSError:
            s.close()
            if self.pid and not os.path.exists(f"/proc/{self.pid}"):
                Gtk.main_quit()
                return False
            return True
        self.sock = s
        GLib.io_add_watch(s.fileno(), GLib.IO_IN | GLib.IO_HUP, self.from_qemu)
        if self.listen:
            self.serve()
        return False

    def serve(self):
        probe = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
        try:
            probe.connect(self.listen)
            print(f"panel: {self.listen} is in use, scripts cannot connect", file=sys.stderr)
            return
        except OSError:
            pass
        finally:
            probe.close()
        if os.path.lexists(self.listen):
            os.unlink(self.listen)
        self.server = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
        self.server.bind(self.listen)
        self.server.listen()
        GLib.io_add_watch(self.server.fileno(), GLib.IO_IN, self.accept)

    def accept(self, _fd, _cond):
        c, _ = self.server.accept()
        c.settimeout(1)
        self.clients[c.fileno()] = (c, bytearray())
        GLib.io_add_watch(c.fileno(), GLib.IO_IN | GLib.IO_HUP, self.from_client)
        return True

    def drop(self, fd):
        c, _ = self.clients.pop(fd)
        self.clock = collections.deque(None if x is c else x for x in self.clock)
        c.close()

    def to_client(self, c, f):
        try:
            c.sendall(f)
        except OSError:
            c.shutdown(socket.SHUT_RDWR)

    def from_client(self, fd, _cond):
        c, buf = self.clients[fd]
        try:
            d = c.recv(4096)
        except OSError:
            d = b""
        if not d:
            self.drop(fd)
            return False
        buf += d
        for f in split_frames(buf):
            if f[0] == ioc.CH_CLOCK:
                self.clock.append(c)
            elif f[0] == ioc.CH_KEYPANEL:
                self.on_keys(f[2:])
            self.send(f)
        return True

    def from_qemu(self, _fd, _cond):
        try:
            d = self.sock.recv(4096)
        except OSError:
            d = b""
        if not d:
            Gtk.main_quit()
            return False
        self.buf += d
        for f in split_frames(self.buf):
            if f[0] == ioc.CH_CLOCK:
                c = self.clock.popleft() if self.clock else None
                if c:
                    self.to_client(c, f)
                continue
            for c, _ in list(self.clients.values()):
                self.to_client(c, f)
            self.on_tx(f[0], f[2:])
        return True

    def send(self, f):
        if self.sock:
            try:
                self.sock.sendall(f)
            except OSError:
                Gtk.main_quit()

    def close(self):
        if self.server:
            self.server.close()
            os.unlink(self.listen)


class PanelWindow(Gtk.Window):
    def __init__(self, args):
        super().__init__()
        self.layout, self.rhd, self.joystick = args.layout, args.rhd, not args.no_joystick
        self.held = {}
        self.stick = {}
        self.remote = set()
        self.lit = set()
        self.scroll = 0.0
        self.hint = ""
        self.ring = self.cap = None
        self.cap_timer = 0
        self.area = Gtk.DrawingArea()
        self.area.add_events(Gdk.EventMask.BUTTON_PRESS_MASK | Gdk.EventMask.BUTTON_RELEASE_MASK |
                             Gdk.EventMask.SCROLL_MASK | Gdk.EventMask.SMOOTH_SCROLL_MASK |
                             Gdk.EventMask.POINTER_MOTION_MASK | Gdk.EventMask.LEAVE_NOTIFY_MASK)
        self.area.connect("draw", self.draw)
        self.area.connect("button-press-event", self.button_press)
        self.area.connect("button-release-event", self.button_release)
        self.area.connect("scroll-event", self.scrolled)
        self.area.connect("motion-notify-event", self.moved)
        self.area.connect("leave-notify-event", lambda *_: self.show_hint(""))
        self.connect("key-press-event", self.key_press)
        self.connect("key-release-event", self.key_release)
        self.connect("focus-out-event", self.release_all)
        self.connect("destroy", Gtk.main_quit)
        self.add(self.area)
        self.set_default_size(W, H)
        self.retitle()
        self.link = Link(args.qemu, args.listen, args.pid, self.from_sh4, self.remote_keys)

    def retitle(self):
        self.set_title(f"MMI panel - {LAYOUTS[self.layout].title}")
        self.area.queue_draw()

    def columns(self):
        lay = LAYOUTS[self.layout]
        left, right = lay.left_keys, lay.right_keys
        if self.rhd:
            left, right = right, left
        return [(label, key, quad) for keys, quads in ((left, lay.left), (right, lay.right))
                for (label, key), quad in zip(keys, quads)]

    def volume(self):
        x, y = LAYOUTS[self.layout].volume
        return (W - x if self.rhd else x), y

    def extras(self):
        extras = [e for e in EXTRAS if e[1] != "display" or self.layout == "c6"]
        w = (W - 24) / len(extras)
        return [(label, key, [(14 + i * w, 476), (10 + (i + 1) * w, 476), (10 + (i + 1) * w, 504), (14 + i * w, 504)])
                for i, (label, key) in enumerate(extras)]

    def keys(self):
        return self.columns() + list(LAYOUTS[self.layout].bottom) + self.extras()

    def view(self):
        a = self.area.get_allocation()
        k = min(a.width / W, a.height / H)
        return k, (a.width - W * k) / 2, (a.height - H * k) / 2

    def point(self, ev):
        k, ox, oy = self.view()
        return (ev.x - ox) / k, (ev.y - oy) / k

    def hit(self, x, y):
        lay = LAYOUTS[self.layout]
        dx, dy = x - lay.knob[0], y - lay.knob[1]
        r = math.hypot(dx, dy)
        if r <= lay.knob_r:
            if r > lay.knob_r * CAP:
                return "ring", "ring"
            return ("cap", "cap") if self.joystick else ("key", "push")
        vx, vy = self.volume()
        if math.hypot(x - vx, y - vy) <= VOLUME_R:
            return "key", "volume-push"
        for key, quad in [(k, q) for _, k, q in self.keys()] + list(lay.soft):
            if inside(quad, x, y):
                return "key", key
        return None, None

    def send(self, **kw):
        stick = next(reversed(self.stick.values()), None)
        self.link.send(ioc.frame(set(self.held.values()), joystick=stick, **kw))
        self.area.queue_draw()

    def press(self, origin, kind, name):
        (self.stick if kind == "stick" else self.held)[origin] = name
        self.send()

    def release(self, origin):
        held = self.held.pop(origin, None)
        stick = self.stick.pop(origin, None)
        if held or stick:
            self.send()

    def angle(self, x, y):
        cx, cy = LAYOUTS[self.layout].knob
        return math.degrees(math.atan2(x - cx, cy - y))

    def drag_ring(self, x, y):
        a = self.angle(x, y)
        steps = int(((a - self.ring + 180) % 360 - 180) / DETENT)
        if steps:
            self.ring += steps * DETENT
            self.send(turn=steps)

    def drag_cap(self, x, y):
        dx, dy = x - self.cap[0], y - self.cap[1]
        if self.held.get("mouse"):
            return
        if math.hypot(dx, dy) >= NUDGE:
            self.stop_cap_timer()
            name = ioc.JOYSTICK[1 + round(math.degrees(math.atan2(dx, -dy)) / 45) % 8]
            if self.stick.get("mouse") != name:
                self.press("mouse", "stick", name)
        else:
            self.release("mouse")

    def cap_held(self):
        self.cap_timer = 0
        self.press("mouse", "key", "push")
        return False

    def stop_cap_timer(self):
        if self.cap_timer:
            GLib.source_remove(self.cap_timer)
            self.cap_timer = 0
            return True
        return False

    def release_all(self, *_):
        self.stop_cap_timer()
        self.ring = self.cap = None
        if self.held or self.stick:
            self.held.clear()
            self.stick.clear()
            self.send()

    def button_press(self, _w, ev):
        if ev.type != Gdk.EventType.BUTTON_PRESS:
            return
        if ev.button == 3:
            self.menu(ev)
        elif ev.button == 1:
            x, y = self.point(ev)
            kind, name = self.hit(x, y)
            if kind == "ring":
                self.ring = self.angle(x, y)
            elif kind == "cap":
                self.cap = x, y
                self.cap_timer = GLib.timeout_add(HOLD_MS, self.cap_held)
            elif kind:
                self.press("mouse", kind, name)

    def button_release(self, _w, ev):
        if ev.button == 1:
            self.ring = self.cap = None
            if self.stop_cap_timer():
                self.press("tap", "key", "push")
                GLib.timeout_add(TAP_MS, self.release, "tap")
            self.release("mouse")

    def moved(self, _w, ev):
        x, y = self.point(ev)
        if self.ring is not None:
            self.drag_ring(x, y)
        elif self.cap:
            self.drag_cap(x, y)
        else:
            self.show_hint(HINTS.get(self.hit(x, y)[1], ""))

    def show_hint(self, hint):
        if hint != self.hint:
            self.hint = hint
            self.area.queue_draw()

    def scrolled(self, _w, ev):
        ok, _, dy = ev.get_scroll_deltas()
        if not ok:
            dy = {Gdk.ScrollDirection.UP: -1, Gdk.ScrollDirection.DOWN: 1}.get(ev.direction, 0)
        self.scroll -= dy
        steps = int(self.scroll)
        if steps:
            self.scroll -= steps
            x, y = self.point(ev)
            vx, vy = self.volume()
            self.send(**{"volume" if math.hypot(x - vx, y - vy) <= VOLUME_R * 1.6 else "turn": steps})

    def key_press(self, _w, ev):
        name = Gdk.keyval_name(ev.keyval)
        if name in KEYBOARD_TURN:
            knob, steps = KEYBOARD_TURN[name]
            self.send(**{knob: steps})
        elif ev.hardware_keycode in self.held or ev.hardware_keycode in self.stick:
            pass
        elif name in KEYBOARD_JOYSTICK and self.joystick:
            self.press(ev.hardware_keycode, "stick", KEYBOARD_JOYSTICK[name])
        elif name in KEYBOARD:
            self.press(ev.hardware_keycode, "key", KEYBOARD[name])
        else:
            return False
        return True

    def key_release(self, _w, ev):
        self.release(ev.hardware_keycode)

    def menu(self, ev):
        m = Gtk.Menu()
        group = None
        for name, lay in LAYOUTS.items():
            item = Gtk.RadioMenuItem.new_with_label_from_widget(group, lay.title)
            group = group or item
            item.set_active(name == self.layout)
            item.connect("toggled", lambda i, n=name: i.get_active() and self.choose(layout=n))
            m.append(item)
        m.append(Gtk.SeparatorMenuItem())
        for attr, label in (("rhd", "Right-hand drive"), ("joystick", "Joystick")):
            item = Gtk.CheckMenuItem(label=label)
            item.set_active(getattr(self, attr))
            item.connect("toggled", lambda i, a=attr: self.choose(**{a: i.get_active()}))
            m.append(item)
        m.attach_to_widget(self)
        m.show_all()
        m.popup_at_pointer(ev)

    def choose(self, **kw):
        for k, v in kw.items():
            setattr(self, k, v)
        self.retitle()

    def from_sh4(self, ch, p):
        if ch == ioc.CH_KEYPANEL and len(p) >= 4 and p[0] == 0x22:
            keys = {k for k, (byte, mask) in ioc.KEYS.items() if byte < 2 and p[2 + byte] & mask}
            self.lit = self.lit | keys if p[1] else self.lit - keys
            self.area.queue_draw()

    def remote_keys(self, f):
        self.remote = {k for k, (byte, mask) in ioc.KEYS.items() if byte < len(f) and f[byte] & mask}
        self.area.queue_draw()

    def draw(self, _w, cr):
        lay = LAYOUTS[self.layout]
        down = set(self.held.values()) | self.remote
        k, ox, oy = self.view()
        cr.set_source_rgb(0.23, 0.23, 0.24)
        cr.paint()
        cr.translate(ox, oy)
        cr.scale(k, k)
        self.shape(cr, lay.body, 22, (0.09, 0.09, 0.10), (0.35, 0.35, 0.37))
        for key, quad in lay.soft:
            face = (0.68, 0.69, 0.71) if lay.metal else (0.15, 0.15, 0.16)
            if key in down:
                face = tuple(c * 0.6 if lay.metal else c + 0.18 for c in face)
            self.shape(cr, quad, 8, face, (0.38, 0.38, 0.40))
            self.corner(cr, key, quad, lay.metal)
        cr.arc(*lay.knob, lay.knob_r + 10, 0, 2 * math.pi)
        cr.set_source_rgb(0.05, 0.05, 0.05)
        cr.fill()
        small = {key for _, key in EXTRAS}
        for label, key, quad in self.keys():
            c = 0.36 if key in down else 0.15
            self.shape(cr, quad, 6, (c, c, c + 0.01), (0.38, 0.38, 0.40))
            x, y = (sum(p[i] for p in quad) / 4 for i in (0, 1))
            lit = key in self.lit
            self.text(cr, label, x, y, 9.5 if key in small else 14, (1.0, 0.35, 0.12) if lit else (0.88, 0.88, 0.88))
        self.knob(cr, *lay.knob, lay.knob_r, "push" in down)
        if self.joystick:
            self.arrows(cr, lay)
        vx, vy = self.volume()
        self.knob(cr, vx, vy, VOLUME_R, "volume-push" in down)
        self.text(cr, "ON/OFF  VOL", vx, vy + VOLUME_R + 12, 9.5, (0.75, 0.75, 0.75))
        self.text(cr, self.hint, W / 2, 521, 12, (0.95, 0.95, 0.95))

    def shape(self, cr, pts, radius, fill, line):
        n = len(pts)
        cr.new_path()
        for i, (x, y) in enumerate(pts):
            for (px, py), first in ((pts[i - 1], True), (pts[(i + 1) % n], False)):
                d = math.hypot(px - x, py - y)
                t = min(radius, d / 2) / d
                qx, qy = x + (px - x) * t, y + (py - y) * t
                if first:
                    cr.line_to(qx, qy)
                else:
                    cr.curve_to(x, y, x, y, qx, qy)
        cr.close_path()
        cr.set_source_rgb(*fill)
        cr.fill_preserve()
        cr.set_source_rgb(*line)
        cr.set_line_width(1.2)
        cr.stroke()

    def corner(self, cr, key, quad, metal):
        west, north = key.endswith("w"), key[3] == "n"
        x = min(p[0] for p in quad) + 38 if west else max(p[0] for p in quad) - 38
        y = min(p[1] for p in quad) + 36 if north else max(p[1] for p in quad) - 36
        cr.move_to(x, y + (12 if north else -12))
        cr.line_to(x, y)
        cr.line_to(x + (12 if west else -12), y)
        cr.set_source_rgb(*((1.0, 0.35, 0.12) if key in self.lit else (0.2, 0.2, 0.2) if metal else (0.85, 0.85, 0.85)))
        cr.set_line_width(2)
        cr.stroke()

    def knob(self, cr, x, y, r, down):
        for radius, c in ((r, 0.72), (r * 0.9, 0.45), (r * CAP, 0.30 if down else 0.10)):
            cr.arc(x, y, radius, 0, 2 * math.pi)
            cr.set_source_rgb(c, c, c)
            cr.fill()

    def arrows(self, cr, lay):
        active = next(reversed(self.stick.values()), None)
        for i, name in enumerate(ioc.JOYSTICK[1:]):
            cr.save()
            cr.translate(*lay.knob)
            cr.rotate(math.radians(45 * i))
            cr.move_to(0, -lay.knob_r * 0.52)
            cr.line_to(5, -lay.knob_r * 0.40)
            cr.line_to(-5, -lay.knob_r * 0.40)
            cr.close_path()
            cr.set_source_rgb(*((1.0, 0.35, 0.12) if name == active else (0.62, 0.62, 0.62)))
            cr.fill()
            cr.restore()

    def text(self, cr, s, x, y, size, color):
        cr.select_font_face("sans-serif")
        cr.set_font_size(size)
        e = cr.text_extents(s)
        cr.move_to(x - e.width / 2 - e.x_bearing, y - e.height / 2 - e.y_bearing)
        cr.set_source_rgb(*color)
        cr.show_text(s)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-q", "--qemu", default="/tmp/ioc-qemu.sock", help="QEMU's ioc chardev socket")
    ap.add_argument("-l", "--listen", default="/tmp/ioc.sock", help="socket for ioc-key.py and ioc-vehicle.py")
    ap.add_argument("--layout", choices=LAYOUTS)
    ap.add_argument("--car", default="b8", help="car model (mmi3g-fpga.car) that picks the layout")
    ap.add_argument("--rhd", action="store_true", help="swap the key columns (right-hand drive)")
    ap.add_argument("--no-joystick", action="store_true", help="plain control knob (3G Basic)")
    ap.add_argument("--pid", type=int, help="give up waiting for QEMU when this process ends")
    args = ap.parse_args()
    args.layout = args.layout or CARS.get(args.car, "c6")
    w = PanelWindow(args)
    w.show_all()
    try:
        Gtk.main()
    except KeyboardInterrupt:
        pass
    w.link.close()


if __name__ == "__main__":
    main()

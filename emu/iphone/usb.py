import collections
import fcntl
import os
import queue
import socket
import struct
import subprocess
import threading
import time

HELLO, CONNECT, DISCONNECT, RESET, INTERFACE_INFO, EP_INFO, SET_CONFIG, GET_CONFIG, CONFIG_STATUS, SET_ALT, GET_ALT, \
    ALT_STATUS = range(12)
START_INTERRUPT, STOP_INTERRUPT, INTERRUPT_STATUS = 15, 16, 17
CANCEL = 21
CONTROL, BULK, _, INTERRUPT = range(100, 104)
OK, CANCELLED, INVALID, IOERROR, STALL = range(5)
CAPS = 1 << 1 | 1 << 3 | 1 << 4

VENDOR, PRODUCT = 0x05AC, 0x12A8
GET_MODE, SET_MODE, MODE_CARPLAY = 0x45, 0x52, 4
MUX_OUT, MUX_IN, NCM_NOTIFY, NCM_IN, NCM_OUT = 0x04, 0x85, 0x86, 0x87, 0x08
CAR_MAC = "02:00:00:00:1f:01"
PHONE_MAC = "02:00:00:00:1f:02"
NTB_MAX = 16384


def interface(number, alt, kind, *endpoints):
    d = struct.pack("<9B", 9, 4, number, alt, len(endpoints), *kind, 0)
    for address, attributes, size, interval in endpoints:
        d += struct.pack("<BBBBHB", 7, 5, address, attributes, size, interval)
    return d


PTP = interface(0, 0, (6, 1, 1), (0x81, 2, 512, 0), (0x02, 2, 512, 0), (0x83, 3, 64, 10))
MUX = interface(1, 0, (0xFF, 0xFE, 2), (MUX_OUT, 2, 512, 0), (MUX_IN, 2, 512, 0))
NCM_COMM = interface(2, 0, (2, 13, 0), (NCM_NOTIFY, 3, 16, 8))
NCM_COMM = NCM_COMM[:9] + struct.pack("<BBBH", 5, 0x24, 0, 0x0110) + struct.pack("<5B", 5, 0x24, 6, 2, 3) + \
    struct.pack("<BBBBIHHB", 13, 0x24, 15, 4, 0, 1514, 0, 0) + struct.pack("<BBBHB", 6, 0x24, 26, 0x0100, 0) + NCM_COMM[9:]
NCM_DATA = interface(3, 0, (10, 0, 1)) + interface(3, 1, (10, 0, 1), (NCM_IN, 2, 512, 0), (NCM_OUT, 2, 512, 0))


def configuration(value, interfaces, *parts):
    body = b"".join(parts)
    return struct.pack("<BBHBBBBB", 9, 2, 9 + len(body), interfaces, value, 0, 0xC0, 250) + body


NORMAL = [configuration(1, 1, PTP), configuration(2, 2, PTP, MUX)]
CARPLAY = NORMAL + [configuration(3, 4, PTP, MUX, NCM_COMM, NCM_DATA)]


def ep_index(address):
    return (address & 0x80) >> 3 | address & 15


class Device:
    def __init__(self, path, serial, log):
        self.log = log
        self.strings = [None, "Apple Inc.", "iPhone", serial, CAR_MAC.replace(":", "").upper()]
        self.carplay = False
        self.lock = threading.RLock()
        self.sock = socket.socket(socket.AF_UNIX)
        self.sock.connect(path)
        self.reset()
        self.mux_data = self.ncm_data = self.detached = lambda *a: None
        self.send(HELLO, 0, b"simulated iPhone".ljust(64, b"\0") + struct.pack("<I", CAPS))

    def reset(self):
        self.config = 0
        self.alt = {}
        self.wanted = collections.defaultdict(collections.deque)
        self.ready = collections.defaultdict(collections.deque)

    def configs(self):
        return CARPLAY if self.carplay else NORMAL

    def send(self, kind, ident, payload=b""):
        with self.lock:
            self.sock.sendall(struct.pack("<III", kind, len(payload), ident) + payload)

    def attach(self):
        self.reset()
        self.describe()
        self.send(CONNECT, 0, struct.pack("<BBBBHHH", 2, 0, 0, 0, VENDOR, PRODUCT, 0x1000))
        self.log("usb", "plugged in, %s" % ("CarPlay mode" if self.carplay else "normal mode"))

    def detach(self):
        self.send(DISCONNECT, 0)
        self.detached()

    def describe(self):
        interfaces, types, sizes, owners, intervals = [], [255] * 32, [0] * 32, [0] * 32, [0] * 32
        types[0] = types[16] = 0
        sizes[0] = sizes[16] = 64
        data = self.configs()[max(self.config, 1) - 1]
        at, chosen = 0, False
        while at < len(data):
            d = data[at:at + data[at]]
            if d[1] == 4:
                chosen = self.alt.get(d[2], 0) == d[3]
                number = d[2]
                if chosen:
                    interfaces.append((d[2], d[5], d[6], d[7]))
            elif d[1] == 5 and chosen:
                i = ep_index(d[2])
                types[i], sizes[i], owners[i], intervals[i] = d[3] & 3, d[4] | d[5] << 8, number, d[6]
            at += data[at]
        columns = [bytes(x).ljust(32, b"\0") for x in zip(*interfaces)]
        self.send(EP_INFO, 0, bytes(types) + bytes(intervals) + bytes(owners) + struct.pack("<32H", *sizes))
        self.send(INTERFACE_INFO, 0, struct.pack("<I", len(interfaces)) + b"".join(columns))

    def run(self):
        f = self.sock.makefile("rb")
        try:
            while head := f.read(12):
                kind, size, ident = struct.unpack("<III", head)
                self.packet(kind, ident, f.read(size))
        except (ConnectionError, struct.error):
            pass
        self.log("usb", "the emulator closed the USB connection")
        self.detached()

    def packet(self, kind, ident, p):
        if kind == HELLO:
            self.attach()
        elif kind == RESET:
            self.log("usb", "bus reset", quiet=True)
        elif kind == SET_CONFIG:
            self.reset()
            self.config = p[0]
            self.describe()
            self.send(CONFIG_STATUS, ident, bytes([OK, self.config]))
            self.log("usb", "configuration %d" % self.config)
        elif kind == GET_CONFIG:
            self.send(CONFIG_STATUS, ident, bytes([OK, self.config]))
        elif kind == SET_ALT:
            self.alt[p[0]] = p[1]
            self.describe()
            self.send(ALT_STATUS, ident, bytes([OK, p[0], p[1]]))
            self.log("usb", "interface %d alternate %d" % (p[0], p[1]))
        elif kind == GET_ALT:
            self.send(ALT_STATUS, ident, bytes([OK, p[0], self.alt.get(p[0], 0)]))
        elif kind == START_INTERRUPT:
            self.send(INTERRUPT_STATUS, ident, bytes([OK, p[0]]))
            if p[0] == NCM_NOTIFY:
                self.send(INTERRUPT, 0, struct.pack("<BBH", p[0], OK, 8) + struct.pack("<BBHHH", 0xA1, 0, 1, 2, 0))
        elif kind == STOP_INTERRUPT:
            self.send(INTERRUPT_STATUS, ident, bytes([OK, p[0]]))
        elif kind == CANCEL:
            self.cancel(ident)
        elif kind == CONTROL:
            self.control(ident, p)
        elif kind == BULK:
            self.bulk(ident, p)

    def cancel(self, ident):
        with self.lock:
            for endpoint, asked in self.wanted.items():
                for item in asked:
                    if item[0] == ident:
                        asked.remove(item)
                        self.send(BULK, ident, struct.pack("<BBHI", endpoint, CANCELLED, 0, 0))
                        return

    def bulk(self, ident, p):
        endpoint, _, length, _ = struct.unpack_from("<BBHI", p)
        if endpoint & 0x80:
            with self.lock:
                self.wanted[endpoint].append((ident, length))
                self.pump(endpoint)
            return
        self.send(BULK, ident, struct.pack("<BBHI", endpoint, OK, length, 0))
        if endpoint == MUX_OUT:
            self.mux_data(p[8:])
        elif endpoint == NCM_OUT:
            self.ncm_data(p[8:])

    def write(self, endpoint, data):
        with self.lock:
            self.ready[endpoint].append(memoryview(data))
            self.pump(endpoint)

    def pump(self, endpoint):
        asked, ready = self.wanted[endpoint], self.ready[endpoint]
        while asked and ready:
            ident, length = asked.popleft()
            piece = ready[0][:length]
            self.send(BULK, ident, struct.pack("<BBHI", endpoint, OK, len(piece), 0) + bytes(piece))
            if len(piece) == len(ready[0]):
                ready.popleft()
            else:
                ready[0] = ready[0][length:]

    def control(self, ident, p):
        endpoint, request, kind, _, value, index, length = struct.unpack_from("<BBBBHHH", p)
        answer = self.answer(kind, request, value, index, length)
        status = STALL if answer is None else OK
        answer = (answer or b"")[:length]
        size = len(answer) if kind & 0x80 else length
        self.send(CONTROL, ident, struct.pack("<BBBBHHH", endpoint, request, kind, status, value, index, size) + answer)
        if kind == 0xC0 and request == SET_MODE and index == MODE_CARPLAY and not self.carplay:
            threading.Thread(target=self.enter_carplay, daemon=True).start()

    def enter_carplay(self):
        self.log("usb", "asked for CarPlay mode, plugging in again")
        time.sleep(0.3)
        self.detach()
        self.carplay = True
        time.sleep(1)
        self.attach()

    def answer(self, kind, request, value, index, length):
        if kind == 0x80 and request == 6:
            return self.descriptor(value >> 8, value & 255)
        if kind == 0x80 and request == 0:
            return b"\1\0"
        if kind in (0x81, 0x82) and request == 0:
            return b"\0\0"
        if kind in (0x00, 0x01, 0x02):
            return b""
        if kind == 0xC0 and request == GET_MODE:
            return bytes([6 if self.carplay else 3, 3, 3, 0])
        if kind == 0xC0 and request == SET_MODE:
            return b"\0"
        if kind == 0xA1 and request == 0x80:
            return struct.pack("<HHIHHHHIHHHH", 28, 1, NTB_MAX, 4, 0, 4, 0, NTB_MAX, 4, 0, 4, 0)
        if kind == 0xA1 and request == 0x85:
            return struct.pack("<I", NTB_MAX)
        if kind == 0x21 and request in (0x43, 0x84, 0x86, 0x8A):
            return b""
        self.log("usb", "control request %02x/%02x value %04x index %04x refused" % (kind, request, value, index))
        return None

    def descriptor(self, kind, index):
        configs = self.configs()
        if kind == 1:
            return struct.pack("<BBHBBBBHHHBBBB", 18, 1, 0x200, 0, 0, 0, 64, VENDOR, PRODUCT, 0x1000, 1, 2, 3, len(configs))
        if kind == 2 and index < len(configs):
            return configs[index]
        if kind == 3 and index == 0:
            return b"\4\3\x09\4"
        if kind == 3 and index < len(self.strings):
            text = self.strings[index].encode("utf-16-le")
            return bytes([2 + len(text), 3]) + text
        if kind == 6:
            return struct.pack("<BBHBBBBBB", 10, 6, 0x200, 0, 0, 0, 64, len(configs), 0)
        return None


class Ncm:
    def __init__(self, device, log):
        self.device, self.log = device, log
        self.partial = b""
        self.sequence = 0
        self.fd = os.open("/dev/net/tun", os.O_RDWR)
        fcntl.ioctl(self.fd, 0x400454CA, struct.pack("16sH22x", b"iphone0", 0x1002))
        for command in (["address", PHONE_MAC], ["mtu", "1500"], ["up"]):
            subprocess.run(["ip", "link", "set", "dev", "iphone0", *command], check=True)
        subprocess.run(["ip", "link", "set", "dev", "lo", "up"], check=True)
        device.ncm_data = self.input
        threading.Thread(target=self.output, daemon=True).start()

    def output(self):
        while True:
            frame = os.read(self.fd, 2048)
            if not self.device.alt.get(3):
                continue
            at = 28
            block = at + len(frame)
            block += -block % 4
            if block % 512 == 0:
                block += 4
            head = struct.pack("<4sHHHH", b"NCMH", 12, self.sequence, block, 12)
            table = struct.pack("<4sHHHHHH", b"NCM0", 16, 0, at, len(frame), 0, 0)
            self.sequence = self.sequence + 1 & 0xFFFF
            self.device.write(NCM_IN, (head + table + frame).ljust(block, b"\0"))

    def input(self, data):
        self.partial += data
        while len(self.partial) >= 12:
            if self.partial[:4] != b"NCMH":
                self.log("ncm", "the car sent %d bytes that are not an NTB" % len(self.partial))
                self.partial = b""
                return
            size, table = struct.unpack_from("<HH", self.partial, 8)
            if len(self.partial) < size:
                return
            block, self.partial = self.partial[:size], self.partial[size:]
            while table:
                length, following = struct.unpack_from("<HH", block, table + 4)
                for at in range(table + 8, table + length, 4):
                    start, size = struct.unpack_from("<HH", block, at)
                    if not start or not size:
                        break
                    os.write(self.fd, block[start:start + size])
                table = following


class MuxStream:
    WINDOW = 1 << 17

    def __init__(self, mux, car_port, port, seq, window):
        self.mux, self.car_port, self.port = mux, car_port, port
        self.sent, self.received = 1, seq + 1
        self.acked, self.window = 1, window
        self.data = queue.Queue()
        self.change = threading.Condition()
        self.open = True
        self.rest = b""

    def packet(self, flags, data=b""):
        self.mux.tcp(self.port, self.car_port, self.sent, self.received, flags, data)

    def input(self, seq, ack, flags, window, data):
        with self.change:
            self.acked, self.window = ack, window
            if flags != 0x10:
                self.open = False
                self.data.put(b"")
            self.change.notify_all()
        if data and self.open:
            self.received = self.received + len(data) & 0xFFFFFFFF
            self.data.put(data)
            self.packet(0x10)

    def recv(self, size):
        if not self.rest:
            if not self.open and self.data.empty():
                return b""
            self.rest = self.data.get()
        out, self.rest = self.rest[:size], self.rest[size:]
        return out

    def sendall(self, data):
        while data:
            with self.change:
                while self.open and self.sent - self.acked >= self.window:
                    self.change.wait()
                if not self.open:
                    raise ConnectionError("the car closed port %d" % self.port)
                size = min(32768, self.window - (self.sent - self.acked))
                self.packet(0x10, data[:size])
                self.sent += len(data[:size])
            data = data[size:]

    def close(self):
        if self.open:
            self.open = False
            self.packet(4)
        self.data.put(b"")


class Mux:
    def __init__(self, device, log):
        self.device, self.log = device, log
        self.services = {}
        self.lock = threading.Lock()
        self.drop()
        device.mux_data = self.input
        device.detached = self.drop

    def drop(self):
        for stream in getattr(self, "streams", {}).values():
            stream.open = False
            stream.data.put(b"")
            with stream.change:
                stream.change.notify_all()
        self.partial = b""
        self.streams = {}
        self.sent = self.received = 0

    def close(self):
        for stream in list(self.streams.values()):
            stream.close()

    def packet(self, protocol, body):
        with self.lock:
            if protocol == 0:
                head = struct.pack(">II", 0, 8 + len(body))
            else:
                head = struct.pack(">IIIHH", protocol, 16 + len(body), 0xFACEFACE, self.sent, self.received)
                self.sent = self.sent + 1 & 0xFFFF
            self.device.write(MUX_IN, head + body)

    def tcp(self, source, target, seq, ack, flags, data):
        self.packet(6, struct.pack(">HHIIBBHHH", source, target, seq & 0xFFFFFFFF, ack & 0xFFFFFFFF, 0x50, flags,
                                   MuxStream.WINDOW >> 8, 0, 0) + data)

    def input(self, data):
        self.partial += data
        while len(self.partial) >= 8:
            protocol, size = struct.unpack_from(">II", self.partial)
            if size < 8 or size > 1 << 20:
                self.log("usbmux", "bad packet length %d" % size)
                self.partial = b""
                return
            if len(self.partial) < size:
                return
            p, self.partial = self.partial[:size], self.partial[size:]
            if protocol == 0:
                self.log("usbmux", "the car speaks version %d.%d" % struct.unpack_from(">II", p, 8))
                self.packet(0, struct.pack(">III", 2, 0, 0))
            elif protocol == 2:
                self.sent, self.received = 0, 0
            elif protocol == 6:
                self.received = struct.unpack_from(">H", p, 12)[0]
                self.segment(p[16:])

    def segment(self, p):
        source, target, seq, ack, offset, flags, window = struct.unpack_from(">HHIIBBH", p)
        data = p[(offset >> 4) * 4:]
        key = source, target
        if flags == 2:
            service = self.services.get(target)
            if not service:
                self.log("usbmux", "port %d refused" % target)
                self.tcp(target, source, 0, seq + 1, 4, b"")
                return
            stream = self.streams[key] = MuxStream(self, source, target, seq, window << 8)
            self.tcp(target, source, 0, seq + 1, 0x12, b"")
            threading.Thread(target=self.serve, args=(service, stream, key), daemon=True).start()
        elif key in self.streams:
            self.streams[key].input(seq, ack, flags, window << 8, data)
        elif not flags & 4:
            self.tcp(target, source, ack, seq, 4, b"")

    def serve(self, service, stream, key):
        try:
            service(stream)
        except (ConnectionError, EOFError) as e:
            self.log("usbmux", "port %d: %s" % (key[1], e or "closed"), quiet=True)
        stream.close()
        self.streams.pop(key, None)

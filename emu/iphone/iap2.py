import secrets
import struct
import threading
import time

from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.primitives.asymmetric import ec, utils
from cryptography.hazmat.primitives.serialization import pkcs7

MARKER = bytes.fromhex("ff550200ee10")
SYN, ACK, EAK, RST = 0x80, 0x40, 0x20, 0x10
CONTROL = 0


def checksum(data):
    return -sum(data) & 255


def param(ident, value=b""):
    if isinstance(value, str):
        value = value.encode() + b"\0"
    elif isinstance(value, list):
        value = b"".join(value)
    return struct.pack(">HH", 4 + len(value), ident) + value


def params(body):
    found = []
    while len(body) >= 4:
        size, ident = struct.unpack_from(">HH", body)
        if size < 4 or size > len(body):
            raise ValueError("a parameter is %d bytes long, %d are left" % (size, len(body)))
        found.append((ident, body[4:size]))
        body = body[size:]
    return found


def text(value):
    return value.rstrip(b"\0").decode("utf-8", "replace")


def check_signature(certificates, digest, signature):
    try:
        found = pkcs7.load_der_pkcs7_certificates(certificates)
    except ValueError:
        found = pkcs7.load_pem_pkcs7_certificates(certificates)
    r, s = (int.from_bytes(signature[i:i + 32], "big") for i in (0, 32))
    for certificate in found:
        key = certificate.public_key()
        if isinstance(key, ec.EllipticCurvePublicKey):
            try:
                key.verify(utils.encode_dss_signature(r, s), digest, ec.ECDSA(utils.Prehashed(hashes.SHA256())))
                return True
            except Exception:
                continue
    return False


class Iap2:
    def __init__(self, stream, track, log, started, location):
        self.stream, self.track, self.log, self.started, self.location = stream, track, log, started, location
        self.lock = threading.Lock()
        self.seq, self.seen = 41, 0
        self.up = False
        self.control = None
        self.frames = b""
        self.guided = lambda: None
        self.positions = 0

    def packet(self, control, session=0, payload=None):
        with self.lock:
            if payload is not None and not control & SYN:
                self.seq = self.seq + 1 & 255
            size = 9 if payload is None else 10 + len(payload)
            head = struct.pack(">HHBBBB", 0xFF5A, size, control, self.seq, self.seen, session)
            self.stream.sendall(head + bytes([checksum(head)]) +
                                (b"" if payload is None else payload + bytes([checksum(payload)])))

    def message(self, ident, *body):
        body = b"".join(body)
        self.packet(ACK, self.control, struct.pack(">HHH", 0x4040, 6 + len(body), ident) + body)

    def run(self):
        data = b""
        self.stream.sendall(MARKER)
        while piece := self.stream.recv(65536):
            data += piece
            while True:
                if data.startswith(MARKER):
                    data = data[6:]
                    continue
                if len(data) < 9:
                    break
                if data[:2] != b"\xff\x5a" or sum(data[:9]) & 255:
                    self.log("iap2", "skipped a byte that starts no packet: %02x" % data[0])
                    data = data[1:]
                    continue
                size = int.from_bytes(data[2:4], "big")
                if len(data) < size:
                    break
                self.link(data[4], data[5], data[7], data[9:size - 1] if size > 9 else None)
                data = data[size:]
        self.log("iap2", "closed by the car")

    def link(self, control, seq, session, payload):
        if control & RST:
            self.log("iap2", "the car reset the link")
        elif control & SYN:
            self.seen = seq
            for at in range(10, len(payload) - 2, 3):
                if payload[at + 1] == CONTROL:
                    self.control = payload[at]
            self.packet(SYN | ACK, 0, payload)
        elif payload is None:
            if not self.up:
                self.up = True
                self.log("iap2", "link up")
                self.message(0x1D00)
        elif control == ACK:
            self.seen = seq
            self.packet(ACK)
            if session == self.control:
                self.frames += payload
                while len(self.frames) >= 6:
                    size, ident = struct.unpack_from(">HH", self.frames, 2)
                    if len(self.frames) < size:
                        break
                    body, self.frames = self.frames[6:size], self.frames[size:]
                    self.receive(ident, body)

    def receive(self, ident, body):
        found = params(body)
        first = dict(reversed(found))
        if ident == 0x1D01:
            self.log("iap2", "car: name %r, model %r, maker %r" % tuple(text(first.get(i, b"")) for i in (0, 1, 2)))
            self.message(0x1D02)
            self.message(0xAA00)
        elif ident == 0xAA01:
            self.certificates = first[0]
            self.challenge = secrets.token_bytes(32)
            self.message(0xAA02, param(0, self.challenge))
        elif ident == 0xAA03:
            good = check_signature(self.certificates, self.challenge, first[0])
            self.log("iap2", "signature %s the certificate" % ("fits" if good else "DOES NOT FIT"))
            self.message(0xAA05 if good else 0xAA04)
            if good:
                self.message(0x4300, param(0, [param(0, b"\1")]))
        elif ident == 0x5000:
            self.now_playing()
        elif ident == 0x5200:
            self.guided()
        elif ident == 0x4301:
            addresses = [text(v) for i, v in params(first[0]) if i == 0]
            port = int.from_bytes(first[2], "big")
            self.log("iap2", "CarPlay start: port %d, version %s" % (port, text(first.get(5, b""))))
            if self.location:
                self.message(0xFFFA, param(1), param(2))
            self.started(addresses, port)
        elif ident == 0xFFFB:
            self.positions += 1
            self.log("iap2", "position: %s" % text(first[0]).strip(), quiet=self.positions > 2)
        else:
            self.log("iap2", "message %04x, %d bytes" % (ident, len(body)))

    def guide(self, state, turn=None, side=0, metres=0, road="", left=0, seconds=0):
        if turn is not None:
            self.turn = getattr(self, "turn", -1) + 1
            self.message(0x5202, param(0, b"\0\x2a"), param(1, struct.pack(">H", self.turn)), param(3, bytes([turn])),
                         param(4, road), param(8, bytes([side])))
        where = [param(3, "Test road"), param(6, struct.pack(">Q", seconds)), param(7, struct.pack(">I", left)),
                 param(10, struct.pack(">I", metres)), param(13, struct.pack(">H", getattr(self, "turn", 0)))]
        self.message(0x5201, param(0, b"\0\x2a"), param(1, bytes([state])), *(where if state else ()))

    def now_playing(self):
        t = self.track
        item = [param(1, t.title), param(4, struct.pack(">I", t.length * 1000)), param(6, t.album), param(12, t.artist)]
        state = [param(0, bytes([1 if t.playing else 2])), param(1, struct.pack(">I", int(t.position() * 1000))),
                 param(7, "Music")]
        self.message(0x5001, param(0, item), param(1, state))


class Track:
    NAMES = ("First tone", "Second tone", "Third tone", "Fourth tone")

    def __init__(self):
        self.number, self.playing, self.start, self.held = 0, True, time.monotonic(), 0
        self.album, self.artist, self.length = "Test album", "Simulated iPhone", 200

    title = property(lambda self: self.NAMES[self.number % len(self.NAMES)])
    pitch = property(lambda self: 440 * (1 + self.number % len(self.NAMES) / 2))

    def position(self):
        return min(self.length, self.held + (time.monotonic() - self.start if self.playing else 0))

    def skip(self, by):
        self.number += by
        self.held, self.start = 0, time.monotonic()

    def seek(self, to):
        self.held, self.start = to, time.monotonic()

    def play(self, on):
        self.held, self.start, self.playing = self.position(), time.monotonic(), on

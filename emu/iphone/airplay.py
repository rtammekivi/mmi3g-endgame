import array
import hashlib
import math
import plistlib
import queue
import re
import secrets
import socket
import struct
import threading
import time
import uuid
import wave

from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.primitives.asymmetric import ed25519, x25519
from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes
from cryptography.hazmat.primitives.ciphers.aead import ChaCha20Poly1305
from cryptography.hazmat.primitives.kdf.hkdf import HKDF

from iap2 import check_signature

N = int("""FFFFFFFFFFFFFFFFC90FDAA22168C234C4C6628B80DC1CD129024E088A67CC74020BBEA63B139B22514A08798E3404DDEF9519B3CD3A431B
302B0A6DF25F14374FE1356D6D51C245E485B576625E7EC6F44C42E9A637ED6B0BFF5CB6F406B7EDEE386BFB5A899FA5AE9F24117C4B1FE649286651
ECE45B3DC2007CB8A163BF0598DA48361C55D39A69163FA8FD24CF5F83655D23DCA3AD961C62F356208552BB9ED529077096966D670C354E4ABC9804
F1746C08CA18217C32905E462E36CE3BE39E772C180E86039B2783A2EC07A28FB5C55DF06F4C52C9DE2BCBF6955817183995497CEA956AE515D22618
98FA051015728E5A8AAAC42DAD33170D04507A33A85521ABDF1CBA64ECFB850458DBEF0A8AEA71575D060C7DB3970F85A6E1E4C7ABF5AE8CDB0933D7
1E8C94E04A25619DCEE3D2261AD2EE6BF12FFA06D98A0864D87602733EC86A64521F2B18177B200CBBE117577A615D6C770988C0BAD946E208E24FA0
74E5AB3143DB5BFCE0FD108E4B82D120A93AD2CAFFFFFFFFFFFFFFFF""".replace("\n", ""), 16)
SCREEN, MUSIC = 110, 102
ENCRYPTED, STATE, ERROR, SIGNATURE, PUBLIC, PROOF, SALT, NAME = 5, 6, 7, 10, 3, 4, 2, 1
RATE, SAMPLES = 48000, 352
KEYS = ("select", "home", "back")
MEDIA = ("-", "play", "pause", "play/pause", "next", "previous", "?")


def sha512(*parts):
    return hashlib.sha512(b"".join(parts)).digest()


def minimal(x):
    return x.to_bytes((x.bit_length() + 7) // 8 or 1, "big")


def hkdf(secret, salt, info):
    return HKDF(hashes.SHA512(), 32, salt.encode(), info.encode()).derive(secret)


def nonce(value):
    return value.rjust(12, b"\0") if isinstance(value, bytes) else bytes(4) + struct.pack("<Q", value)


def tlv(*items):
    out = b""
    for kind, value in items:
        for at in range(0, len(value) or 1, 255):
            out += bytes([kind, len(value[at:at + 255])]) + value[at:at + 255]
    return out


def untlv(data):
    out, last = {}, (None, 0)
    while data:
        kind, size = data[0], data[1]
        out[kind] = (out[kind] if last == (kind, 255) else b"") + data[2:2 + size]
        last, data = (kind, size), data[2 + size:]
    return out


class Channel:
    def __init__(self, sock):
        self.sock = sock
        self.keys = None
        self.sealed = self.plain = b""
        self.lock = threading.Lock()

    def encrypt(self, read, write):
        self.keys = ChaCha20Poly1305(read), ChaCha20Poly1305(write)
        self.counters = [0, 0]

    def send(self, data):
        with self.lock:
            if self.keys:
                out = b""
                for at in range(0, len(data), 1024):
                    piece = data[at:at + 1024]
                    size = struct.pack("<H", len(piece))
                    out += size + self.keys[1].encrypt(nonce(self.counters[1]), piece, size)
                    self.counters[1] += 1
                data = out
            self.sock.sendall(data)

    def more(self):
        data = self.sock.recv(65536)
        if not data:
            raise EOFError("the car closed the connection")
        if not self.keys:
            self.plain += data
            return
        self.sealed += data
        while len(self.sealed) >= 2:
            size = struct.unpack_from("<H", self.sealed)[0]
            if len(self.sealed) < size + 18:
                break
            self.plain += self.keys[0].decrypt(nonce(self.counters[0]), self.sealed[2:size + 18], self.sealed[:2])
            self.counters[0] += 1
            self.sealed = self.sealed[size + 18:]

    def receive(self):
        while b"\r\n\r\n" not in self.plain:
            self.more()
        head, _, rest = self.plain.partition(b"\r\n\r\n")
        lines = head.decode("latin1").split("\r\n")
        headers = {k.strip().lower(): v.strip() for k, _, v in (line.partition(":") for line in lines[1:])}
        size = int(headers.get("content-length", 0))
        self.plain = rest
        while len(self.plain) < size:
            self.more()
        body, self.plain = self.plain[:size], self.plain[size:]
        return lines[0].split(" ", 2), headers, body


def ntp(seconds=None):
    return int(((time.time() if seconds is None else seconds) + 2208988800) * (1 << 32)) & 0xFFFFFFFFFFFFFFFF


class Phone:
    def __init__(self, identity, track, scenes, options, log):
        self.identity, self.track, self.scenes, self.options, self.log = identity, track, scenes, options, log
        self.changed = self.running = lambda: None
        self.stopping = threading.Event()
        self.jobs = queue.Queue()
        self.cseq = 0
        self.lock = threading.Lock()
        self.key_frame = threading.Event()
        self.screen = None
        self.sent = {"pictures": 0, "picture bytes": 0, "largest picture": 0, "sound packets": 0, "keys": 0}

    def connect(self, addresses, port):
        index = socket.if_nametoindex("iphone0")
        for attempt in range(20):
            for address in addresses:
                sock = socket.socket(socket.AF_INET6 if ":" in address else socket.AF_INET, socket.SOCK_STREAM)
                try:
                    sock.settimeout(5)
                    self.peer = (address.split("%")[0], port, 0, index) if ":" in address else (address, port)
                    sock.connect(self.peer)
                    sock.settimeout(None)
                    sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
                    return sock
                except OSError as e:
                    self.log("airplay", "connecting: %s" % e, quiet=attempt > 0)
                    sock.close()
            time.sleep(0.5)
        raise ConnectionError("the car's AirPlay port does not answer")

    def to(self, port):
        return self.peer[:1] + (port,) + self.peer[2:]

    def udp(self):
        sock = socket.socket(socket.AF_INET6, socket.SOCK_DGRAM)
        sock.bind(("::", 0))
        return sock

    def run(self, addresses, port):
        try:
            self.session(addresses, port)
        except (OSError, EOFError) as e:
            if not self.stopping.is_set():
                self.log("airplay", "session ended: %s" % e)
        finally:
            self.stop()

    def stop(self):
        self.stopping.set()
        self.key_frame.set()
        self.jobs.put(None)
        for name in ("sock", "events"):
            if hasattr(self, name):
                try:
                    getattr(self, name).shutdown(socket.SHUT_RDWR)
                except OSError:
                    pass

    def session(self, addresses, port):
        self.sock = self.connect(addresses, port)
        self.control = Channel(self.sock)
        self.pair()
        self.authenticate()
        info = plistlib.loads(self.request("GET", "/info"))
        self.describe(info)
        clock = self.udp()
        threading.Thread(target=self.timing, args=(clock,), daemon=True).start()
        reply = self.setup({"name": "Simulated iPhone", "deviceID": "02:00:00:00:1F:02", "macAddress": "02:00:00:00:1F:02",
                            "model": "iPhone14,7", "osVersion": self.options.ios, "sourceVersion": "920.9.1",
                            "timingPort": clock.getsockname()[1], "keepAliveLowPower": True,
                            "features": ["iAPChannel", "viewAreas"]})
        self.events = socket.create_connection(self.to(reply["eventPort"])[:2] if len(self.peer) == 2 else
                                               self.scoped(reply["eventPort"]))
        event = Channel(self.events)
        event.encrypt(hkdf(self.shared, "Events-Salt", "Events-Write-Encryption-Key"),
                      hkdf(self.shared, "Events-Salt", "Events-Read-Encryption-Key"))
        threading.Thread(target=self.listen, args=(event,), daemon=True).start()
        self.request("RECORD", self.url)
        self.log("airplay", "session running")
        self.modes(1)
        self.open_screen()
        self.open_music()
        threading.Thread(target=self.feedback, daemon=True).start()
        self.running()
        while job := self.jobs.get():
            job()

    def scoped(self, port):
        return "%s%%iphone0" % self.peer[0], port

    def request(self, method, path, body=b"", kind="application/x-apple-binary-plist"):
        with self.lock:
            self.cseq += 1
            head = "%s %s RTSP/1.0\r\nCSeq: %d\r\nUser-Agent: AirPlay/920.9.1\r\nContent-Length: %d\r\n" % (
                method, path, self.cseq, len(body))
            self.control.send((head + ("Content-Type: %s\r\n" % kind if body else "") + "\r\n").encode() + body)
            start, _, answer = self.control.receive()
        if start[1] != "200":
            raise ConnectionError("%s %s: the car answers %s" % (method, path, " ".join(start[1:])))
        return answer

    def setup(self, body):
        return plistlib.loads(self.request("SETUP", self.url, plistlib.dumps(body, fmt=plistlib.FMT_BINARY)))

    def command(self, kind, **values):
        self.request("POST", "/command", plistlib.dumps({"type": kind, "params": values}, fmt=plistlib.FMT_BINARY))

    def pair(self):
        self.url = "rtsp://iphone/%d" % secrets.randbits(40)
        began = time.monotonic()

        def ask(path, *items):
            answer = untlv(self.request("POST", path, tlv(*items), "application/pairing+tlv8"))
            if ERROR in answer:
                raise ConnectionError("%s: the car answers error %d" % (path, answer[ERROR][0]))
            return answer

        answer = ask("/pair-setup", (STATE, b"\1"), (0, b"\0"))
        salt, b = answer[SALT], int.from_bytes(answer[PUBLIC], "big")
        a = secrets.randbits(256)
        public = pow(5, a, N)
        u = int.from_bytes(sha512(public.to_bytes(384, "big"), b.to_bytes(384, "big")), "big")
        k = int.from_bytes(sha512(minimal(N), (5).to_bytes(384, "big")), "big")
        x = int.from_bytes(sha512(salt, sha512(b"Pair-Setup:3939")), "big")
        key = sha512(minimal(pow(b - k * pow(5, x, N), a + u * x, N)))
        mixed = bytes(p ^ q for p, q in zip(sha512(minimal(N)), sha512(b"\5")))
        proof = sha512(mixed, sha512(b"Pair-Setup"), salt, minimal(public), minimal(b), key)
        answer = ask("/pair-setup", (STATE, b"\3"), (PUBLIC, minimal(public)), (PROOF, proof))
        if answer[PROOF] != sha512(minimal(public), proof, key):
            raise ConnectionError("pair-setup: the car's proof is wrong")
        me = self.identity.data["airplay_id"].encode()
        signing = self.identity.signing
        mine = signing.public_key().public_bytes_raw()
        signed = signing.sign(hkdf(key, "Pair-Setup-Controller-Sign-Salt", "Pair-Setup-Controller-Sign-Info") + me + mine)
        box = ChaCha20Poly1305(hkdf(key, "Pair-Setup-Encrypt-Salt", "Pair-Setup-Encrypt-Info"))
        sealed = box.encrypt(nonce(b"PS-Msg05"), tlv((NAME, me), (PUBLIC, mine), (SIGNATURE, signed)), None)
        answer = ask("/pair-setup", (STATE, b"\5"), (ENCRYPTED, sealed))
        car = untlv(box.decrypt(nonce(b"PS-Msg06"), answer[ENCRYPTED], None))
        known = ed25519.Ed25519PublicKey.from_public_bytes(car[PUBLIC])
        known.verify(car[SIGNATURE], hkdf(key, "Pair-Setup-Accessory-Sign-Salt", "Pair-Setup-Accessory-Sign-Info") +
                     car[NAME] + car[PUBLIC])

        secret = x25519.X25519PrivateKey.generate()
        mine = secret.public_key().public_bytes_raw()
        answer = ask("/pair-verify", (STATE, b"\1"), (PUBLIC, mine))
        self.shared = secret.exchange(x25519.X25519PublicKey.from_public_bytes(answer[PUBLIC]))
        box = ChaCha20Poly1305(hkdf(self.shared, "Pair-Verify-Encrypt-Salt", "Pair-Verify-Encrypt-Info"))
        car = untlv(box.decrypt(nonce(b"PV-Msg02"), answer[ENCRYPTED], None))
        known.verify(car[SIGNATURE], answer[PUBLIC] + car[NAME] + mine)
        sealed = box.encrypt(nonce(b"PV-Msg03"), tlv((NAME, me), (SIGNATURE, signing.sign(mine + me + answer[PUBLIC]))), None)
        ask("/pair-verify", (STATE, b"\3"), (ENCRYPTED, sealed))
        self.control.encrypt(hkdf(self.shared, "Control-Salt", "Control-Read-Encryption-Key"),
                             hkdf(self.shared, "Control-Salt", "Control-Write-Encryption-Key"))
        self.log("airplay", "paired in %.1f s" % (time.monotonic() - began))

    def authenticate(self):
        secret = x25519.X25519PrivateKey.generate()
        mine = secret.public_key().public_bytes_raw()
        answer = self.request("POST", "/auth-setup", b"\1" + mine, "application/octet-stream")
        theirs, rest = answer[:32], answer[32:]
        size = int.from_bytes(rest[:4], "big")
        certificates, signature = rest[4:4 + size], rest[8 + size:]
        shared = secret.exchange(x25519.X25519PublicKey.from_public_bytes(theirs))
        key, start = (hashlib.sha1(name + shared).digest()[:16] for name in (b"AES-KEY", b"AES-IV"))
        opened = Cipher(algorithms.AES(key), modes.CTR(start)).decryptor().update(signature)
        good = check_signature(certificates, hashlib.sha256(theirs + mine).digest(), opened)
        self.log("airplay", "signature %s the certificate" % ("fits" if good else "DOES NOT FIT"))
        if not good:
            raise ConnectionError("auth-setup failed")

    def describe(self, info):
        display = info["displays"][0]
        self.log("airplay", "car: %s %s, screen %sx%s at %s" % (info.get("manufacturer"), info.get("model"),
                 display.get("widthPixels"), display.get("heightPixels"), display.get("maxFPS")))
        icons = info.get("oemIcons", [])
        self.log("airplay", "icon: %s" % (", ".join("%r %dx%d, %d bytes" % (info.get("oemIconLabel"), i["widthPixels"],
                 i["heightPixels"], len(i["imageData"])) for i in icons) or "NONE, the tile is blank"))
        for icon in icons:
            with open("%s/icon%d.png" % (self.options.state, icon["widthPixels"]), "wb") as f:
                f.write(icon["imageData"])
        self.devices = {}
        for device in info.get("hidDevices", []):
            head = device["hidDescriptor"][:4]
            kind = {b"\5\1\x09\x08": "knob", b"\5\x0c\x09\1": "media", b"\5\x0b\x09\7": "telephone"}.get(head, "other")
            self.devices[device["uuid"]] = kind
        self.log("airplay", "input devices: %s" % ", ".join(self.devices.values()))

    def timing(self, sock):
        while not self.stopping.is_set():
            data, sender = sock.recvfrom(2048)
            if len(data) >= 32 and data[1] == 210:
                now = struct.pack(">Q", ntp())
                sock.sendto(bytes([0x80, 211, 0, 7, 0, 0, 0, 0]) + data[24:32] + now + now, sender)

    def feedback(self):
        while not self.stopping.wait(2):
            try:
                self.request("POST", "/feedback")
            except (OSError, EOFError) as e:
                self.log("airplay", "feedback: %s" % e, quiet=self.stopping.is_set())
                self.stop()

    def modes(self, owner):
        self.command("modesChanged", resources=[{"resourceID": 1, "entity": owner, "permanentEntity": owner},
                                                {"resourceID": 2, "entity": 1, "permanentEntity": 1}],
                     appStates=[{"appStateID": 1, "entity": 0, "speechMode": -1}, {"appStateID": 2, "state": False},
                                {"appStateID": 3, "state": False}])

    def listen(self, channel):
        try:
            while True:
                start, headers, body = channel.receive()
                if start[0].startswith("RTSP"):
                    continue
                channel.send(("RTSP/1.0 200 OK\r\nCSeq: %s\r\nContent-Length: 0\r\n\r\n" % headers.get("cseq", 0)).encode())
                message = plistlib.loads(body)
                self.event(message["type"], message)
        except (OSError, EOFError) as e:
            self.log("airplay", "events: %s" % e, quiet=self.stopping.is_set())
            self.stop()

    def event(self, kind, message):
        values = message.get("params", {})
        if kind == "hidSendReport":
            self.report(self.devices.get(message["uuid"], message["uuid"]), message["hidReport"])
        elif kind == "forceKeyFrame":
            self.log("car", "asks for a key frame")
            self.key_frame.set()
        elif kind == "changeModes":
            for resource in values.get("resources", []):
                if resource.get("resourceID") == 1:
                    taken = resource.get("transferType") in (1, 3)
                    self.log("car", "takes the screen" if taken else "gives the screen back")
                    self.jobs.put(self.leave_screen if taken else self.return_screen)
        else:
            self.log("car", "%s %s" % (kind, values))

    def report(self, device, data):
        self.sent["keys"] += 1
        if device == "media":
            name = MEDIA[data[0]] if data[0] < len(MEDIA) else data.hex()
            self.log("key", "media %s" % name)
            if name in ("next", "previous"):
                self.track.skip(1 if name == "next" else -1)
            elif name in ("play", "pause", "play/pause"):
                self.track.play(not self.track.playing if "/" in name else name == "play")
            if data[0]:
                self.changed()
        elif device == "knob" and len(data) >= 4:
            x, y, wheel = struct.unpack("3b", data[1:4])
            parts = [name for bit, name in enumerate(KEYS) if data[0] >> bit & 1]
            parts += ["turn %+d" % wheel] if wheel else []
            parts += ["tilt %+d,%+d" % (x, y)] if x or y else []
            self.log("key", "knob %s" % (" ".join(parts) or "released"))
        else:
            self.log("key", "%s %s" % (device, data.hex()))

    def stream(self, kind, **values):
        ident = secrets.randbits(63)
        reply = self.setup({"streams": [{"type": kind, "streamConnectionID": ident, **values}]})["streams"]
        if not reply:
            raise ConnectionError("the car declined stream %d" % kind)
        self.input_key = hkdf(self.shared, "DataStream-Salt%d" % ident, "DataStream-Input-Encryption-Key")
        return reply[0]["dataPort"], hkdf(self.shared, "DataStream-Salt%d" % ident, "DataStream-Output-Encryption-Key")

    def open_screen(self):
        port, key = self.stream(SCREEN)
        sock = socket.create_connection(self.scoped(port))
        sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
        self.screen = sock
        self.key_frame.clear()
        self.log("airplay", "screen stream open")
        threading.Thread(target=self.show, args=(sock, ChaCha20Poly1305(key)), daemon=True).start()

    def leave_screen(self):
        if self.screen:
            sock, self.screen = self.screen, None
            sock.close()
            self.request("TEARDOWN", self.url, plistlib.dumps({"streams": [{"type": SCREEN}]}, fmt=plistlib.FMT_BINARY))
        self.modes(2)

    def return_screen(self):
        self.modes(1)
        if not self.screen:
            self.open_screen()

    def show(self, sock, box):
        count, config = 0, None
        try:
            for clip, number, data in self.scenes.pictures(self.stopping, self.key_frame, lambda: self.screen is sock):
                if clip.config != config:
                    config = clip.config
                    sock.sendall(struct.pack("<IB3xQ", len(config), 1, ntp()).ljust(128, b"\0") + config)
                head = struct.pack("<IB3xQ", len(data) + 16, 0, ntp()).ljust(128, b"\0")
                sock.sendall(head + box.encrypt(nonce(count), data, head))
                count += 1
                self.sent["pictures"] += 1
                self.sent["picture bytes"] += len(data)
                self.sent["largest picture"] = max(self.sent["largest picture"], len(data))
        except OSError as e:
            self.log("airplay", "screen stream: %s" % e, quiet=self.screen is not sock)

    def speak(self, kind, seconds, name="default", bits=0x10, rate=16000, pitch=880, listen=False):
        values = {"audioType": name, "audioFormat": bits, "audioLatencyMs": 0}
        if listen:
            ear = self.udp()
            values.update(input=True, dataPort=ear.getsockname()[1])
        port, key = self.stream(kind, **values)
        self.log("airplay", "stream %d %s open" % (kind, name))
        sock, box, target, size = self.udp(), ChaCha20Poly1305(key), self.to(port), rate // 50
        if listen:
            threading.Thread(target=self.hear, args=(ear, rate), daemon=True).start()
        start = time.monotonic()
        for count in range(int(seconds * 50)):
            time.sleep(max(0, start + count / 50 - time.monotonic()))
            tone = array.array("h", [int(8192 * math.sin(2 * math.pi * pitch * (count * size + i) / rate)) for i in range(size)])
            tone.byteswap()
            head = struct.pack(">BBHII", 0x80, 0x60, count & 0xFFFF, count * size, 1)
            tail = struct.pack("<Q", count)
            sock.sendto(head + box.encrypt(bytes(4) + tail, tone.tobytes(), head[4:]) + tail, target)
        self.request("TEARDOWN", self.url, plistlib.dumps({"streams": [{"type": kind}]}, fmt=plistlib.FMT_BINARY))
        self.log("airplay", "stream %d closed" % kind)
        if listen:
            time.sleep(0.5)
            ear.close()

    def hear(self, sock, rate):
        box = ChaCha20Poly1305(self.input_key)
        name = "%s/microphone.wav" % self.options.state
        count, peak = 0, 0
        with wave.open(name, "wb") as out:
            out.setparams((1, 2, rate, 0, "NONE", ""))
            sock.settimeout(1)
            try:
                while True:
                    data = sock.recv(4096)
                    sound = array.array("h", box.decrypt(bytes(4) + data[-8:], data[12:-8], data[4:12]))
                    sound.byteswap()
                    out.writeframes(sound.tobytes())
                    count, peak = count + len(sound), max(peak, max(map(abs, sound)))
            except OSError:
                pass
        self.log("airplay", "microphone: %.1f s, peak %d, in %s" % (count / rate, peak, name))

    def open_music(self):
        port, key = self.stream(MUSIC, audioType="default", audioFormat=0x8000, audioLatencyMs=0)
        self.log("airplay", "music stream open")
        threading.Thread(target=self.play, args=(port, ChaCha20Poly1305(key)), daemon=True).start()

    def play(self, port, box):
        sock = self.udp()
        target = self.to(port)
        count, start = 0, time.monotonic()
        source = secrets.randbits(32)
        phase = 0.0
        while not self.stopping.is_set():
            wait = start + count * SAMPLES / RATE - time.monotonic()
            if wait > 0:
                time.sleep(wait)
            step = 2 * math.pi * self.track.pitch / RATE
            level = 8192 if self.track.playing else 0
            tone = [int(level * math.sin(phase + step * i)) for i in range(SAMPLES)]
            phase = (phase + step * SAMPLES) % (2 * math.pi)
            samples = array.array("h", [v for v in tone for _ in (0, 1)])
            samples.byteswap()
            head = struct.pack(">BBHII", 0x80, 0x60, count & 0xFFFF, count * SAMPLES & 0xFFFFFFFF, source)
            tail = struct.pack("<Q", count)
            try:
                sock.sendto(head + box.encrypt(bytes(4) + tail, samples.tobytes(), head[4:]) + tail, target)
            except OSError as e:
                self.log("airplay", "music: %s" % e)
                return
            count += 1
            self.sent["sound packets"] += 1


class Clip:
    def __init__(self, path):
        with open(path, "rb") as f:
            data = f.read()
        units = [u.rstrip(b"\0") for u in re.split(b"\0\0\1", data)[1:]]
        sps = next(u for u in units if u[0] & 31 == 7)
        pps = next(u for u in units if u[0] & 31 == 8)
        self.config = bytes([1]) + sps[1:4] + b"\xff\xe1" + struct.pack(">H", len(sps)) + sps + b"\1" + \
            struct.pack(">H", len(pps)) + pps
        self.pictures, self.keys = [], []
        for u in units:
            if u[0] & 31 not in (1, 5):
                continue
            if u[1] & 0x80:
                if u[0] & 31 == 5:
                    self.keys.append(len(self.pictures))
                self.pictures.append(b"")
            self.pictures[-1] += struct.pack(">I", len(u)) + u


class Scenes:
    def __init__(self, text, folder, log):
        self.log = log
        clips = {}
        self.list = []
        for scene in text.split():
            name, rate, seconds = re.fullmatch(r"(\S+?)@([\d.]+)x([\d.]+)", scene).groups()
            path = name if "/" in name else "%s/%s.h264" % (folder, name)
            clips[path] = clips.get(path) or Clip(path)
            self.list.append((name, clips[path], float(rate), float(seconds)))
        self.at = {}

    def pictures(self, stopping, key_frame, current):
        first = True
        last = None
        while True:
            for name, clip, rate, seconds in self.list:
                self.log("scene", "%s, %g pictures a second for %g s" % (name, rate, seconds))
                end = due = time.monotonic()
                end += seconds
                if clip is not last:
                    first, last = True, clip
                while not stopping.is_set() and current():
                    now = time.monotonic()
                    if now >= end:
                        break
                    wanted = key_frame.wait(max(0, min(due if rate else end, end) - now))
                    if stopping.is_set() or not current():
                        return
                    if not wanted and (not rate or time.monotonic() < due):
                        continue
                    at = self.at.get(clip, 0) % len(clip.pictures)
                    if first or wanted:
                        at = next((k for k in clip.keys if k >= at), clip.keys[0])
                        key_frame.clear()
                    first = False
                    yield clip, at, clip.pictures[at]
                    self.at[clip] = at + 1
                    due = max(due + 1 / rate, time.monotonic() - 0.2) if rate else due
                if stopping.is_set() or not current():
                    return

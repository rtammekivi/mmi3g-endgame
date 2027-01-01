import json
import os
import plistlib
import secrets
import ssl
import struct
import tempfile
import uuid

from cryptography.hazmat.primitives import serialization as ser
from cryptography.hazmat.primitives.asymmetric import ed25519, rsa

LOCKDOWN_PORT = 62078
CARKIT = "com.apple.carkit.service"


def read_exactly(stream, size):
    data = b""
    while len(data) < size:
        piece = stream.recv(size - len(data))
        if not piece:
            raise EOFError
        data += piece
    return data


class Tls:
    def __init__(self, stream, certificate, key):
        context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
        context.maximum_version = ssl.TLSVersion.TLSv1_2
        context.set_ciphers("DEFAULT:@SECLEVEL=0")
        with tempfile.TemporaryDirectory() as folder:
            paths = folder + "/c", folder + "/k"
            for path, data in zip(paths, (certificate, key)):
                with open(path, "wb") as f:
                    f.write(data)
            context.load_cert_chain(*paths)
        self.stream = stream
        self.incoming, self.outgoing = ssl.MemoryBIO(), ssl.MemoryBIO()
        self.tls = context.wrap_bio(self.incoming, self.outgoing, server_side=True)
        self.drive(self.tls.do_handshake)

    def drive(self, call, *args):
        while True:
            try:
                result = call(*args)
            except ssl.SSLWantReadError:
                result = None
            except ssl.SSLZeroReturnError:
                return b""
            if self.outgoing.pending:
                self.stream.sendall(self.outgoing.read())
            if result is not None or call == self.tls.do_handshake and self.tls.version():
                return result
            data = self.stream.recv(65536)
            if not data:
                raise EOFError
            self.incoming.write(data)

    def recv(self, size):
        return self.drive(self.tls.read, size)

    def sendall(self, data):
        while data:
            sent = self.tls.write(data)
            self.stream.sendall(self.outgoing.read())
            data = data[sent:]


class Identity:
    def __init__(self, folder):
        os.makedirs(folder, exist_ok=True)
        self.path = os.path.join(folder, "phone.json")
        try:
            with open(self.path) as f:
                self.data = json.load(f)
        except FileNotFoundError:
            key = rsa.generate_private_key(65537, 2048)
            seed = ed25519.Ed25519PrivateKey.generate()
            self.data = {
                "udid": "00000000-%016X" % secrets.randbits(64),
                "rsa": key.private_bytes(ser.Encoding.PEM, ser.PrivateFormat.TraditionalOpenSSL, ser.NoEncryption()).decode(),
                "seed": seed.private_bytes_raw().hex(), "airplay_id": str(uuid.uuid4()).upper(), "hosts": {}, "cars": {}}
            self.save()
        self.key = ser.load_pem_private_key(self.data["rsa"].encode(), None)
        self.signing = ed25519.Ed25519PrivateKey.from_private_bytes(bytes.fromhex(self.data["seed"]))

    def save(self):
        with open(self.path + ".new", "w") as f:
            json.dump(self.data, f, indent=1)
        os.replace(self.path + ".new", self.path)

    def public_pem(self):
        return self.key.public_key().public_bytes(ser.Encoding.PEM, ser.PublicFormat.PKCS1)


class Lockdown:
    def __init__(self, mux, identity, options, log, carkit):
        self.mux, self.identity, self.options, self.log, self.carkit = mux, identity, options, log, carkit
        self.asked = 0
        self.port = 49200
        self.values = {"UniqueDeviceID": identity.data["udid"], "DeviceName": "Simulated iPhone",
                       "ProductVersion": options.ios, "ProductType": "iPhone14,7", "DeviceClass": "iPhone",
                       "BuildVersion": "23A000", "DevicePublicKey": identity.public_pem(),
                       "WiFiAddress": "02:00:00:00:1f:03", "PasswordProtected": False}
        mux.services[LOCKDOWN_PORT] = self.serve

    def serve(self, stream):
        host = None
        while True:
            request = plistlib.loads(read_exactly(stream, struct.unpack(">I", read_exactly(stream, 4))[0]))
            name = request.get("Request")
            reply = {"Request": name}
            secure = False
            if name == "QueryType":
                reply["Type"] = "com.apple.mobile.lockdown"
            elif name == "GetValue":
                key = request.get("Key")
                value = self.values if key is None else self.values.get(key)
                reply.update({"Key": key} if key else {})
                reply.update({"Error": "MissingValue"} if value is None else {"Value": value})
            elif name == "Pair":
                self.pair(request["PairRecord"], reply)
            elif name == "StartSession":
                host = self.identity.data["hosts"].get(request.get("HostID"))
                secure = bool(host)
                reply.update({"SessionID": str(uuid.uuid4()).upper(), "EnableSessionSSL": True} if host
                             else {"Error": "InvalidHostID"})
            elif name == "StartService" and host and request.get("Service") == CARKIT:
                self.port += 1
                self.mux.services[self.port] = lambda s, h=host: self.carkit(self.secure(s, h))
                reply.update({"Service": CARKIT, "Port": self.port, "EnableServiceSSL": True})
            elif name == "StartService":
                reply["Error"] = "InvalidService" if host else "SessionInactive"
            elif name != "StopSession":
                reply["Error"] = "UnknownRequest"
            self.log("lockdown", "%s%s -> %s" % (name, " " + request["Key"] if request.get("Key") else "",
                                                 reply.get("Error", "ok")))
            body = plistlib.dumps(reply)
            stream.sendall(struct.pack(">I", len(body)) + body)
            if secure:
                stream = self.secure(stream, host)

    def secure(self, stream, host):
        return Tls(stream, host.encode(), self.identity.data["rsa"].encode())

    def pair(self, record, reply):
        self.asked += 1
        if self.options.trust == "no":
            reply["Error"] = "UserDeniedPairing"
        elif self.asked <= self.options.trust_after:
            reply["Error"] = "PairingDialogResponsePending"
        else:
            self.identity.data["hosts"][record["HostID"]] = record["DeviceCertificate"].decode()
            self.identity.save()
            reply["EscrowBag"] = secrets.token_bytes(32)

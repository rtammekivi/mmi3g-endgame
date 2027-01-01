import argparse
import collections
import os
import subprocess
import sys
import threading
import time

from airplay import Phone, Scenes
from iap2 import Iap2, Track
from lockdown import Identity, Lockdown
from usb import Device, Mux, Ncm

SCENES = "moving@30x10 still@0x5 moving@1x6 moving@5x6 large@8x5"
SIZE = "size=800x480"
X264 = "bframes=0:cabac=1:8x8dct=1:weightp=0:ref=1:scenecut=0:"
CLIPS = {
    "moving": ("testsrc2=%s:rate=30" % SIZE, 1200, "keyint=infinite:bitrate=2500:vbv-maxrate=2500:vbv-bufsize=1200"),
    "still": ("testsrc2=%s:rate=30" % SIZE, 1, "keyint=1:qp=24"),
    "large": ("testsrc2=%s:rate=8,noise=alls=12:allf=u:all_seed=3" % SIZE, 48, "keyint=infinite:qp=18"),
}


def make_clips(folder):
    for name, (source, count, settings) in CLIPS.items():
        path = "%s/%s.h264" % (folder, name)
        if not os.path.exists(path):
            subprocess.run(["ffmpeg", "-v", "error", "-y", "-f", "lavfi", "-i", source, "-frames:v", str(count), "-c:v",
                            "libx264", "-profile:v", "high", "-pix_fmt", "yuv420p", "-x264-params", X264 + settings,
                            "-f", "h264", path + ".new"], check=True)
            os.replace(path + ".new", path)


def steps(todo, phone, iap2, track, log):
    while todo:
        step = todo.popleft()
        name, *values = step.split(":")
        log("step", step)
        if name == "wait":
            time.sleep(float(values[0]))
        elif name == "turn":
            kind, metres, road = int(values[0]), int(values[1]), values[2].replace("_", " ")
            iap2.guide(1, kind, int(values[3]) if len(values) > 3 else 0, metres, road, 5400, 600)
        elif name == "reroute":
            iap2.guide(5)
        elif name == "arrive":
            iap2.guide(2)
        elif name == "drop":
            phone.drop()
            return
        elif name == "prompt":
            phone.speak(101, float(values[0]))
        elif name == "siri":
            phone.speak(100, float(values[0]), "speechRecognition", listen=True)
        elif name == "call":
            phone.speak(100, float(values[0]), "telephony", listen=True)
        else:
            if name == "seek":
                track.seek(float(values[0]))
            elif name in ("next", "previous"):
                track.skip(1 if name == "next" else -1)
            elif name in ("play", "pause"):
                track.play(name == "play")
            else:
                raise ValueError("no step is called %r" % name)
            iap2.now_playing()
    log("step", "done")


def main():
    p = argparse.ArgumentParser(description="An iPhone for cpd in the emulator: wired CarPlay from the phone's side.")
    p.add_argument("socket", help="the QEMU usb-redir device's socket")
    p.add_argument("--state", default="out/emu-iphone", help="folder for the phone's keys, pairings and clips")
    p.add_argument("--scenes", default=SCENES, help="<clip>@<pictures a second>x<seconds>, in turn (default: %(default)s); "
                   "a clip is moving, still, large or the path of an H.264 file")
    p.add_argument("--steps", default="", help="what the phone does once the session runs: wait:<s>, next, previous, play, "
                   "pause, seek:<s>, turn:<type>:<metres>:<road>[:1 on the left], reroute, arrive, prompt:<s>, siri:<s>, call:<s>, "
                   "drop (every connection, still plugged in; the other steps follow when the car is back)")
    p.add_argument("--under-way", default="", metavar="STEPS", help="steps done before the session, such as a turn")
    p.add_argument("--trust", choices=("yes", "no"), default="yes", help="the answer to \"Trust This Computer?\"")
    p.add_argument("--trust-after", type=int, default=2, metavar="N", help="pair requests before the answer")
    p.add_argument("--ios", default="26.0")
    p.add_argument("--no-location", action="store_true", help="do not ask the car for its position")
    p.add_argument("--unplug-after", type=float, metavar="SECONDS")
    p.add_argument("-v", "--verbose", action="store_true")
    options = p.parse_args()

    began = time.monotonic()
    printing = threading.Lock()

    def log(part, text, quiet=False):
        if not quiet or options.verbose:
            with printing:
                print("%8.3f %-8s %s" % (time.monotonic() - began, part, text), flush=True)

    identity = Identity(options.state)
    make_clips(options.state)
    device = Device(options.socket, identity.data["udid"].replace("-", ""), log)
    Ncm(device, log)
    mux = Mux(device, log)
    phones = []
    todo = collections.deque(options.steps.split())

    def carkit(stream):
        track = Track()
        phone = Phone(identity, track, Scenes(options.scenes, options.state, log), options, log)
        phones.append(phone)
        iap2 = Iap2(stream, track, log, lambda *a: threading.Thread(target=phone.run, args=a, daemon=True).start(),
                    not options.no_location)
        phone.changed = iap2.now_playing
        phone.drop = mux.close
        iap2.guided = lambda: steps(collections.deque(options.under_way.split()), phone, iap2, track, log)
        if options.steps:
            phone.running = lambda: threading.Thread(target=steps, args=(todo, phone, iap2, track, log),
                                                     daemon=True).start()
        try:
            iap2.run()
        finally:
            phone.stop()

    Lockdown(mux, identity, options, log, carkit)

    def totals():
        while True:
            time.sleep(10)
            if phones and not phones[-1].stopping.is_set():
                log("sent", ", ".join("%s %d" % (k, v) for k, v in phones[-1].sent.items()))

    threading.Thread(target=totals, daemon=True).start()
    if options.unplug_after:
        threading.Timer(options.unplug_after, device.sock.shutdown, [2]).start()
    try:
        device.run()
    except KeyboardInterrupt:
        log("usb", "unplugged")


if __name__ == "__main__":
    sys.exit(main())

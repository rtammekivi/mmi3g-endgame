#include "aa.h"
#include "media.h"

#include <errno.h>
#include <fcntl.h>
#include <libusb.h>
#include <math.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/random.h>
#include <sys/socket.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

extern const char aa_hu_cert[];
extern const char aa_hu_key[];

#define GOOGLE_VID 0x18d1

struct host {
	libusb_context *usb;
	libusb_device_handle *dev;
	uint8_t ep_in, ep_out;
	FILE *video;
	FILE *audio[3];
	struct aa_session *aa;
	int tty;
	struct termios tty_saved;
	unsigned long video_bytes;
	int sock;
	int fake;
	double lat, lon;
	int kmh, driving, lights, low_fuel, reverse;
	uint64_t fake_us;
	int browse;
	int browse_gets;
	FILE *route;
	double next_lat;
	double next_lon;
	double bearing;
};

static const char *aoa_strings[] = {
	"Android", "Android Auto", "Android Auto", "2.0.1", "https://github.com", "mmi3g-aa",
};

static uint64_t now_us(void *ctx)
{
	struct timespec ts;

	(void)ctx;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
}

static void log_cb(void *ctx, const char *msg)
{
	(void)ctx;
	fprintf(stderr, "[aa] %s\r\n", msg);
}

static int entropy(void *ctx, uint8_t *buf, size_t len)
{
	(void)ctx;
	return getrandom(buf, len, 0) == (ssize_t)len ? 0 : -1;
}

static int send_cb(void *ctx, const uint8_t *data, size_t len)
{
	struct host *h = ctx;
	int done = 0, rc;

	if (h->sock >= 0) {
		while ((size_t)done < len) {
			ssize_t n = send(h->sock, data + done, len - done, MSG_NOSIGNAL);

			if (n <= 0) {
				fprintf(stderr, "send: %s\r\n", strerror(errno));
				return -1;
			}
			done += n;
		}
		return (int)len;
	}
	while ((size_t)done < len) {
		int n = 0;

		rc = libusb_bulk_transfer(h->dev, h->ep_out, (uint8_t *)data + done, len - done, &n, 2000);
		if (rc) {
			fprintf(stderr, "bulk out: %s\r\n", libusb_error_name(rc));
			return -1;
		}
		done += n;
	}
	return (int)len;
}

static void video_cb(void *ctx, const uint8_t *data, size_t len, uint64_t ts)
{
	struct host *h = ctx;

	(void)ts;
	h->video_bytes += len;
	if (h->video) {
		fwrite(data, 1, len, h->video);
		fflush(h->video);
	}
}

static void audio_cb(void *ctx, int ch, const uint8_t *data, size_t len, uint64_t ts)
{
	struct host *h = ctx;
	int i = ch - AA_CH_MEDIA_AUDIO;

	(void)ts;
	if (i >= 0 && i < 3 && h->audio[i])
		fwrite(data, 1, len, h->audio[i]);
}

static void event_cb(void *ctx, const char *what, int value)
{
	(void)ctx;
	fprintf(stderr, "[event] %s %d\r\n", what, value);
}

static void media_line(void *ctx, const char *line)
{
	struct host *h = ctx;
	char path[600];
	const char *p, *e;

	fprintf(stderr, "[media] %s\r\n", line);
	if (!h->browse || h->browse_gets >= 40 || strncmp(line, "AAB I ", 6) || line[6] == 'M')
		return;
	p = line + 8;
	e = strchr(p, '\t');
	if (!e || e - p >= (long)sizeof(path))
		return;
	memcpy(path, p, e - p);
	path[e - p] = 0;
	h->browse_gets++;
	aa_media_get(h->aa, path, 0);
}

static void media_cb(void *ctx, int ch, int id, const uint8_t *data, size_t len)
{
	media_decode(ch, id, data, len, media_line, ctx);
}

static int is_accessory(const struct libusb_device_descriptor *d)
{
	return d->idVendor == GOOGLE_VID && (d->idProduct & 0xfff0) == 0x2d00;
}

static int aoa_switch(libusb_device *dev)
{
	libusb_device_handle *h;
	unsigned char ver[2];
	int rc, i;

	if (libusb_open(dev, &h))
		return -1;
	rc = libusb_control_transfer(h, 0xc0, 51, 0, 0, ver, 2, 1000);
	if (rc != 2 || !(ver[0] | ver[1] << 8)) {
		libusb_close(h);
		return -1;
	}
	fprintf(stderr, "AOA protocol %d, switching\n", ver[0] | ver[1] << 8);
	for (i = 0; i < 6; i++)
		libusb_control_transfer(h, 0x40, 52, 0, i, (unsigned char *)aoa_strings[i],
					strlen(aoa_strings[i]) + 1, 1000);
	libusb_control_transfer(h, 0x40, 53, 0, 0, NULL, 0, 1000);
	libusb_close(h);
	return 0;
}

static libusb_device *find(struct host *h, int accessory_only)
{
	libusb_device **list, *found = NULL;
	ssize_t n = libusb_get_device_list(h->usb, &list), i;

	for (i = 0; i < n && !found; i++) {
		struct libusb_device_descriptor d;

		if (libusb_get_device_descriptor(list[i], &d))
			continue;
		if (is_accessory(&d)) {
			found = libusb_ref_device(list[i]);
		} else if (!accessory_only && d.bDeviceClass != LIBUSB_CLASS_HUB) {
			if (aoa_switch(list[i]) == 0)
				break;
		}
	}
	libusb_free_device_list(list, 1);
	return found;
}

static int open_accessory(struct host *h)
{
	libusb_device *dev = find(h, 0);
	struct libusb_config_descriptor *cfg;
	const struct libusb_interface_descriptor *alt;
	int i, tries;

	for (tries = 0; !dev && tries < 50; tries++) {
		usleep(100000);
		dev = find(h, 1);
	}
	if (!dev) {
		fprintf(stderr, "no Android device in accessory mode\n");
		return -1;
	}
	if (libusb_open(dev, &h->dev)) {
		fprintf(stderr, "cannot open accessory\n");
		return -1;
	}
	libusb_get_active_config_descriptor(dev, &cfg);
	alt = &cfg->interface[0].altsetting[0];
	for (i = 0; i < alt->bNumEndpoints; i++) {
		const struct libusb_endpoint_descriptor *ep = &alt->endpoint[i];

		if ((ep->bmAttributes & 3) != LIBUSB_TRANSFER_TYPE_BULK)
			continue;
		if (ep->bEndpointAddress & 0x80)
			h->ep_in = ep->bEndpointAddress;
		else
			h->ep_out = ep->bEndpointAddress;
	}
	libusb_free_config_descriptor(cfg);
	libusb_unref_device(dev);
	libusb_set_auto_detach_kernel_driver(h->dev, 1);
	if (libusb_claim_interface(h->dev, 0)) {
		fprintf(stderr, "cannot claim interface\n");
		return -1;
	}
	fprintf(stderr, "accessory open, ep in %02x out %02x\n", h->ep_in, h->ep_out);
	return 0;
}

static int open_tcp(struct host *h, const char *hostport)
{
	struct addrinfo hints, *ai, *p;
	char host[256], *port;
	int one = 1;

	snprintf(host, sizeof(host), "%s", hostport);
	port = strrchr(host, ':');
	if (!port)
		return -1;
	*port++ = 0;
	memset(&hints, 0, sizeof(hints));
	hints.ai_socktype = SOCK_STREAM;
	if (getaddrinfo(host, port, &hints, &ai)) {
		fprintf(stderr, "cannot resolve %s\n", hostport);
		return -1;
	}
	for (p = ai; p; p = p->ai_next) {
		h->sock = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
		if (h->sock >= 0 && connect(h->sock, p->ai_addr, p->ai_addrlen) == 0)
			break;
		if (h->sock >= 0)
			close(h->sock);
		h->sock = -1;
	}
	freeaddrinfo(ai);
	if (h->sock < 0) {
		fprintf(stderr, "cannot connect to %s\n", hostport);
		return -1;
	}
	setsockopt(h->sock, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
	fprintf(stderr, "connected to %s\n", hostport);
	return 0;
}

static int receive(struct host *h, uint8_t *buf, size_t len)
{
	struct pollfd pfd = { h->sock, POLLIN, 0 };
	ssize_t n;

	if (h->sock < 0) {
		int got = 0, rc = libusb_bulk_transfer(h->dev, h->ep_in, buf, len, &got, 20);

		if (rc && rc != LIBUSB_ERROR_TIMEOUT) {
			fprintf(stderr, "bulk in: %s\r\n", libusb_error_name(rc));
			return -1;
		}
		return got;
	}
	if (poll(&pfd, 1, 20) <= 0)
		return 0;
	n = recv(h->sock, buf, len, 0);
	if (n <= 0) {
		fprintf(stderr, "recv: %s\r\n", n ? strerror(errno) : "connection closed");
		return -1;
	}
	return (int)n;
}

static void tty_raw(struct host *h)
{
	struct termios t;

	h->tty = open("/dev/tty", O_RDONLY | O_NONBLOCK);
	if (h->tty < 0)
		return;
	tcgetattr(h->tty, &h->tty_saved);
	t = h->tty_saved;
	cfmakeraw(&t);
	tcsetattr(h->tty, TCSANOW, &t);
}

static void tty_restore(struct host *h)
{
	if (h->tty >= 0)
		tcsetattr(h->tty, TCSANOW, &h->tty_saved);
}

static void press(struct aa_session *aa, int code)
{
	aa_send_key(aa, code, 1);
	aa_send_key(aa, code, 0);
}

static int open_route(struct host *h, const char *path)
{
	h->route = fopen(path, "r");
	if (!h->route || fscanf(h->route, " %lf,%lf", &h->lat, &h->lon) != 2)
		return 0;
	h->next_lat = h->lat;
	h->next_lon = h->lon;
	h->kmh = 50;
	return 1;
}

static void follow_route(struct host *h, double m)
{
	double x, y, d;

	for (;;) {
		y = (h->next_lat - h->lat) * 111320.0;
		x = (h->next_lon - h->lon) * 111320.0 * cos(h->lat * M_PI / 180);
		d = sqrt(x * x + y * y);
		if (d > 0.01)
			h->bearing = fmod(atan2(x, y) * 180 / M_PI + 360, 360);
		if (d > m) {
			h->lat += (h->next_lat - h->lat) * m / d;
			h->lon += (h->next_lon - h->lon) * m / d;
			return;
		}
		m -= d;
		h->lat = h->next_lat;
		h->lon = h->next_lon;
		if (fscanf(h->route, " %lf,%lf", &h->next_lat, &h->next_lon) != 2) {
			h->kmh = 0;
			return;
		}
	}
}

static void fake_car(struct host *h)
{
	struct aa_location loc;
	struct timespec ts;
	uint64_t now = now_us(NULL);
	double m;

	if (!h->fake || now - h->fake_us < 1000000)
		return;
	m = h->fake_us ? h->kmh / 3.6 * (now - h->fake_us) / 1e6 : 0;
	h->fake_us = now;
	if (h->route)
		follow_route(h, m);
	else
		h->lat += m / 111320.0;
	clock_gettime(CLOCK_REALTIME, &ts);
	memset(&loc, 0, sizeof(loc));
	loc.time_ms = (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
	loc.lat_e7 = (int32_t)lround(h->lat * 1e7);
	loc.lon_e7 = (int32_t)lround(h->lon * 1e7);
	loc.accuracy_mm = 5000;
	loc.altitude_cm = 3000;
	loc.speed_mms = h->kmh * 2500 / 9;
	loc.bearing_e6 = (int32_t)lround(h->bearing * 1e6);
	loc.has = AA_LOC_ACCURACY | AA_LOC_ALTITUDE | AA_LOC_SPEED | AA_LOC_BEARING;
	aa_set_location(h->aa, &loc);
	aa_set_speed(h->aa, loc.speed_mms);
	aa_set_rpm(h->aa, h->kmh ? 800 + h->kmh * 25 : 750);
}

static int keys(struct host *h, int *night)
{
	unsigned char b[8];
	ssize_t n;

	if (h->tty < 0)
		return 0;
	n = read(h->tty, b, sizeof(b));
	if (n <= 0)
		return 0;
	if (n >= 3 && b[0] == 0x1b && b[1] == '[') {
		switch (b[2]) {
		case 'C': aa_send_rotary(h->aa, 1); break;
		case 'D': aa_send_rotary(h->aa, -1); break;
		case 'A': press(h->aa, AA_KEY_UP); break;
		case 'B': press(h->aa, AA_KEY_DOWN); break;
		}
		return 0;
	}
	switch (b[0]) {
	case '\r': press(h->aa, AA_KEY_ENTER); break;
	case 'b': case 0x7f: press(h->aa, AA_KEY_BACK); break;
	case 'h': press(h->aa, AA_KEY_HOME); break;
	case 'p': press(h->aa, AA_KEY_TOGGLE_PLAY); break;
	case 'm': press(h->aa, AA_KEY_MIC); break;
	case 'n': *night = !*night; aa_set_night(h->aa, *night); break;
	case 'd': h->driving = !h->driving; aa_set_driving(h->aa, h->driving); break;
	case 'l': h->lights = !h->lights; aa_set_headlight(h->aa, h->lights ? 2 : 1); break;
	case 'f': h->low_fuel = !h->low_fuel; aa_set_low_fuel(h->aa, h->low_fuel); break;
	case 'r':
		h->reverse = !h->reverse;
		aa_set_gear(h->aa, h->reverse ? AA_GEAR_REVERSE : AA_GEAR_DRIVE);
		break;
	case '+': h->kmh += 10; break;
	case '-': h->kmh = h->kmh > 10 ? h->kmh - 10 : 0; break;
	case 'g': aa_media_get(h->aa, "", 0); break;
	case 'G': aa_media_get(h->aa, "/", 0); break;
	case 'q': case 3: return 1;
	}
	return 0;
}

static void usage(void)
{
	fprintf(stderr, "usage: aa-host [-c host:port] [-o video.h264|-] [-a] [-t] [-n major.minor] [-g lat,lon | -r route]\n"
			"  -c  connect to a head unit server (adb forward tcp:5277 tcp:5277) instead of USB\n"
			"  -o  write H.264 (Annex B) here, '-' for stdout (pipe into ffplay -f h264 -)\n"
			"  -a  write PCM to media.pcm/speech.pcm/system.pcm\n"
			"  -t  advertise an 800x480 touch screen\n"
			"  -g  fake car: location (driving north from lat,lon), speed, rpm, headlights, low fuel, gear\n"
			"  -r  the same along a file of lat,lon lines, at 50 km/h (+/- change it)\n"
			"  -n  protocol version (1.6 for navigation states, 6.2 for parked video apps)\n"
			"keys: left/right = knob, up/down, enter, b = back, h = home, p = play, m = mic, n = night,\n"
			"      d = driving status, l = headlights, f = low fuel, r = reverse, +/- = speed, q = quit,\n"
			"      g/G = ask the media browser for path \"\" or \"/\"\n"
			"  -B  walk the media browser tree (up to 40 nodes) from each node received\n");
	exit(2);
}

int main(int argc, char **argv)
{
	struct aa_config cfg = { "MMI 3G", "Audi MMI 3G High", 2, 140, 0, 0,
				   AA_FEAT_MEDIA_AUDIO | AA_FEAT_SPEECH_AUDIO | AA_FEAT_SYSTEM_AUDIO | AA_FEAT_MIC |
					   AA_FEAT_MEDIA_STATUS | AA_FEAT_MEDIA_BROWSER | AA_FEAT_NAV_STATUS,
				   800, 480, 1 };
	struct host h;
	struct aa_io io;
	const char *tcp = NULL;
	int i, night = 0;

	memset(&h, 0, sizeof(h));
	h.tty = -1;
	h.sock = -1;
	for (i = 1; i < argc; i++) {
		if (!strcmp(argv[i], "-o") && i + 1 < argc) {
			const char *p = argv[++i];

			h.video = strcmp(p, "-") ? fopen(p, "wb") : stdout;
		} else if (!strcmp(argv[i], "-a")) {
			h.audio[0] = fopen("media.pcm", "wb");
			h.audio[1] = fopen("speech.pcm", "wb");
			h.audio[2] = fopen("system.pcm", "wb");
		} else if (!strcmp(argv[i], "-c") && i + 1 < argc) {
			tcp = argv[++i];
		} else if (!strcmp(argv[i], "-B")) {
			h.browse = 1;
		} else if (!strcmp(argv[i], "-t")) {
			cfg.features |= AA_FEAT_TOUCH;
		} else if (!strcmp(argv[i], "-n") && i + 1 < argc) {
			sscanf(argv[++i], "%d.%d", &cfg.version_major, &cfg.version_minor);
		} else if (i + 1 < argc && ((!strcmp(argv[i], "-g") && sscanf(argv[i + 1], "%lf,%lf", &h.lat, &h.lon) == 2) ||
					    (!strcmp(argv[i], "-r") && open_route(&h, argv[i + 1])))) {
			i++;
			h.fake = 1;
			cfg.sensors = 1u << AA_SENSOR_LOCATION | 1u << AA_SENSOR_SPEED | 1u << AA_SENSOR_RPM |
				      1u << AA_SENSOR_LIGHT | 1u << AA_SENSOR_FUEL | 1u << AA_SENSOR_GEAR;
		} else {
			usage();
		}
	}

	if (tcp ? open_tcp(&h, tcp) : libusb_init(&h.usb) || open_accessory(&h))
		return 1;

	memset(&io, 0, sizeof(io));
	io.ctx = &h;
	io.send = send_cb;
	io.video = video_cb;
	io.audio = audio_cb;
	io.event = event_cb;
	io.media = media_cb;
	io.log = log_cb;
	io.now_us = now_us;
	io.entropy = entropy;
	h.aa = aa_new(&cfg, &io, aa_hu_cert, aa_hu_key);
	if (!h.aa)
		return 1;
	if (h.fake) {
		aa_set_headlight(h.aa, 1);
		aa_set_low_fuel(h.aa, 0);
		aa_set_gear(h.aa, AA_GEAR_DRIVE);
	}
	if (aa_start(h.aa) < 0)
		return 1;

	tty_raw(&h);
	while (aa_running(h.aa)) {
		uint8_t buf[16384];
		int n = receive(&h, buf, sizeof(buf));

		if (n < 0)
			break;
		if (n > 0 && aa_feed(h.aa, buf, n) < 0) {
			fprintf(stderr, "protocol error\r\n");
			break;
		}
		fake_car(&h);
		if (aa_tick(h.aa) < 0 || keys(&h, &night))
			break;
	}
	tty_restore(&h);
	fprintf(stderr, "video bytes: %lu\n", h.video_bytes);
	aa_free(h.aa);
	if (h.sock >= 0) {
		close(h.sock);
		return 0;
	}
	libusb_release_interface(h.dev, 0);
	libusb_close(h.dev);
	libusb_exit(h.usb);
	return 0;
}

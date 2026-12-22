#include "audio.h"
#include "pcm.h"
#include "resample.h"
#include "player.h"

#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

void logmsg(const char *fmt, ...);

static const char *const names[AUDIO_STREAMS] = { "media", "speech", "system" };

struct out {
	struct audio_stream_cfg cfg;
	int index;
	int target;
	int gain;
	pthread_mutex_t lock;
	pthread_cond_t cond;
	uint8_t *ring;
	size_t cap, rd, len;
	int ended;
	int flush;
	int voice_want;
	int voice;
	int iom;
	struct resample rs;
	int16_t *rsbuf;
	size_t rscap;
	unsigned long long bytes;
	unsigned long dropped, underruns, opens, errors;
};

static struct {
	struct out out[AUDIO_STREAMS];
	audio_state_cb state;
	audio_mic_cb mic_cb;
	char mic_dev[48];
	int mic_rate, mic_voices, mic_chan, mic_frag, mic_frags;
	struct resample mic_rs;
	pthread_mutex_t mic_lock;
	pthread_cond_t mic_cond;
	int mic_want;
	unsigned long mic_reads;
	int started;
} a;

static uint64_t mono_us(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
}

static void mono_ts(struct timespec *ts, uint64_t us)
{
	ts->tv_sec = (time_t)(us / 1000000ULL);
	ts->tv_nsec = (long)((us % 1000000ULL) * 1000ULL);
}

static int pcm_open(const char *dev, int mode, snd_pcm_t **h)
{
	int card, device;

	if (sscanf(dev, "%d,%d", &card, &device) == 2)
		return snd_pcm_open(h, card, device, mode);
	return snd_pcm_open_name(h, dev, mode);
}

static size_t bytes_per_ms(const struct audio_stream_cfg *c)
{
	return (size_t)c->rate * c->voices * 2 / 1000;
}

static snd_pcm_t *pcm_out_open(struct out *o, int *frag);

static snd_pcm_t *out_open(struct out *o, int *frag)
{
	if (o->iom) {
		*frag = 4096;
		o->opens++;
		return (snd_pcm_t *)o;
	}
	return pcm_out_open(o, frag);
}

static void out_close(struct out *o, snd_pcm_t *h, int drain)
{
	if (o->iom)
		return;
	if (drain)
		snd_pcm_plugin_playback_drain(h);
	snd_pcm_close(h);
}

static snd_pcm_t *pcm_out_open(struct out *o, int *frag)
{
	snd_pcm_channel_info_t info;
	snd_pcm_channel_params_t params;
	snd_pcm_channel_setup_t setup;
	snd_pcm_t *h = NULL;
	const char *dev;
	int rc;

	o->voice = o->voice_want && o->cfg.vdev[0];
	dev = o->voice ? o->cfg.vdev : o->cfg.dev;
	rc = pcm_open(dev, SND_PCM_OPEN_PLAYBACK, &h);
	if (rc < 0) {
		logmsg("audio %s: open %s: %s", names[o->index], dev, snd_strerror(rc));
		return NULL;
	}
	memset(&info, 0, sizeof(info));
	info.channel = SND_PCM_CHANNEL_PLAYBACK;
	if (snd_pcm_plugin_info(h, &info) == 0)
		logmsg("audio %s: %s rates %d-%d voices %d-%d formats 0x%x frag %d-%d", names[o->index], dev,
		       info.min_rate, info.max_rate, info.min_voices, info.max_voices, info.formats,
		       info.min_fragment_size, info.max_fragment_size);
	snd_pcm_plugin_set_disable(h, PLUGIN_DISABLE_MMAP);
	memset(&params, 0, sizeof(params));
	params.channel = SND_PCM_CHANNEL_PLAYBACK;
	params.mode = SND_PCM_MODE_BLOCK;
	params.start_mode = SND_PCM_START_FULL;
	params.stop_mode = SND_PCM_STOP_STOP;
	params.format.interleave = 1;
	params.format.format = SND_PCM_SFMT_S16_LE;
	params.format.rate = o->cfg.rate;
	params.format.voices = o->cfg.voices;
	params.buf.block.frag_size = o->cfg.frag > 0 ? o->cfg.frag : o->cfg.voices > 1 ? 4096 : 2048;
	params.buf.block.frags_min = 1;
	params.buf.block.frags_max = o->cfg.frags > 0 ? o->cfg.frags : 1;
	params.format.special = 0x201;
	rc = snd_pcm_plugin_params(h, &params);
	if (rc < 0) {
		logmsg("audio %s: params %d Hz %d ch: %s (why %u)", names[o->index], o->cfg.rate, o->cfg.voices,
		       snd_strerror(rc), params.why_failed);
		snd_pcm_close(h);
		return NULL;
	}
	memset(&setup, 0, sizeof(setup));
	setup.channel = SND_PCM_CHANNEL_PLAYBACK;
	if (snd_pcm_plugin_setup(h, &setup) == 0) {
		*frag = setup.buf.block.frag_size;
		logmsg("audio %s: setup rate %d voices %d frag %d frags %d", names[o->index], setup.format.rate,
		       setup.format.voices, setup.buf.block.frag_size, setup.buf.block.frags);
	}
	if (*frag <= 0)
		*frag = params.buf.block.frag_size;
	snd_pcm_plugin_prepare(h, SND_PCM_CHANNEL_PLAYBACK);
	o->opens++;
	return h;
}

static void apply_gain(uint8_t *p, size_t n, int gain)
{
	size_t i;

	for (i = 0; i + 1 < n; i += 2) {
		int v = (int16_t)(p[i] | p[i + 1] << 8) * gain / 100;

		if (v > 32767)
			v = 32767;
		if (v < -32768)
			v = -32768;
		p[i] = (uint8_t)v;
		p[i + 1] = (uint8_t)(v >> 8);
	}
}

static int out_write(struct out *o, snd_pcm_t *h, const uint8_t *p, int n)
{
	snd_pcm_channel_status_t st;
	int done = 0, tries = 0;

	while (done < n && tries++ < 3) {
		int w = snd_pcm_plugin_write(h, p + done, n - done);

		if (w > 0)
			done += w;
		if (done >= n)
			break;
		memset(&st, 0, sizeof(st));
		st.channel = SND_PCM_CHANNEL_PLAYBACK;
		if (snd_pcm_plugin_status(h, &st) < 0) {
			o->errors++;
			return -1;
		}
		if (st.status == SND_PCM_STATUS_UNDERRUN || st.status == SND_PCM_STATUS_READY) {
			if (st.status == SND_PCM_STATUS_UNDERRUN)
				o->underruns++;
			if (snd_pcm_plugin_prepare(h, SND_PCM_CHANNEL_PLAYBACK) < 0) {
				o->errors++;
				return -1;
			}
		} else if (w < 0) {
			o->errors++;
			return -1;
		}
	}
	return done;
}

void audio_prio(void)
{
	struct sched_param sp;
	int policy;

	if (pthread_getschedparam(pthread_self(), &policy, &sp) == EOK && sp.sched_priority < AUDIO_PRIO) {
		sp.sched_priority = AUDIO_PRIO;
		pthread_setschedparam(pthread_self(), SCHED_RR, &sp);
	}
}

static void *out_thread(void *arg)
{
	struct out *o = arg;
	snd_pcm_t *h = NULL;
	uint8_t *buf = NULL;
	int frag = 0, prebuf = 1;
	uint64_t last = 0;

	audio_prio();
	pthread_mutex_lock(&o->lock);
	for (;;) {
		size_t want, n, first;

		if (o->flush) {
			o->flush = 0;
			o->len = 0;
			o->rd = 0;
			if (h && !o->iom)
				snd_pcm_plugin_flush(h, SND_PCM_CHANNEL_PLAYBACK);
		}
		if (!h) {
			struct timespec ts;

			while (!o->len)
				pthread_cond_wait(&o->cond, &o->lock);
			pthread_mutex_unlock(&o->lock);
			frag = 0;
			h = out_open(o, &frag);
			pthread_mutex_lock(&o->lock);
			if (!h) {
				uint64_t until = mono_us() + 2000000ULL;

				o->len = 0;
				o->rd = 0;
				mono_ts(&ts, until);
				while (!o->flush && mono_us() < until)
					if (pthread_cond_timedwait(&o->cond, &o->lock, &ts) == ETIMEDOUT)
						break;
				continue;
			}
			free(buf);
			buf = malloc(frag);
			prebuf = 1;
			o->ended = 0;
			last = mono_us();
			pthread_mutex_unlock(&o->lock);
			if (a.state)
				a.state(o->index, 1, o->voice);
			pthread_mutex_lock(&o->lock);
		}
		if (o->iom)
			prebuf = 0;
		want = prebuf ? o->cfg.prebuf_ms * bytes_per_ms(&o->cfg) : (size_t)frag;
		if (want < (size_t)frag)
			want = frag;
		if (want > o->cap)
			want = o->cap;
		if (o->len < want && !(o->ended && o->len)) {
			struct timespec ts;
			uint64_t idle_us = (uint64_t)o->cfg.idle_ms * 1000ULL;
			uint64_t now = mono_us();

			if (!o->len && now - last >= idle_us) {
				pthread_mutex_unlock(&o->lock);
				out_close(o, h, 1);
				h = NULL;
				logmsg("audio %s: closed, %llu bytes, %lu dropped, %lu underruns, %lu errors", names[o->index],
				       o->bytes, o->dropped, o->underruns, o->errors);
				if (a.state)
					a.state(o->index, 0, o->voice);
				pthread_mutex_lock(&o->lock);
				continue;
			}
			if (o->len) {
				pthread_cond_wait(&o->cond, &o->lock);
			} else {
				prebuf = 1;
				mono_ts(&ts, last + idle_us);
				pthread_cond_timedwait(&o->cond, &o->lock, &ts);
			}
			continue;
		}
		prebuf = 0;
		n = o->len < (size_t)frag ? o->len : (size_t)frag;
		first = o->cap - o->rd < n ? o->cap - o->rd : n;
		memcpy(buf, o->ring + o->rd, first);
		memcpy(buf + first, o->ring, n - first);
		o->rd = (o->rd + n) % o->cap;
		o->len -= n;
		if ((int)n < frag && !o->iom)
			memset(buf + n, 0, frag - n);
		pthread_mutex_unlock(&o->lock);
		if (o->gain != 100)
			apply_gain(buf, n, o->gain);
		if (o->iom) {
			player_pcm(buf, n);
		} else if (out_write(o, h, buf, frag) < 0) {
			logmsg("audio %s: write failed, reopening", names[o->index]);
			out_close(o, h, 0);
			h = NULL;
			if (a.state)
				a.state(o->index, 0, o->voice);
		}
		last = mono_us();
		pthread_mutex_lock(&o->lock);
	}
	return NULL;
}

void audio_put(int stream, const uint8_t *p, size_t n)
{
	struct out *o, *src;
	size_t wr, first, frames, max;

	if (stream < 0 || stream >= AUDIO_STREAMS || !a.started)
		return;
	src = &a.out[stream];
	o = &a.out[src->target];
	if (!o->ring)
		return;
	frames = n / (2 * src->rs.voices);
	max = resample_max_out(&src->rs, frames) * src->rs.voices;
	if (max > src->rscap) {
		int16_t *b = realloc(src->rsbuf, max * 2);

		if (!b)
			return;
		src->rsbuf = b;
		src->rscap = max;
	}
	if (((uintptr_t)p & 1) == 0) {
		frames = resample_run(&src->rs, (const int16_t *)p, frames, src->rsbuf);
	} else {
		int16_t *t = malloc(n);

		if (!t)
			return;
		memcpy(t, p, n);
		frames = resample_run(&src->rs, t, frames, src->rsbuf);
		free(t);
	}
	p = (const uint8_t *)src->rsbuf;
	n = frames * 2 * src->rs.voices;
	pthread_mutex_lock(&o->lock);
	if (n > o->cap - o->len) {
		o->dropped += n;
		pthread_mutex_unlock(&o->lock);
		return;
	}
	wr = (o->rd + o->len) % o->cap;
	first = o->cap - wr < n ? o->cap - wr : n;
	memcpy(o->ring + wr, p, first);
	memcpy(o->ring, p + first, n - first);
	o->len += n;
	o->bytes += n;
	o->ended = 0;
	pthread_cond_signal(&o->cond);
	pthread_mutex_unlock(&o->lock);
}

void audio_end(int stream)
{
	struct out *o;

	if (stream < 0 || stream >= AUDIO_STREAMS || !a.started)
		return;
	o = &a.out[a.out[stream].target];
	pthread_mutex_lock(&o->lock);
	o->ended = 1;
	if (o->iom)
		o->len = 0;
	pthread_cond_signal(&o->cond);
	pthread_mutex_unlock(&o->lock);
}

void audio_voice(int stream, int on)
{
	if (stream < 0 || stream >= AUDIO_STREAMS || !a.started)
		return;
	a.out[a.out[stream].target].voice_want = on;
}

void audio_flush_all(void)
{
	int i;

	if (!a.started)
		return;
	for (i = 0; i < AUDIO_STREAMS; i++) {
		struct out *o = &a.out[i];

		pthread_mutex_lock(&o->lock);
		o->flush = 1;
		o->len = 0;
		o->rd = 0;
		pthread_cond_signal(&o->cond);
		pthread_mutex_unlock(&o->lock);
	}
	audio_mic(0);
}

static snd_pcm_t *mic_open(int *frag)
{
	snd_pcm_channel_info_t info;
	snd_pcm_channel_params_t params;
	snd_pcm_channel_setup_t setup;
	snd_pcm_t *h = NULL;
	int rc;

	rc = pcm_open(a.mic_dev, SND_PCM_OPEN_CAPTURE, &h);
	if (rc < 0) {
		logmsg("mic: open %s: %s", a.mic_dev, snd_strerror(rc));
		return NULL;
	}
	memset(&info, 0, sizeof(info));
	info.channel = SND_PCM_CHANNEL_CAPTURE;
	if (snd_pcm_plugin_info(h, &info) == 0)
		logmsg("mic: %s rates %d-%d voices %d-%d formats 0x%x", a.mic_dev, info.min_rate, info.max_rate,
		       info.min_voices, info.max_voices, info.formats);
	memset(&params, 0, sizeof(params));
	params.channel = SND_PCM_CHANNEL_CAPTURE;
	params.mode = SND_PCM_MODE_BLOCK;
	params.start_mode = SND_PCM_START_DATA;
	params.stop_mode = SND_PCM_STOP_STOP;
	params.format.interleave = 1;
	params.format.format = SND_PCM_SFMT_S16_LE;
	params.format.rate = a.mic_rate;
	params.format.voices = a.mic_voices;
	params.buf.block.frag_size = a.mic_frag * a.mic_voices * 2;
	params.buf.block.frags_min = 1;
	params.buf.block.frags_max = a.mic_frags > 0 ? a.mic_frags : 1;
	params.format.special = 0x201;
	rc = snd_pcm_plugin_params(h, &params);
	if (rc < 0) {
		logmsg("mic: params %d Hz %d ch: %s (why %u)", a.mic_rate, a.mic_voices, snd_strerror(rc),
		       params.why_failed);
		snd_pcm_close(h);
		return NULL;
	}
	memset(&setup, 0, sizeof(setup));
	setup.channel = SND_PCM_CHANNEL_CAPTURE;
	*frag = params.buf.block.frag_size;
	if (snd_pcm_plugin_setup(h, &setup) == 0 && setup.buf.block.frag_size > 0) {
		*frag = setup.buf.block.frag_size;
		logmsg("mic: setup rate %d voices %d frag %d", setup.format.rate, setup.format.voices, *frag);
	}
	snd_pcm_plugin_prepare(h, SND_PCM_CHANNEL_CAPTURE);
	snd_pcm_capture_go(h);
	return h;
}

static void *mic_thread(void *arg)
{
	snd_pcm_t *h = NULL;
	uint8_t *buf = NULL, *mono = NULL, *out = NULL;
	int frag = 0;
	unsigned long reads = 0, errs = 0;

	(void)arg;
	audio_prio();
	for (;;) {
		int n, frames, i, stride;

		pthread_mutex_lock(&a.mic_lock);
		while (!a.mic_want && !h)
			pthread_cond_wait(&a.mic_cond, &a.mic_lock);
		if (!a.mic_want && h) {
			pthread_mutex_unlock(&a.mic_lock);
			snd_pcm_plugin_flush(h, SND_PCM_CHANNEL_CAPTURE);
			snd_pcm_close(h);
			h = NULL;
			logmsg("mic: closed after %lu reads, %lu errors", reads, errs);
			continue;
		}
		pthread_mutex_unlock(&a.mic_lock);
		if (!h) {
			h = mic_open(&frag);
			if (!h) {
				pthread_mutex_lock(&a.mic_lock);
				a.mic_want = 0;
				pthread_mutex_unlock(&a.mic_lock);
				continue;
			}
			free(buf);
			free(mono);
			free(out);
			buf = malloc(frag);
			mono = malloc(frag);
			resample_init(&a.mic_rs, a.mic_rate, 16000, 1);
			out = malloc(resample_max_out(&a.mic_rs, frag / 2) * 2);
			reads = errs = 0;
		}
		n = snd_pcm_plugin_read(h, buf, frag);
		if (n <= 0) {
			snd_pcm_channel_status_t st;

			errs++;
			memset(&st, 0, sizeof(st));
			st.channel = SND_PCM_CHANNEL_CAPTURE;
			snd_pcm_plugin_status(h, &st);
			if (errs < 5 || !(errs % 100))
				logmsg("mic: read %d status %d", n, st.status);
			snd_pcm_plugin_prepare(h, SND_PCM_CHANNEL_CAPTURE);
			snd_pcm_capture_go(h);
			if (errs > 50 && !reads) {
				pthread_mutex_lock(&a.mic_lock);
				a.mic_want = 0;
				pthread_mutex_unlock(&a.mic_lock);
			} else {
				struct timespec ts;

				mono_ts(&ts, mono_us() + 10000ULL);
				pthread_mutex_lock(&a.mic_lock);
				if (a.mic_want)
					pthread_cond_timedwait(&a.mic_cond, &a.mic_lock, &ts);
				pthread_mutex_unlock(&a.mic_lock);
			}
			continue;
		}
		reads++;
		stride = a.mic_voices * 2;
		frames = n / stride;
		for (i = 0; i < frames; i++) {
			mono[2 * i] = buf[i * stride + 2 * a.mic_chan];
			mono[2 * i + 1] = buf[i * stride + 2 * a.mic_chan + 1];
		}
		if (reads == 1)
			logmsg("mic: first read %d bytes", n);
		frames = (int)resample_run(&a.mic_rs, (const int16_t *)mono, frames, (int16_t *)out);
		if (a.mic_cb)
			a.mic_cb(out, frames * 2, mono_us());
	}
	return NULL;
}

void audio_mic(int on)
{
	if (!a.started)
		return;
	pthread_mutex_lock(&a.mic_lock);
	a.mic_want = on && a.mic_dev[0] && strcmp(a.mic_dev, "none");
	pthread_cond_signal(&a.mic_cond);
	pthread_mutex_unlock(&a.mic_lock);
}

void audio_stats(void)
{
	int i;

	for (i = 0; i < AUDIO_STREAMS; i++) {
		struct out *o = &a.out[i];

		if (o->ring && o->bytes)
			logmsg("audio %s: %llu bytes, %lu dropped, %lu underruns, %lu opens, %lu errors", names[i], o->bytes,
			       o->dropped, o->underruns, o->opens, o->errors);
	}
}

void audio_start(const struct audio_cfg *c, audio_state_cb state, audio_mic_cb mic)
{
	pthread_condattr_t ca;
	pthread_t t;
	int i, j;

	if (a.started)
		return;
	pthread_condattr_init(&ca);
	pthread_condattr_setclock(&ca, CLOCK_MONOTONIC);
	a.state = state;
	a.mic_cb = mic;
	for (i = 0; i < AUDIO_STREAMS; i++) {
		struct out *o = &a.out[i];

		o->cfg = c->out[i];
		o->index = i;
		o->target = i;
		o->gain = c->gain[i];
		pthread_mutex_init(&o->lock, NULL);
		pthread_cond_init(&o->cond, &ca);
		if (o->cfg.dev[0] == '=') {
			for (j = 0; j < AUDIO_STREAMS; j++)
				if (j != i && !strcmp(o->cfg.dev + 1, names[j]) && c->out[j].dev[0] != '=')
					o->target = j;
			logmsg("audio %s: into %s", names[i], names[o->target]);
			continue;
		}
		if (!o->cfg.dev[0] || !strcmp(o->cfg.dev, "none")) {
			logmsg("audio %s: off", names[i]);
			continue;
		}
		if (!strcmp(o->cfg.dev, "iom")) {
			o->cfg.rate = c->iom_rate > 0 ? c->iom_rate : o->cfg.src_rate;
			o->iom = 1;
		}
		o->cap = o->cfg.buf_ms * bytes_per_ms(&o->cfg);
		o->ring = malloc(o->cap);
		if (!o->ring)
			continue;
		logmsg("audio %s: %s (voice %s) %d Hz %d ch, conn %d/%d, prebuf %u ms, buf %u ms, idle %u ms, gain %d%%", names[i],
		       o->cfg.dev, o->cfg.vdev[0] ? o->cfg.vdev : "-", o->cfg.rate, o->cfg.voices, o->cfg.conn, o->cfg.vconn, o->cfg.prebuf_ms, o->cfg.buf_ms,
		       o->cfg.idle_ms, o->gain);
		pthread_create(&t, NULL, out_thread, o);
	}
	for (i = 0; i < AUDIO_STREAMS; i++) {
		struct out *o = &a.out[i], *t;

		if (o->target != i && !a.out[o->target].ring)
			o->target = i;
		t = &a.out[o->target];
		resample_init(&o->rs, c->out[i].src_rate, t->cfg.rate, t->cfg.voices);
		if (o->ring || o->target != i)
			logmsg("audio %s: %d Hz to %d Hz", names[i], c->out[i].src_rate, t->cfg.rate);
	}
	snprintf(a.mic_dev, sizeof(a.mic_dev), "%s", c->mic_dev);
	a.mic_rate = c->mic_rate;
	a.mic_voices = c->mic_voices > 0 ? c->mic_voices : 1;
	a.mic_chan = c->mic_chan < a.mic_voices ? c->mic_chan : 0;
	a.mic_frag = c->mic_frag > 0 ? c->mic_frag : 128;
	a.mic_frags = c->mic_frags;
	logmsg("mic: %s %d Hz %d ch, using channel %d, conn %d", a.mic_dev, a.mic_rate, a.mic_voices, a.mic_chan,
	       c->mic_conn);
	pthread_mutex_init(&a.mic_lock, NULL);
	pthread_cond_init(&a.mic_cond, &ca);
	pthread_condattr_destroy(&ca);
	pthread_create(&t, NULL, mic_thread, NULL);
	a.started = 1;
}

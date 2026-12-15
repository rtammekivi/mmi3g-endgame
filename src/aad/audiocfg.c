#include "audio.h"
#include "aa.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *const names[AUDIO_STREAMS] = { "media", "speech", "system" };

void audio_defaults(struct audio_cfg *c)
{
	int i;

	memset(c, 0, sizeof(*c));
	for (i = 0; i < AUDIO_STREAMS; i++) {
		c->out[i].src_rate = 16000;
		c->out[i].rate = 22050;
		c->out[i].voices = 1;
		c->out[i].prebuf_ms = 100;
		c->out[i].buf_ms = 1000;
		c->out[i].idle_ms = 1000;
		c->out[i].frags = 1;
		c->gain[i] = 100;
	}
	strcpy(c->out[AUDIO_MEDIA].dev, "iom");
	c->out[AUDIO_MEDIA].src_rate = 48000;
	c->out[AUDIO_MEDIA].rate = 44100;
	c->out[AUDIO_MEDIA].voices = 2;
	c->out[AUDIO_MEDIA].conn = 21;
	c->out[AUDIO_MEDIA].prebuf_ms = 200;
	c->out[AUDIO_MEDIA].buf_ms = 2000;
	c->out[AUDIO_MEDIA].idle_ms = 3000;
	c->out[AUDIO_MEDIA].frags = 2;
	strcpy(c->out[AUDIO_SPEECH].dev, "0,1");
	c->out[AUDIO_SPEECH].conn = -1;
	strcpy(c->out[AUDIO_SPEECH].vdev, "0,1");
	c->out[AUDIO_SPEECH].vconn = 117;
	c->out[AUDIO_SPEECH].prebuf_ms = 400;
	c->out[AUDIO_SPEECH].frags = 2;
	strcpy(c->out[AUDIO_SYSTEM].dev, "=speech");
	strcpy(c->mic_dev, "1,0");
	c->mic_rate = 11025;
	c->mic_voices = 8;
	c->mic_chan = 5;
	c->mic_conn = 113;
	c->mic_frag = 128;
	c->mic_frags = 1;
	c->restore = 1;
	c->media_offer = 1;
	strcpy(c->iom_out, "mixer:DSPOUT_TDM1_51_SAD");
	strcpy(c->iom_type, "trackplayer");
	c->iom_hold = 300;
	c->iom_back = 2000;
	c->iom_lead = 600;
	c->media_focus = 1;
	c->media_native = 1;
	c->media_playkey = AA_KEY_PLAY;
	c->media_skipdrop = 250;
	strcpy(c->mix_out, "mixer:DSPOUT_TDM1_51_SAD");
}

int audio_stream_of(int channel)
{
	switch (channel) {
	case AA_CH_MEDIA_AUDIO: return AUDIO_MEDIA;
	case AA_CH_SPEECH_AUDIO: return AUDIO_SPEECH;
	case AA_CH_SYSTEM_AUDIO: return AUDIO_SYSTEM;
	}
	return -1;
}

int audio_cfg_line(struct audio_cfg *c, const char *line)
{
	char key[32], val[48];
	const char *dot;
	long v;
	int i;

	if (sscanf(line, " %31s %47s", key, val) != 2 || key[0] == '#')
		return 0;
	v = strtol(val, NULL, 0);
	if (!strcmp(key, "restore")) {
		c->restore = (int)v;
		return 1;
	}
	if (!strcmp(key, "iom.out")) {
		snprintf(c->iom_out, sizeof(c->iom_out), "%s", val);
		return 1;
	}
	if (!strcmp(key, "iom.type")) {
		snprintf(c->iom_type, sizeof(c->iom_type), "%s", val);
		return 1;
	}
	if (!strcmp(key, "iom.hold")) {
		c->iom_hold = (int)v;
		return 1;
	}
	if (!strcmp(key, "iom.back")) {
		c->iom_back = (int)v;
		return 1;
	}
	if (!strcmp(key, "iom.lead")) {
		c->iom_lead = (int)v;
		return 1;
	}
	if (!strcmp(key, "iom.rate")) {
		c->iom_rate = (int)v;
		return 1;
	}
	if (!strcmp(key, "mix.out")) {
		snprintf(c->mix_out, sizeof(c->mix_out), "%s", val);
		return 1;
	}
	if (!strcmp(key, "mix.own")) {
		c->mix_own = (int)v;
		return 1;
	}
	if (!strcmp(key, "media.offer")) {
		c->media_offer = (int)v;
		return 1;
	}
	if (!strcmp(key, "media.focus")) {
		c->media_focus = (int)v;
		return 1;
	}
	if (!strcmp(key, "media.native")) {
		c->media_native = (int)v;
		return 1;
	}
	if (!strcmp(key, "media.playkey")) {
		c->media_playkey = (int)v;
		return 1;
	}
	if (!strcmp(key, "media.skipdrop")) {
		c->media_skipdrop = (int)v;
		return 1;
	}
	if (!strncmp(key, "mic.", 4)) {
		const char *k = key + 4;

		if (!strcmp(k, "dev"))
			snprintf(c->mic_dev, sizeof(c->mic_dev), "%s", val);
		else if (!strcmp(k, "rate"))
			c->mic_rate = (int)v;
		else if (!strcmp(k, "voices"))
			c->mic_voices = (int)v;
		else if (!strcmp(k, "chan"))
			c->mic_chan = (int)v;
		else if (!strcmp(k, "conn"))
			c->mic_conn = (int)v;
		else if (!strcmp(k, "frag"))
			c->mic_frag = (int)v;
		else if (!strcmp(k, "frags"))
			c->mic_frags = (int)v;
		else
			return -1;
		return 1;
	}
	dot = strchr(key, '.');
	if (!dot)
		return -1;
	for (i = 0; i < AUDIO_STREAMS; i++) {
		struct audio_stream_cfg *s = &c->out[i];
		const char *k = dot + 1;

		if (strncmp(key, names[i], dot - key) || names[i][dot - key])
			continue;
		if (!strcmp(k, "dev"))
			snprintf(s->dev, sizeof(s->dev), "%s", val);
		else if (!strcmp(k, "vdev"))
			snprintf(s->vdev, sizeof(s->vdev), "%s", val);
		else if (!strcmp(k, "vconn"))
			s->vconn = (int)v;
		else if (!strcmp(k, "rate"))
			s->rate = (int)v;
		else if (!strcmp(k, "voices"))
			s->voices = (int)v;
		else if (!strcmp(k, "conn"))
			s->conn = (int)v;
		else if (!strcmp(k, "prebuf"))
			s->prebuf_ms = (unsigned)v;
		else if (!strcmp(k, "buf"))
			s->buf_ms = (unsigned)v;
		else if (!strcmp(k, "idle"))
			s->idle_ms = (unsigned)v;
		else if (!strcmp(k, "frag"))
			s->frag = (int)v;
		else if (!strcmp(k, "frags"))
			s->frags = (int)v;
		else if (!strcmp(k, "gain"))
			c->gain[i] = (int)v;
		else if (!strcmp(k, "mix"))
			snprintf(s->mix, sizeof(s->mix), "%s", strcmp(val, "none") ? val : "");
		else
			return -1;
		return 1;
	}
	return -1;
}

int audio_cfg_load(struct audio_cfg *c, const char *path)
{
	char line[128];
	FILE *f = fopen(path, "r");
	int n = 0;

	if (!f)
		return -1;
	while (fgets(line, sizeof(line), f))
		if (audio_cfg_line(c, line) > 0)
			n++;
	fclose(f);
	return n;
}

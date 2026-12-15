#ifndef AAD_AUDIO_H
#define AAD_AUDIO_H

#include <stddef.h>
#include <stdint.h>

#define AUDIO_CFG_SAVED "/HBpersistence/aa_audio"
#define AUDIO_CFG "/fs/tmpfs/aa_audio"

enum { AUDIO_MEDIA, AUDIO_SPEECH, AUDIO_SYSTEM, AUDIO_STREAMS };

struct audio_stream_cfg {
	char dev[48];
	char vdev[48];
	int vconn;
	int src_rate;
	int rate;
	int voices;
	int conn;
	unsigned prebuf_ms;
	unsigned buf_ms;
	unsigned idle_ms;
	int frag;
	int frags;
	char mix[24];
};

struct audio_cfg {
	struct audio_stream_cfg out[AUDIO_STREAMS];
	char mic_dev[48];
	int mic_rate;
	int mic_voices;
	int mic_chan;
	int mic_conn;
	int mic_frag;
	int mic_frags;
	int restore;
	int media_offer;
	char iom_out[48];
	char iom_type[48];
	int iom_hold;
	int iom_back;
	int iom_lead;
	int iom_rate;
	int media_focus;
	int media_native;
	int media_playkey;
	int media_skipdrop;
	int gain[AUDIO_STREAMS];
	char mix_out[48];
	int mix_own;
};

void audio_defaults(struct audio_cfg *c);
int audio_cfg_line(struct audio_cfg *c, const char *line);
int audio_cfg_load(struct audio_cfg *c, const char *path);
int audio_stream_of(int channel);

typedef void (*audio_state_cb)(int stream, int playing, int voice);
typedef void (*audio_mic_cb)(const uint8_t *pcm, size_t len, uint64_t ts);

void audio_start(const struct audio_cfg *c, audio_state_cb state, audio_mic_cb mic);
void audio_put(int stream, const uint8_t *p, size_t n);
void audio_end(int stream);
void audio_flush_all(void);
void audio_mic(int on);
void audio_voice(int stream, int on);
void audio_stats(void);

#endif

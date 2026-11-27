#ifndef ASOUND_H
#define ASOUND_H

typedef struct snd_pcm snd_pcm_t;

#define SND_PCM_OPEN_PLAYBACK 1
#define SND_PCM_OPEN_CAPTURE 2

#define SND_PCM_CHANNEL_PLAYBACK 0
#define SND_PCM_CHANNEL_CAPTURE 1

#define SND_PCM_MODE_BLOCK 1

#define SND_PCM_SFMT_S16_LE 4
#define SND_PCM_SFMT_S16_BE 5

#define SND_PCM_START_DATA 1
#define SND_PCM_START_FULL 2
#define SND_PCM_STOP_STOP 1

#define SND_PCM_STATUS_READY 1
#define SND_PCM_STATUS_PREPARED 2
#define SND_PCM_STATUS_RUNNING 3
#define SND_PCM_STATUS_UNDERRUN 4
#define SND_PCM_STATUS_OVERRUN 5

#define PLUGIN_DISABLE_MMAP 2

typedef struct snd_pcm_channel_info {
    int subdevice;
    char subname[36];
    int channel;
    int zero1;
    int zero2[4];
    unsigned int flags;
    unsigned int formats;
    unsigned int rates;
    int min_rate;
    int max_rate;
    unsigned char reserved[812];
} snd_pcm_channel_info_t;

typedef struct snd_pcm_format {
    int interleave: 1;
    int format;
    int rate;
    int voices;
    int special;
    unsigned char reserved[124];
} snd_pcm_format_t;

typedef struct snd_pcm_channel_params {
    int channel;
    int mode;
    unsigned char sync[16];
    snd_pcm_format_t format;
    unsigned char digital[304];
    int start_mode;
    int stop_mode;
    int time: 1, ust_time: 1;
    unsigned int why_failed;
    union {
        struct {
            int frag_size;
            int frags_min;
            int frags_max;
        } block;
        unsigned char reserved[128];
    } buf;
    unsigned char reserved[136];
} snd_pcm_channel_params_t;

typedef struct snd_mixer_group {
    unsigned char data[496];
} snd_mixer_group_t;

typedef struct snd_pcm_channel_setup {
    int channel;
    int mode;
    snd_pcm_format_t format;
    unsigned char digital[304];
    union {
        struct {
            int frag_size;
        } block;
        unsigned char reserved[160];
    } buf;
    snd_mixer_group_t *mixer_gid;
    unsigned char reserved[108];
} snd_pcm_channel_setup_t;

typedef struct snd_pcm_channel_status {
    int channel;
    int mode;
    int status;
    unsigned int scount;
    unsigned char stime[16];
    unsigned int frag;
    unsigned int count;
    unsigned char reserved[144];
} snd_pcm_channel_status_t;

int snd_pcm_open(snd_pcm_t **handle, int card, int device, int mode);
int snd_pcm_open_name(snd_pcm_t **handle, const char *name, int mode);
int snd_pcm_close(snd_pcm_t *handle);
int snd_pcm_plugin_info(snd_pcm_t *handle, snd_pcm_channel_info_t *info);
int snd_pcm_plugin_params(snd_pcm_t *handle, snd_pcm_channel_params_t *params);
int snd_pcm_plugin_setup(snd_pcm_t *handle, snd_pcm_channel_setup_t *setup);
int snd_pcm_plugin_status(snd_pcm_t *handle, snd_pcm_channel_status_t *status);
int snd_pcm_plugin_prepare(snd_pcm_t *handle, int channel);
int snd_pcm_plugin_flush(snd_pcm_t *handle, int channel);
int snd_pcm_plugin_playback_drain(snd_pcm_t *handle);
int snd_pcm_plugin_set_disable(snd_pcm_t *handle, unsigned int plugins);
int snd_pcm_plugin_read(snd_pcm_t *handle, void *buffer, int size);
int snd_pcm_plugin_write(snd_pcm_t *handle, const void *buffer, int size);
int snd_pcm_capture_go(snd_pcm_t *handle);

#endif

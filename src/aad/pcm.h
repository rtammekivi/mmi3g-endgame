#ifndef AAD_PCM_H
#define AAD_PCM_H

#include <sys/asound.h>

typedef struct snd_pcm snd_pcm_t;

#define SND_PCM_OPEN_PLAYBACK 1
#define SND_PCM_OPEN_CAPTURE 2
#define PLUGIN_DISABLE_MMAP 2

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
ssize_t snd_pcm_plugin_read(snd_pcm_t *handle, void *buffer, size_t size);
ssize_t snd_pcm_plugin_write(snd_pcm_t *handle, const void *buffer, size_t size);
int snd_pcm_capture_go(snd_pcm_t *handle);
const char *snd_strerror(int err);

#endif

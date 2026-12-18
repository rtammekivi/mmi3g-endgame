#ifndef AAD_PLAYER_H
#define AAD_PLAYER_H

#include <stddef.h>
#include <stdint.h>

#define PLAYER_PATH "/dev/aad/player"

enum { PLAYER_PLAY = 1, PLAYER_STOP, PLAYER_PAUSE, PLAYER_NEXT, PLAYER_PREV, PLAYER_CLOSED };

struct player_io {
	void (*command)(int cmd);
	void (*log)(const char *fmt, ...);
	void (*reading)(void);
};

int player_start(const char *path, int rate, int voices, const struct player_io *io);
void player_pcm(const uint8_t *pcm, size_t n);
void player_session(int on);
void player_playing(int on);
void player_flush(void);
void player_position(int seconds);
void player_meta(const char *title, const char *artist, const char *album, int seconds);
int player_wanted(void);
int player_reading(void);
long player_await(unsigned fresh_ms, unsigned limit_ms);
void player_detach(void);

#endif

#ifndef AAD_PLAYER_H
#define AAD_PLAYER_H

#define PLAYER_PATH "/dev/aad/player"
#define PLAYER_DCMD_FEED 0x40500530
#define PLAYER_DCMD_CLOCK 0x80040531

enum { PLAYER_PLAY = 1, PLAYER_STOP, PLAYER_PAUSE, PLAYER_NEXT, PLAYER_PREV, PLAYER_CLOSED, PLAYER_CLOCK_OFF, PLAYER_CLOCK_ON,
       PLAYER_FLUSHING, PLAYER_FLUSHED };

struct player_io {
	void (*command)(int cmd);
	void (*log)(const char *fmt, ...);
};

int player_start(const char *path, const char *feed, int rate, const struct player_io *io);
void player_session(int on);
void player_playing(int on);
void player_flush(void);
void player_position(int seconds);
void player_meta(const char *title, const char *artist, const char *album, int seconds);
int player_wanted(void);
long player_await(unsigned fresh_ms, unsigned limit_ms);
void player_detach(void);

#endif

#ifndef AAD_FOCUS_H
#define AAD_FOCUS_H

enum { FOCUS_MEDIA, FOCUS_SPEECH, FOCUS_SYSTEM, FOCUS_MIC, FOCUS_VOICE, FOCUS_SLOTS };

struct focus_io {
	void (*hmi)(const char *line);
	void (*phone)(int state);
	void (*log)(const char *fmt, ...);
};

void focus_init(const int conn[FOCUS_SLOTS], int restore, const struct focus_io *io);
void focus_session(int on);
void focus_hmi(int connected);
void focus_phone(int type);
void focus_active(int slot, int on);
void focus_am(const char *line);
int focus_state(int slot);

#endif

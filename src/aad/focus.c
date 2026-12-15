#include "focus.h"
#include "aa.h"

#include <pthread.h>
#include <stdio.h>
#include <string.h>

enum { S_IDLE, S_REQUESTED, S_STARTED, S_AUDIBLE, S_PAUSED };

static const char *const slot_names[FOCUS_SLOTS] = { "media", "speech", "system", "mic", "voice" };
static const char *const state_names[] = { "idle", "requested", "started", "audible", "paused" };

static struct {
	pthread_mutex_t lock;
	struct focus_io io;
	int conn[FOCUS_SLOTS];
	int state[FOCUS_SLOTS];
	int active[FOCUS_SLOTS];
	int restore;
	int prev;
	int told_loss;
	int navconn;
	int session;
	int hmi;
	char out[8][24];
	int nout;
	int phone[4];
	int nphone;
} f = { PTHREAD_MUTEX_INITIALIZER };

static void out(const char *fmt, int a)
{
	if (f.nout < 8)
		snprintf(f.out[f.nout++], sizeof(f.out[0]), fmt, a);
}

static void phone(int state)
{
	if (f.nphone < 4)
		f.phone[f.nphone++] = state;
}

static void flush(void)
{
	char lines[8][24];
	int phones[4];
	int i, n = f.nout, np = f.nphone;

	memcpy(lines, f.out, sizeof(lines));
	memcpy(phones, f.phone, sizeof(phones));
	f.nout = 0;
	f.nphone = 0;
	pthread_mutex_unlock(&f.lock);
	for (i = 0; i < n; i++)
		if (f.io.hmi)
			f.io.hmi(lines[i]);
	for (i = 0; i < np; i++)
		if (f.io.phone)
			f.io.phone(phones[i]);
}

static int conn_of(int slot)
{
	return f.conn[slot] < 0 ? f.navconn : f.conn[slot];
}

static int holds(int st)
{
	return st == S_STARTED || st == S_AUDIBLE;
}

static int shown(int st)
{
	return holds(st) || st == S_PAUSED;
}

static void set(int slot, int st)
{
	if (slot == FOCUS_MEDIA && shown(st) != shown(f.state[slot]) && f.hmi)
		out("MEDIA %d\n", shown(st));
	if (f.state[slot] != st && f.io.log)
		f.io.log("focus %s conn %d: %s -> %s", slot_names[slot], conn_of(slot), state_names[f.state[slot]],
			 state_names[st]);
	f.state[slot] = st;
}

static int slot_of(int conn)
{
	int i;

	for (i = 0; i < FOCUS_SLOTS; i++)
		if (conn_of(i) == conn && conn > 0)
			return i;
	return -1;
}

static int own_busy(void)
{
	return (conn_of(FOCUS_MIC) && f.state[FOCUS_MIC] != S_IDLE) ||
	       (conn_of(FOCUS_VOICE) && f.state[FOCUS_VOICE] != S_IDLE);
}

static void request(int slot)
{
	if (!conn_of(slot) || !f.hmi || !f.session)
		return;
	if (f.state[slot] != S_IDLE)
		return;
	if (slot == FOCUS_MEDIA && f.restore)
		out("AM E %d\n", 0);
	out("AM R %d\n", conn_of(slot));
	set(slot, S_REQUESTED);
}

static void release(int slot)
{
	if (!conn_of(slot) || f.state[slot] == S_IDLE)
		return;
	if (f.hmi)
		out("AM X %d\n", conn_of(slot));
	set(slot, S_IDLE);
	if (slot == FOCUS_MEDIA && f.restore && f.prev > 0 && f.prev != conn_of(slot) && f.hmi) {
		if (f.io.log)
			f.io.log("focus: giving the speakers back to conn %d", f.prev);
		out("AM R %d\n", f.prev);
	}
}

void focus_init(const int conn[FOCUS_SLOTS], int restore, const struct focus_io *io)
{
	pthread_mutex_lock(&f.lock);
	memcpy(f.conn, conn, sizeof(f.conn));
	f.restore = restore;
	f.navconn = 117;
	f.io = *io;
	pthread_mutex_unlock(&f.lock);
}

void focus_session(int on)
{
	int i;

	pthread_mutex_lock(&f.lock);
	f.session = on;
	if (!on) {
		for (i = FOCUS_SLOTS - 1; i >= 0; i--) {
			f.active[i] = 0;
			release(i);
		}
		f.prev = 0;
	}
	flush();
}

void focus_hmi(int connected)
{
	int i;

	pthread_mutex_lock(&f.lock);
	f.hmi = connected;
	for (i = 0; i < FOCUS_SLOTS; i++)
		if (connected && f.conn[i] < 0) {
			out("AM N %d\n", 0);
			break;
		}
	for (i = 0; i < FOCUS_SLOTS; i++) {
		if (!connected)
			set(i, S_IDLE);
		else if (f.active[i])
			request(i);
	}
	flush();
}

void focus_phone(int type)
{
	pthread_mutex_lock(&f.lock);
	if (type == 1 && f.session)
		request(FOCUS_MEDIA);
	else if (type == 4 && !f.active[FOCUS_MEDIA])
		release(FOCUS_MEDIA);
	flush();
}

void focus_active(int slot, int on)
{
	if (slot < 0 || slot >= FOCUS_SLOTS)
		return;
	pthread_mutex_lock(&f.lock);
	f.active[slot] = on;
	if (on) {
		request(slot);
	} else if (slot != FOCUS_MEDIA) {
		release(slot);
	}
	flush();
}

void focus_am(const char *line)
{
	char ev[16];
	int conn = 0, arg = 0, n, slot;

	n = sscanf(line, "AM %15s %d %d", ev, &conn, &arg);
	if (n < 2)
		return;
	pthread_mutex_lock(&f.lock);
	if (!strcmp(ev, "NAV")) {
		if (conn > 0) {
			for (slot = 0; slot < FOCUS_SLOTS; slot++)
				if (f.conn[slot] < 0 && f.state[slot] != S_IDLE)
					break;
			if (slot == FOCUS_SLOTS)
				f.navconn = conn;
		}
		if (f.io.log)
			f.io.log("focus: navigation prompts use conn %d", f.navconn);
		flush();
		return;
	}
	if (!strcmp(ev, "ENT")) {
		if (conn > 0 && slot_of(conn) < 0)
			f.prev = conn;
		if (f.io.log)
			f.io.log("focus: active entertainment conn %d, restore to %d", conn, f.prev);
		flush();
		return;
	}
	slot = slot_of(conn);
	if (slot < 0) {
		flush();
		return;
	}
	if (!strcmp(ev, "START")) {
		if (f.state[slot] != S_IDLE) {
			int was_paused = f.state[slot] == S_PAUSED;

			out("AM F %d\n", conn);
			set(slot, S_STARTED);
			if (slot == FOCUS_MEDIA && was_paused && f.told_loss)
				phone(AA_FOCUS_GAIN);
			if (slot == FOCUS_MEDIA)
				f.told_loss = 0;
		}
	} else if (!strcmp(ev, "FADED")) {
		if (f.state[slot] != S_IDLE)
			set(slot, S_AUDIBLE);
	} else if (!strcmp(ev, "PAUSE")) {
		out("AM D %d\n", conn);
		if (f.state[slot] != S_IDLE) {
			set(slot, S_PAUSED);
			if (slot == FOCUS_MEDIA && !own_busy()) {
				phone(AA_FOCUS_LOSS_TRANSIENT);
				f.told_loss = 1;
			}
		}
	} else if (!strcmp(ev, "STOP") || !strcmp(ev, "ERROR")) {
		out("AM D %d\n", conn);
		if (f.state[slot] != S_IDLE) {
			set(slot, S_IDLE);
			if (slot == FOCUS_MEDIA) {
				f.prev = 0;
				f.told_loss = 0;
				phone(AA_FOCUS_LOSS);
			}
		}
	}
	flush();
}

int focus_state(int slot)
{
	int st;

	pthread_mutex_lock(&f.lock);
	st = slot >= 0 && slot < FOCUS_SLOTS ? f.state[slot] : 0;
	pthread_mutex_unlock(&f.lock);
	return st;
}

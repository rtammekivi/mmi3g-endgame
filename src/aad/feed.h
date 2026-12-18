#ifndef AAD_FEED_H
#define AAD_FEED_H

#include <stddef.h>
#include <stdint.h>

#define FEED_WAIT (-1L)
#define FEED_AUS 4096
#define FEED_IOV 12
#define FEED_HOLD_MS 10000
#define FEED_SEI_LEN 32
#define FEED_CROP_EXTRA 64

struct feed_au {
	uint64_t off;
	uint64_t ms;
};

struct feed {
	uint8_t *ring;
	size_t size;
	uint64_t head;
	struct feed_au au[FEED_AUS];
	unsigned naus;
	uint8_t *sps, *pps, *idr;
	size_t sps_len, pps_len, idr_len;
	uint64_t idr_start, idr_end;
	unsigned idr_seq;
	unsigned epoch;
	int active;
	int want_idr;
	unsigned pad_ms;
	unsigned lag_ms;
	uint64_t far;
	uint8_t *fill;
	size_t fill_len;
	uint8_t *zero;
	size_t zero_len;
};

struct feed_reader {
	int synced;
	unsigned epoch;
	int want;
	int hold;
	uint64_t hold_ms;
	uint64_t pre_start;
	uint8_t *pre;
	uint8_t *old;
	size_t pre_len;
	uint64_t live;
	uint64_t base;
	uint64_t wait_ms;
	uint64_t due_ms;
	int waiting;
	unsigned resyncs;
	unsigned overruns;
	unsigned pads;
	unsigned fars;
	unsigned jumps;
	unsigned switches;
};

struct feed_iov {
	const uint8_t *p;
	size_t n;
};

size_t feed_ts_sei(uint8_t *out, uint64_t us);
int feed_has_picture(const uint8_t *p, size_t n);
int feed_has_idr(const uint8_t *p, size_t n);
size_t feed_pad_sei(uint8_t *out, size_t total);
size_t feed_crop(const uint8_t *p, size_t n, unsigned width, int left, uint8_t *out);
int feed_init(struct feed *f, size_t size);
void feed_reset(struct feed *f);
void feed_stop(struct feed *f);
void feed_put(struct feed *f, const uint8_t *p, size_t n, uint64_t ms);
int feed_ready(const struct feed *f);
int feed_take_want_idr(struct feed *f);
void feed_reader_init(struct feed_reader *r);
void feed_reader_free(struct feed_reader *r);
void feed_reader_seek(struct feed_reader *r, uint64_t off);
unsigned feed_reader_lag(const struct feed *f, const struct feed_reader *r, uint64_t pos, uint64_t ms);
unsigned feed_undecoded(const struct feed *f, const struct feed_reader *r, uint64_t pos, uint64_t ms, size_t behind,
			size_t per_au, unsigned *unread, unsigned *age_ms);
long feed_read(struct feed *f, struct feed_reader *r, uint64_t off, size_t want, uint64_t ms, struct feed_iov *iov,
	       int *niov);

#endif

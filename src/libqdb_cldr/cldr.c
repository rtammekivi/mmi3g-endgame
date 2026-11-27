#include <alloca.h>
#include <errno.h>
#include <fcntl.h>
#include <libgen.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

__SRCVERSION("cldr.c $Rev$");

typedef struct sqlite3_context sqlite3_context;
typedef struct Mem sqlite3_value;
extern void *sqlite3_user_data(sqlite3_context *);
extern const unsigned char *sqlite3_value_text(sqlite3_value *);
extern void *sqlite3_malloc(int);
extern void sqlite3_free(void *);
extern void sqlite3_result_text(sqlite3_context *, const char *, int, void (*)(void *));

#define SWAP16(v) ((((v) >> 8) & 0xff) | (((v) & 0xff) << 8))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define NCE(len) (((len) + 16) * 4)

union levels {
	unsigned long all;
	unsigned char level[4];
};

struct ce {
	unsigned short w[4];
};

struct contraction {
	wchar_t cp;
	struct ce ce;
};

struct cldr_header {
	char locale[16];
	unsigned short maxstrength;
	unsigned short strength;
	union levels backwards;
	unsigned short vartop;
	unsigned short casexor;
	unsigned first;
	unsigned last;
	unsigned pagesize;
	unsigned elem_off, elem_size;
	unsigned page_off, page_size;
	unsigned exp_off, exp_size;
	unsigned contr_off, contr_size;
};

struct cldr {
	char locale[16];
	int strength;
	union levels backwards;
	unsigned short vartop;
	unsigned short casexor;
	unsigned first;
	unsigned last;
	unsigned firstpage;
	unsigned pagesize;
	struct ce *elements;
	struct ce **pages;
	struct ce *expansions;
	struct contraction *contractions;
};

struct qdb_collation {
	char *name;
	int encoding;
	void *arg;
	int (*compare)(void *, int, const void *, int, const void *);
	int (*setup)(void *, const void *, int, char **);
};

struct qdb_function {
	char *name;
	int encoding;
	int narg;
	void *arg;
	void (*func)(sqlite3_context *, int, sqlite3_value **);
	void (*step)(sqlite3_context *, int, sqlite3_value **);
	void (*final)(sqlite3_context *);
};

static const struct ce ignorable = {{0}};

static int keycmp(const unsigned short *a, int alen, const unsigned short *b, int blen)
{
	int len, res, r, ret;

	len = alen;
	if ((res = alen > blen))
		len = blen;
	else if (alen != blen)
		res = -1;
	r = memcmp(a, b, len * 2);
	if (r)
		ret = r;
	else
		ret = res;
	return ret;
}

static struct ce *lookup(struct cldr *c, unsigned cp)
{
	unsigned page;
	struct ce *e;

	if (cp >= c->first && cp <= c->last) {
		page = cp / c->pagesize;
		if ((e = c->pages[page - c->firstpage]) != NULL) {
			e += cp - page * c->pagesize;
			if (memcmp(e, &ignorable, sizeof(*e)))
				return e;
		}
	}
	return NULL;
}

static void shift(struct cldr *c, struct ce *ce, int n)
{
	for (; n > 0; ce++, n--) {
		if (ce->w[0] && SWAP16(ce->w[0]) < c->vartop) {
			ce->w[3] = ce->w[0];
			ce->w[0] = ce->w[1] = ce->w[2] = 0;
			break;
		}
	}
}

static int getce(struct cldr *c, struct ce *ce, int n, const char *s, int len)
{
	struct ce *start, *e;
	struct contraction *k;
	wchar_t wc;
	int count, l, l2;

	count = 0;
	n--;
	while (len && (l = mbtowc(&wc, s, 8)) != 0) {
		start = ce;
		if (count >= n || l == -1 || wc > 0x10ffff) {
			ce->w[0] = ce->w[1] = ce->w[2] = ce->w[3] = 0;
			count++;
			break;
		}
		if ((e = lookup(c, wc)) != NULL) {
			while (e->w[0] == 0xffff && e->w[1] == 0xfeff) {
				if (len <= l || (l2 = mbtowc(&wc, s + l, 8)) <= 0)
					wc = l2 = 0;
				for (k = c->contractions + e->w[2]; k->cp; k++) {
					if (k->cp == wc) {
						s += l2;
						len -= l2;
						break;
					}
				}
				e = &k->ce;
			}
			if (e->w[0] == 0xffff && e->w[1] == 0xffff) {
				memcpy(ce, c->expansions + e->w[2], e->w[3] * sizeof(*ce));
				ce += e->w[3];
				count += e->w[3];
			} else {
				memcpy(ce, e, sizeof(*ce));
				ce++;
				count++;
			}
		} else {
			ce[0].w[0] = SWAP16((wc >> 15) + 0xfbc0);
			ce[0].w[1] = ce[0].w[2] = 0xffff;
			ce[0].w[3] = 0;
			ce[1].w[0] = SWAP16((wc & 0x7fff) | 0x8000);
			ce[1].w[1] = ce[1].w[2] = ce[1].w[3] = 0;
			ce += 2;
			count += 2;
		}
		if (c->vartop)
			shift(c, start, ce - start);
		s += l;
		len -= l;
	}
	return count;
}

static int makekey(struct cldr *c, unsigned short *key, struct ce *ce, int n)
{
	int len, level, i;
	unsigned short w;

	len = 0;
	for (level = 0; level < c->strength; level++) {
		if (level) {
			*key++ = 0;
			len++;
		}
		if (c->backwards.level[level]) {
			for (i = n - 1; i >= 0; i--) {
				if ((w = ce[i].w[level]) != 0) {
					*key = level == 2 && c->casexor ? w ^ c->casexor : w;
					key++;
					len++;
				}
			}
		} else {
			for (i = 0; i < n; i++) {
				if ((w = ce[i].w[level]) != 0) {
					*key = level == 2 && c->casexor ? w ^ c->casexor : w;
					key++;
					len++;
				}
			}
		}
	}
	return len;
}

static int asciicmp(struct cldr *c, const char *s1, const char *s2)
{
	unsigned c1, c2;
	unsigned short p1, p2;
	struct ce *e1, *e2;

	if ((c1 = *s1) <= 0x7f && (c2 = *s2) <= 0x7f
	    && (e1 = lookup(c, c1)) != NULL && (e2 = lookup(c, c2)) != NULL) {
		p1 = SWAP16(e1->w[0]);
		p2 = SWAP16(e2->w[0]);
		if (p1 != p2 && !c->backwards.level[0]
		    && p1 != 0 && p1 != 0xffff && p1 >= c->vartop
		    && p2 != 0 && p2 != 0xffff && p2 >= c->vartop)
			return p1 > p2 ? 1 : -1;
	}
	return 0;
}

int CLDRsort(void *arg, int len1, const void *s1, int len2, const void *s2)
{
	struct cldr *c = arg;
	struct ce *ces;
	unsigned short *k1, *k2;
	int n, nce, kl1, r;

	if (!c->strength)
		return 0;
	if ((r = asciicmp(c, len1 ? s1 : "", len2 ? s2 : "")) != 0)
		return r;
	if ((ces = alloca((nce = NCE(MAX(len1, len2))) * sizeof(*ces))) == NULL)
		return 0;
	n = getce(c, ces, nce, s1, len1);
	if ((k1 = alloca((n + 1) * c->strength * sizeof(*k1))) == NULL)
		return 1;
	kl1 = makekey(c, k1, ces, n);
	n = getce(c, ces, nce, s2, len2);
	if ((k2 = alloca((n + 1) * c->strength * sizeof(*k2))) == NULL)
		return -1;
	return keycmp(k1, kl1, k2, makekey(c, k2, ces, n));
}

static void cldr_free(struct cldr *c)
{
	free(c->contractions);
	free(c->expansions);
	free(c->pages);
	free(c->elements);
	memset(c, 0, sizeof(*c));
}

static int cldr_default(struct cldr *c)
{
	unsigned cp;

	strcpy(c->locale, "US-ASCII");
	c->strength = 1;
	c->backwards.all = 0;
	c->vartop = 0;
	c->casexor = 0;
	c->first = 1;
	c->last = 127;
	c->pagesize = 128;
	c->firstpage = 0;
	if ((c->pages = malloc(sizeof(*c->pages))) != NULL
	    && (c->elements = malloc(c->pagesize * sizeof(*c->elements))) != NULL) {
		memset(c->pages[0] = c->elements, 0, c->pagesize * sizeof(*c->elements));
		for (cp = c->first; cp <= c->last; cp++)
			c->elements[cp].w[0] = SWAP16(cp);
		c->expansions = NULL;
		c->contractions = NULL;
		return 0;
	}
	cldr_free(c);
	return ENOMEM;
}

static char *opts[] = { "strength", "variable", "lcase", "ucase", NULL };

static int cldr_tables(struct cldr *c, int fd, struct cldr_header *h)
{
	struct ce *e, *eend;
	struct contraction *k, *kend;
	char *map;
	int n, i, j;

	n = h->elem_size;
	if ((c->elements = malloc(n)) == NULL)
		return ENOMEM;
	if (pread(fd, c->elements, n, h->elem_off) != n)
		return EIO;
	for (e = c->elements, eend = e + n / sizeof(*e); e < eend; e++) {
		if (e->w[0] == 0xffff && (e->w[1] == 0xffff || e->w[1] == 0xfeff)) {
			e->w[2] = SWAP16(e->w[2]);
			e->w[3] = SWAP16(e->w[3]);
		}
	}
	n = h->page_size;
	if ((map = alloca(n)) == NULL)
		return ENOMEM;
	if (pread(fd, map, n, h->page_off) != n)
		return EIO;
	if ((c->pages = malloc(n * sizeof(*c->pages))) == NULL)
		return ENOMEM;
	for (j = 0, i = 0; i < n; i++) {
		c->pages[i] = map[i] ? c->elements + j : NULL;
		if (map[i])
			j += c->pagesize;
	}
	n = h->exp_size;
	if ((c->expansions = malloc(n)) == NULL && n)
		return ENOMEM;
	if (pread(fd, c->expansions, n, h->exp_off) != n)
		return EIO;
	n = h->contr_size;
	if ((c->contractions = malloc(n)) == NULL && n)
		return ENOMEM;
	if (pread(fd, c->contractions, n, h->contr_off) != n)
		return EIO;
	for (k = c->contractions, kend = k + n / sizeof(*k); k < kend; k++) {
		if (k->ce.w[0] == 0xffff && (k->ce.w[1] == 0xffff || k->ce.w[1] == 0xfeff)) {
			k->ce.w[2] = SWAP16(k->ce.w[2]);
			k->ce.w[3] = SWAP16(k->ce.w[3]);
		}
	}
	return 0;
}

static int cldr_options(char *s, int *strength, unsigned *variable, int *ucase)
{
	char *value, *end;

	*strength = -5;
	*variable = -1;
	*ucase = 0;
	while (s && *s) {
		switch (getsubopt(&s, opts, &value)) {
		case 0:
			if (!value || (*strength = strtol(value, &end, 0)) <= 0 || *strength > 4)
				return EINVAL;
			break;
		case 1:
			if (!value || (*variable = strtol(value, &end, 0)) > 0x10ffff)
				return EINVAL;
			break;
		case 2:
			if (value)
				return EINVAL;
			*ucase = -1;
			break;
		case 3:
			if (value)
				return EINVAL;
			*ucase = 1;
			break;
		default:
			return EINVAL;
		}
	}
	return 0;
}

static int cldr_load(struct cldr *c, char *s, char **errmsg)
{
	struct cldr_header h;
	char path[256];
	char *save, *locale, *dir;
	int strength, ucase, fd, err, maxstrength;
	unsigned variable;
	struct ce *e;

	locale = strtok_r(s, ",", &save);
	if (cldr_options(strtok_r(NULL, "", &save), &strength, &variable, &ucase))
		goto einval;
	if ((dir = getenv("QDB_CLDR_PATH")) == NULL)
		dir = "/etc/cldr";
	if (!pathfind_r(dir, locale, "rfs", path, sizeof(path)))
		goto enoent;
	if ((fd = open(path, O_RDONLY)) == -1)
		goto eerrno;
	if (pread(fd, &h, sizeof(h), 0) != sizeof(h))
		goto eio;
	strcpy(c->locale, h.locale);
	maxstrength = h.maxstrength;
	c->strength = h.strength;
	c->backwards = h.backwards;
	c->vartop = h.vartop;
	c->casexor = ucase > 0 ? h.casexor : 0;
	c->first = h.first;
	c->last = h.last;
	c->pagesize = h.pagesize;
	c->firstpage = h.first / h.pagesize;
	if ((err = cldr_tables(c, fd, &h)) != 0)
		goto eclose;
	close(fd);
	if (strength != -5 && strength <= maxstrength)
		c->strength = strength;
	if (variable == 0)
		c->vartop = 0;
	else if ((e = lookup(c, variable)) != NULL && e->w[0])
		c->vartop = SWAP16(e->w[0]) + 1;
	return 0;
eio:
	err = EIO;
eclose:
	close(fd);
	goto fail;
eerrno:
	err = errno;
	goto fail;
enoent:
	err = ENOENT;
	*errmsg = "unknown collation locale";
	goto fail;
einval:
	err = EINVAL;
	*errmsg = "unknown collation option";
fail:
	cldr_free(c);
	return err;
}

int CLDRsetup(void *arg, const void *data, int len, char **errmsg)
{
	struct cldr *c = arg;
	char *s;

	*errmsg = NULL;
	cldr_free(c);
	if (!data || !len)
		return cldr_default(c);
	if ((s = alloca(len + 1)) != NULL) {
		memcpy(s, data, len);
		s[len] = '\0';
		return cldr_load(c, s, errmsg);
	}
	return ENOMEM;
}

void CLDRkey(sqlite3_context *ctx, int argc, sqlite3_value **argv)
{
	struct cldr *c;
	const char *s;
	struct ce *ces;
	unsigned short *key;
	char *buf;
	int len, n, kl, off, i;

	if ((c = sqlite3_user_data(ctx)) == NULL || !c->strength)
		return;
	if ((s = (const char *)sqlite3_value_text(argv[0])) == NULL)
		return;
	if ((ces = alloca((n = NCE(len = strlen(s))) * sizeof(*ces))) == NULL)
		return;
	if ((n = getce(c, ces, n, s, len)) == 0)
		return;
	if ((key = alloca((n + 1) * c->strength * sizeof(*key))) == NULL)
		return;
	if ((kl = makekey(c, key, ces, n)) == 0)
		return;
	if ((buf = sqlite3_malloc(len = kl * 5)) == NULL)
		return;
	for (off = 0, i = 0; i < kl; i++)
		off += sprintf(buf + off, "%s%04X", i ? "." : "", SWAP16(key[i]));
	sqlite3_result_text(ctx, buf, len, sqlite3_free);
}

static struct cldr cldr_ctx = { "" };

struct qdb_collation cldr = { "cldr", 1, &cldr_ctx, CLDRsort, CLDRsetup };
struct qdb_function cldrsk = { "cldr", 1, 1, &cldr_ctx, CLDRkey, NULL, NULL };

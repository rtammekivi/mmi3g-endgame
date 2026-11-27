#include <alloca.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include "ipodfs.h"

__SRCVERSION("config.c $Rev$");

#define MODULE				"IPOD(config)"

enum {
	CC_SPACE = -1,
	CC_ALPHA = -2,
	CC_ANY = -3,
	CC_DIGIT = -4
};

enum {
	CA_SKIP = 1,
	CA_TOKEN,
	CA_KEEP,
	CA_ERROR,
	CA_END
};

struct config_state {
	unsigned char			state;
	signed char				cclass;
	unsigned char			action;
	unsigned char			next;
};

static const struct config_state config_states[] = {
	{ 1, CC_SPACE, CA_SKIP, 1 },
	{ 1, '\n', CA_SKIP, 1 },
	{ 1, '#', CA_SKIP, 5 },
	{ 1, ';', CA_SKIP, 5 },
	{ 1, '[', CA_TOKEN, 10 },
	{ 1, CC_ALPHA, CA_TOKEN, 20 },
	{ 1, CC_ANY, CA_ERROR, 5 },
	{ 5, '\n', CA_SKIP, 1 },
	{ 5, CC_ANY, CA_SKIP, 5 },
	{ 6, '\n', CA_END, 1 },
	{ 6, CC_SPACE, CA_SKIP, 6 },
	{ 6, '#', CA_END, 5 },
	{ 6, ';', CA_END, 5 },
	{ 6, CC_ANY, CA_ERROR, 5 },
	{ 10, CC_SPACE, CA_SKIP, 10 },
	{ 10, CC_ALPHA, CA_TOKEN, 11 },
	{ 10, '\n', CA_ERROR, 1 },
	{ 10, CC_ANY, CA_ERROR, 5 },
	{ 11, CC_ALPHA, CA_TOKEN, 11 },
	{ 11, CC_DIGIT, CA_TOKEN, 11 },
	{ 11, '_', CA_TOKEN, 11 },
	{ 11, ']', CA_TOKEN, 6 },
	{ 11, CC_SPACE, CA_SKIP, 12 },
	{ 11, '\n', CA_ERROR, 1 },
	{ 11, CC_ANY, CA_ERROR, 5 },
	{ 12, ']', CA_TOKEN, 6 },
	{ 12, CC_SPACE, CA_SKIP, 12 },
	{ 12, '\n', CA_ERROR, 1 },
	{ 12, CC_ANY, CA_ERROR, 5 },
	{ 20, CC_ALPHA, CA_TOKEN, 20 },
	{ 20, CC_DIGIT, CA_TOKEN, 20 },
	{ 20, '_', CA_TOKEN, 20 },
	{ 20, '.', CA_TOKEN, 20 },
	{ 20, CC_SPACE, CA_SKIP, 21 },
	{ 20, '=', CA_TOKEN, 22 },
	{ 20, '\n', CA_ERROR, 1 },
	{ 20, CC_ANY, CA_ERROR, 5 },
	{ 21, CC_SPACE, CA_SKIP, 21 },
	{ 21, '=', CA_TOKEN, 22 },
	{ 21, '\n', CA_ERROR, 1 },
	{ 21, CC_ANY, CA_ERROR, 5 },
	{ 22, CC_SPACE, CA_SKIP, 22 },
	{ 22, '\\', CA_SKIP, 24 },
	{ 22, '"', CA_SKIP, 25 },
	{ 22, '\n', CA_END, 1 },
	{ 22, CC_ANY, CA_TOKEN, 23 },
	{ 23, '\n', CA_END, 1 },
	{ 23, CC_SPACE, CA_KEEP, 23 },
	{ 23, '\\', CA_SKIP, 24 },
	{ 23, CC_ANY, CA_TOKEN, 23 },
	{ 24, '\n', CA_ERROR, 1 },
	{ 24, CC_ANY, CA_TOKEN, 23 },
	{ 25, '\n', CA_ERROR, 1 },
	{ 25, '"', CA_SKIP, 6 },
	{ 25, '\\', CA_SKIP, 26 },
	{ 25, CC_ANY, CA_TOKEN, 25 },
	{ 26, '\n', CA_ERROR, 1 },
	{ 26, CC_ANY, CA_TOKEN, 25 },
	{ 0 }
};

static int config_parse(struct config *cfg, char *buf, int len)
{
	const struct config_state	*s;
	char					*in, *out, *tok, *end;
	unsigned				state;
	int						c, match, line, err;

	in = buf;
	end = tok = out = buf;
	err = 0;
	line = 1;
	state = 1;
	while (--len != -1) {
		c = *in++;
		if (iscntrl(c) && c != '\n' && c != '\t')
			continue;
		for (s = config_states; s->state != 0; s++) {
			if (s->state == state) {
				switch (s->cclass) {
				case CC_SPACE:
					match = 0;
					if (isspace(c))
						match = c != '\n';
					break;
				case CC_ALPHA:
					match = isalpha(c);
					break;
				case CC_DIGIT:
					match = isdigit(c);
					break;
				case CC_ANY:
					match = 1;
					break;
				default:
					match = s->cclass == (char)c;
					break;
				}
				if (match)
					break;
			}
		}
		switch (s->action) {
		case CA_SKIP:
			break;
		case CA_TOKEN:
			*out++ = c;
			end = out;
			break;
		case CA_KEEP:
			*out++ = c;
			break;
		case CA_ERROR:
			fs_log(MODULE, 5, "Error in config file at line %d, skipping", line);
			err = EINVAL;
			out = tok;
			end = out;
			break;
		case CA_END:
			*end = '\0';
			tok = end + 1;
			end = tok;
			out = tok;
			break;
		}
		state = s->next;
		if (c == '\n')
			line++;
	}
	if (tok != out)
		*out++ = '\0';
	*out++ = '\0';
	if (err == 0) {
		cfg->len = out - buf;
		if ((cfg->data = malloc(cfg->len)) != NULL)
			memcpy(cfg->data, buf, cfg->len);
		else
			err = ENOMEM;
	}
	return err;
}

int config_load(struct iofs_driver *driver, const char *path)
{
	struct config			*cfg, **pp;
	struct stat				st;
	char					*buf;
	int						fd;

	if ((fd = open(path, O_RDONLY)) != -1) {
		if (fstat(fd, &st) != -1) {
			if ((buf = alloca(st.st_size + 2)) != NULL && read(fd, buf, st.st_size) == st.st_size
			  && (cfg = calloc(1, sizeof(*cfg))) != NULL) {
				if (config_parse(cfg, buf, st.st_size) == 0) {
					for (pp = &driver->config.next; *pp != NULL; pp = &(*pp)->next)
						;
					*pp = cfg;
				} else {
					if (cfg->data != NULL)
						free(cfg->data);
					free(cfg);
				}
			}
		}
		close(fd);
	}
	return 0;
}

static char *config_next(struct config *cfg, int *pos)
{
	char					*p, *d;
	int						n;

	p = NULL;
	if ((n = *pos) < cfg->len) {
		d = cfg->data;
		p = d + n;
		n += 1;
		n += strlen(p);
		*pos = n;
	}
	return p;
}

char *config_iter_next(struct config_iter *it)
{
	struct config			*cfg;
	char					*p;
	int						first, insec;

	first = 0;
	if (it->pos == -1) {
		it->pos = first;
		first = 1;
	}
	cfg = it->cfg;
	it->cfg = NULL;
	while (cfg != NULL) {
		insec = it->pos == 0;
		while ((p = config_next(cfg, &it->pos)) != NULL) {
			if (insec) {
				if (*p == '[' && strnicmp(p + 1, it->section, it->seclen) == 0 && p[it->seclen + 1] == ']')
					insec = 0;
			} else if (strnicmp(p, it->key, it->keylen) == 0 && p[it->keylen] == '=') {
				it->cfg = cfg;
				if (first)
					break;
				return p + it->keylen + 1;
			} else if (*p == '[')
				break;
		}
		it->pos = 0;
		cfg = cfg->next;
	}
	return NULL;
}

void config_iter_init(struct iofs_driver *driver, struct config_iter *it, const char *section, const char *key, int cont)
{
	it->section = section;
	it->seclen = strlen(section);
	it->key = key;
	it->keylen = strlen(key);
	it->cfg = &driver->config;
	it->pos = 0;
	if (cont == 0) {
		it->pos = -1;
		config_iter_next(it);
	}
}

static char *config_get(struct config *cfg, const char *section, const char *key, char **sub)
{
	int						pos, seclen, keylen, sublen, bestlen, n;
	char					*p, *s, *best, *result;

	seclen = strlen(section);
	keylen = strlen(key);
	sublen = -1;
	if (sub != NULL && *sub != NULL) {
		bestlen = -1;
		best = NULL;
		if (**sub == '=')
			sublen = 0;
	} else {
		bestlen = 0;
		best = "=";
	}
	result = NULL;
	for (; cfg != NULL; cfg = cfg->next) {
		pos = 0;
		while ((p = config_next(cfg, &pos)) != NULL) {
			if (*p == '[' && strnicmp(p + 1, section, seclen) == 0 && p[seclen + 1] == ']') {
				while ((p = config_next(cfg, &pos)) != NULL && *p != '[') {
					if (strnicmp(p, key, keylen) != 0)
						continue;
					p += keylen;
					s = p;
					if (*p == '.') {
						s = p + 1;
						p = strchr(s, '=');
					}
					n = p - s;
					if (n != bestlen || strncmp(s, best, n) != 0) {
						if (bestlen == -1 && sublen != -1 && n != 0 && (sublen != n || strncmp(s, *sub, sublen) != 0)) {
							bestlen = n;
							best = s;
						} else {
							if (sub != NULL && s == *sub)
								sublen = strchr(s, '=') - *sub;
							continue;
						}
					}
					result = p + 1;
					break;
				}
				break;
			}
		}
	}
	if (sub != NULL) {
		if (result != NULL)
			*sub = best;
		else
			*sub = NULL;
	}
	return result;
}

char *config_value(struct config *cfg, const char *section, const char *key)
{
	return config_get(cfg, section, key, NULL);
}

char *config_lookup(struct iofs_driver *driver, const char *section, const char *key)
{
	char					*sub, *v, *r;
	int						n;

	sub = NULL;
	if ((v = config_get(&driver->config, section, key, &sub)) != NULL && driver->profile != NULL) {
		n = strlen(driver->profile);
		while ((r = config_get(&driver->config, section, key, &sub)) != NULL) {
			if (n == strchr(sub, '=') - sub && strncmp(sub, driver->profile, n) == 0) {
				v = r;
				break;
			}
		}
	}
	return v;
}

static const char config_default[] =
	"[default]\0"
	"fnames=long\0"
	"[root]\0"
	"title=iPod\0"
	"item=music\0"
	"item=videos\0"
	"[music]\0"
	"name=Music\0"
	"name.de_DE=Musik\0"
	"cond=auth=noneed\0"
	"hierarchy=1\0"
	"item=menu_playlists\0"
	"item=menu_artists\0"
	"item=menu_albums\0"
	"item=menu_songs\0"
	"item=menu_podcasts\0"
	"item=menu_genres\0"
	"item=menu_composers\0"
	"item=menu_audiobooks\0"
	"[menu_playlists]\0"
	"name=Playlists\0"
	"name.de_DE=Wiedergabelisten\0"
	"category=1\0"
	"skip=1\0"
	"select=tracks\0"
	"[menu_artists]\0"
	"name=Artists\0"
	"name.de_DE=Interpreten\0"
	"jump=1,0,3\0"
	"chain=artists\0"
	"[menu_albums]\0"
	"name=Albums\0"
	"name.de_DE=Alben\0"
	"jump=1,0,3\0"
	"chain=albums\0"
	"[menu_songs]\0"
	"name=Songs\0"
	"name.de_DE=Titel\0"
	"jump=1,0,4\0"
	"chain=tracks\0"
	"[menu_podcasts]\0"
	"name=Podcasts\0"
	"cond=extver=1.8-\0"
	"category=8,6\0"
	"select=tracks\0"
	"[menu_genres]\0"
	"name=Genres\0"
	"name.de_DE=Musikrichtugen\0"
	"item=all_artists\0"
	"jump=1,0,3\0"
	"category=4,3\0"
	"meta=genre\0"
	"select=artists\0"
	"[menu_composers]\0"
	"name=Composers\0"
	"name.de_DE=Komponisten\0"
	"item=all_albums\0"
	"jump=1,0,3\0"
	"category=6\0"
	"meta=composer\0"
	"select=albums\0"
	"[menu_audiobooks]\0"
	"name=Audiobooks\0"
	"name.de_DE=H\303\266rb\303\274cher\0"
	"cond=extver=1.6-\0"
	"category=7\0"
	"select=playback\0"
	"[artists]\0"
	"item=all_albums\0"
	"category=2\0"
	"meta=artist\0"
	"select=albums\0"
	"[all_artists]\0"
	"name=All\0"
	"title=Artists\0"
	"title.de_DE=Interpreten\0"
	"chain=artists\0"
	"[albums]\0"
	"item=all_songs\0"
	"category=3\0"
	"meta=album\0"
	"select=tracks\0"
	"[all_albums]\0"
	"name=All\0"
	"title=All Albums\0"
	"title.de_DE=All Alben\0"
	"chain=albums\0"
	"[tracks]\0"
	"category=5\0"
	"meta=title\0"
	"[all_songs]\0"
	"name=All\0"
	"title=All Songs\0"
	"title.de_DE=All Titel\0"
	"chain=tracks\0"
	"[videos]\0"
	"name=Videos\0"
	"cond=video,auth\0"
	"hierarchy=2\0"
	"category=4,hide\0"
	"item=menu_video_playlists\0"
	"select=artists\0"
	"[menu_video_playlists]\0"
	"name=Video Playlists\0"
	"category=1\0"
	"select=tracks\0"
	"[models]\0"
	"id=0003????,3,iPod,,white\0"
	"id=0004????,1,iPod mini,4GB,\0"
	"id=0005????,4,iPod,,white\0"
	"id=0006????,1,iPod photo,,\0"
	"id=0007????,2,iPod mini,,\0"
	"id=000B????,5,iPod,,\0"
	"id=000C????,1,iPod nano,,\0"
	"id=0010????,2,iPod nano,,\0"
	"id=0011????,1,iPhone,,\0"
	"id=0013????,1,iPod classic,,\0"
	"id=0014????,3,iPod nano,,\0"
	"id=0015????,1,iPod touch,,\0"
	"ipod=?8976LL,3,iPod,10GB,white\0"
	"ipod=?9460LL,3,iPod,15GB,white\0"
	"ipod=?9244LL,3,iPod,20GB,white\0"
	"ipod=?8948LL,3,iPod,30GB,white\0"
	"ipod=?9245LL,3,iPod,40GB,white\0"
	"ipod=?9160LL,1,iPod mini,4GB,silver\0"
	"ipod=?9437LL,1,iPod mini,4GB,gold\0"
	"ipod=?9436LL,1,iPod mini,4GB,blue\0"
	"ipod=?9435LL,1,iPod mini,4GB,pink\0"
	"ipod=?9434LL,1,iPod mini,4GB,green\0"
	"ipod=?9282LL,4,iPod,20GB,white\0"
	"ipod=?9268LL,4,iPod,40GB,white\0"
	"ipod=?9787LL,4,iPod,40GB,black\0"
	"ipod=?9585LL,1,iPod photo,40GB,white\0"
	"ipod=?9586LL,1,iPod photo,60GB,white\0"
	"ipod=?9800LL,2,iPod mini,4GB,silver\0"
	"ipod=?9802LL,2,iPod mini,4GB,blue\0"
	"ipod=?9804LL,2,iPod mini,4GB,pink\0"
	"ipod=?9806LL,2,iPod mini,4GB,green\0"
	"ipod=?9801LL,2,iPod mini,6GB,silver\0"
	"ipod=?9803LL,2,iPod mini,6GB,blue\0"
	"ipod=?9805LL,2,iPod mini,6GB,pink\0"
	"ipod=?9807LL,2,iPod mini,6GB,green\0"
	"ipod=?9829LL,2,iPod photo,30GB,white\0"
	"ipod=?9830LL,2,iPod photo,60GB,white\0"
	"ipod=?A004LL,1,iPod nano,2GB,white\0"
	"ipod=?A005LL,1,iPod nano,4GB,white\0"
	"ipod=?A099LL,1,iPod nano,2GB,black\0"
	"ipod=?A107LL,1,iPod nano,4GB,black\0"
	"ipod=?A002LL,5,iPod,30GB,white\0"
	"ipod=?A003LL,5,iPod,60GB,white\0"
	"ipod=?A146LL,5,iPod,30GB,black\0"
	"ipod=?A147LL,5,iPod,60GB,black\0"
	"ipod=[MP]A448LL,5,iPod,80GB,white\0"
	"ipod=PA449LL,5,iPod,80GB,white\0"
	"ipod=[MP]A450LL,5,iPod,80GB,black\0"
	"ipod=PA451LL,5,iPod,80GB,black\0"
	"ipod=[MP]A477LL,2,iPod nano,2GB,silver\0"
	"ipod=PA478LL,2,iPod nano,2GB,silver\0"
	"ipod=[MP]A487LL,2,iPod nano,4GB,green\0"
	"ipod=PA488LL,2,iPod nano,4GB,green\0"
	"ipod=[MP]A489LL,2,iPod nano,4GB,pink\0"
	"ipod=PA490LL,2,iPod nano,4GB,pink\0"
	"ipod=[MP]A497LL,2,iPod nano,8GB,black\0"
	"ipod=PA498LL,2,iPod nano,8GB,black\0"
	"ipod=[MP]A725LL,2,iPod nano,4GB,red\0"
	"ipod=[MP]A899LL,2,iPod nano,8GB,red\0";

void config_init(struct iofs_driver *driver)
{
	driver->config.data = (char *)config_default;
	driver->config.len = sizeof(config_default);
}

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <alloca.h>
#include <pthread.h>
#include "ipodfs.h"

__SRCVERSION("menu.c $Rev$");

char *config_value(struct config *cfg, const char *section, const char *key);
int ipod_play_ntracks(struct ipod_mount *mnt);
char *config_lookup(struct iofs_driver *driver, const char *section, const char *key);
void config_iter_init(struct iofs_driver *driver, struct config_iter *it, const char *section, const char *key, int cont);
char *config_iter_next(struct config_iter *it);

unsigned ipod_menu_count(struct iofs_dir *dir)
{
	if (dir->count != -1)
		return dir->count;
	if (dir->attr == 4) {
		if ((dir->count = ipod_play_ntracks(dir->mnt)) == -1)
			dir->count = 0;
	} else
		ipod_db_sync(dir);
	return dir->count;
}

char *ipod_menu_attr(struct ipod_mount *mnt, const char *menu, const char *name)
{
	struct ipod_dev			*dev = mnt->media->dev;
	char					*v;

	do {
		if ((v = config_lookup((struct iofs_driver *)dev, menu, name)) != NULL)
			break;
	} while ((menu = config_value(&dev->config, menu, "chain")) != NULL);
	return v;
}

char *ipod_menu_name(struct ipod_mount *mnt, const char *item)
{
	char					*v;

	if ((v = ipod_menu_attr(mnt, item, "name")) == NULL)
		v = (char *)item;
	return v;
}

char *ipod_menu_title(struct ipod_mount *mnt, const char *item)
{
	char					*v;

	if ((v = ipod_menu_attr(mnt, item, "title")) == NULL)
		v = ipod_menu_name(mnt, item);
	return v;
}

void *ipod_menu_item(struct iofs_dir *dir, unsigned idx, unsigned *count)
{
	struct config_iter		it;
	struct ipod_dev			*dev;
	const char				*menu;
	char					*item;
	unsigned				n;

	item = NULL;
	n = 0;
	dev = dir->mnt->media->dev;
	for (menu = dir->menu; menu != NULL; menu = config_value(&dev->config, menu, "chain")) {
		config_iter_init((struct iofs_driver *)dev, &it, menu, "item", 0);
		while ((item = config_iter_next(&it)) != NULL && ++n <= idx)
			;
		if (item != NULL)
			break;
	}
	if (count != NULL)
		*count = n;
	return item;
}

int ipod_control_stat(struct ipod_mount *mnt, struct iofs_entry *ent, unsigned flags, const char *name);

int ipod_stat_entry(struct ipod_mount *mnt, struct iofs_entry *ent, unsigned flags, const char *name)
{
	char					*tilde;
	struct iofs_dir			*dir;
	unsigned				ino, idx, count, *e;

	dir = ent->dir;
	if (ent->ino - 2 <= 2) {
		if (ent->ino == 2 && (mnt->media->dev->flags & 0x10000000))
			return ENOENT;
		if (!(mnt->media->dev->flags & 0x100) && ent->ino == 3)
			return ENOENT;
		return ipod_control_stat(mnt, ent, flags, name);
	}
	ent->flags &= ~0x3000000;
	if (dir != NULL && name != NULL) {
		if ((flags & 0x20000) && *name != '~')
			return ENOENT;
		if ((tilde = strchr(name, '~')) != NULL && isdigit(*++tilde)) {
			if (dir->attr == 4) {
				if ((count = ipod_play_ntracks(mnt)) == -1)
					return ENOENT;
			} else
				count = ipod_menu_count(dir);
			if ((idx = strtoul(tilde, &tilde, 10)) == -1 || *tilde != '\0' || idx >= count)
				return ENOENT;
			idx += dir->nstatic;
			for (ino = ent->ino; ino != 0 && ino != 0xffffff; ino = *e & 0xffffff) {
				e = &mnt->table[ino << mnt->shift];
				if ((e[0] >> 24) != 0 && (e[0] >> 24) != 0xff && idx == e[1]) {
					ent->ino = ino;
					ent->index = idx;
					if (*name == '~')
						name = NULL;
					break;
				}
			}
			if (ino == 0 || ino == 0xffffff)
				return ENOENT;
		} else if (ent->index >= dir->nstatic && !(dir->dflags & 1))
			return ENOENT;
		flags |= 0x2000;
	}
	ent->serial = ent->ino;
	flags &= ~0x800;
	if (flags != 0) {
		ent->size = 0;
		ent->x28 = 0;
		ent->x2c = 0;
		ent->nlink = 1;
		ent->mtime = ent->atime = ent->ctime = mnt->ctime;
		ent->flags |= 0xb00;
		if (dir == NULL) {
			ent->mode = 0x416d;
			ent->nlink = 2;
			ent->name[0] = '\0';
			ent->flags |= 0x2000;
			ent->menu = "root";
			return 0;
		}
		if (ent->index < dir->nstatic) {
			if ((ent->menu = ipod_menu_item(dir, ent->index, NULL)) == NULL)
				return ENOENT;
			if (flags & 0x2000)
				strcpy(ent->name, ipod_menu_name(mnt, ent->menu));
		} else {
			if ((flags & 0x2000) && ipod_menu_getname(dir, ent->ino, ent->index - dir->nstatic, ent->name, sizeof(ent->name), 1) == -1)
				return ENOENT;
			ent->menu = dir->dynamic;
		}
		if (ent->menu != NULL) {
			ent->mode = 0x416d;
			ent->nlink = 2;
		} else {
			ent->mode = 0x8124;
			ent->nlink = 1;
		}
		if (name != NULL && strcmp(ent->name, name) != 0)
			return ENOENT;
	}
	return 0;
}

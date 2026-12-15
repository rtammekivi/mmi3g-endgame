#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/slog.h>
#include <sys/queue.h>
#include "mme-update.h"

int pathmgr_symlink(const char *path, const char *symlink);
int pathmgr_unlink(const char *path);

struct link_entry {
    TAILQ_ENTRY(link_entry) link;
    char path[50];
    char target[50];
};

extern TAILQ_HEAD(link_map, link_entry) link_map __asm__("d_0804a484");

void init_link_map(void)
{
    TAILQ_INIT(&link_map);
}

struct link_entry *add_to_link_map(const char *path, const char *target)
{
    struct link_entry *e;

    if (path == NULL || target == NULL)
        return NULL;
    e = calloc(1, sizeof(*e));
    if (e == NULL) {
        slogf(0x8000, 1, "%s: add_to_link_map() calloc() failed: %s\n", progname, strerror(errno));
        return NULL;
    }
    strncpy(e->path, path, 50);
    strncpy(e->target, target, 50);
    TAILQ_INSERT_TAIL(&link_map, e, link);
    return e;
}

struct link_entry *remove_from_link_map(const char *target)
{
    struct link_entry *e;

    if (target == NULL)
        return NULL;
    for (e = link_map.tqh_first; e != NULL; e = e->link.tqe_next) {
        if (strcmp(e->target, target) == 0) {
            TAILQ_REMOVE(&link_map, e, link);
            return e;
        }
    }
    return NULL;
}

void link_created(const char *path, const char *target, int *count)
{
    if (make_symlink(path, target) == 0) {
        (*count)++;
        slogf(0x8000, 1, "%s: symlink <%s> to <%s> created\n", progname, path, target);
    }
}

void link_removed(const char *path, int *count)
{
    if (remove_symlink(path) == 0) {
        (*count)--;
        slogf(0x8000, 1, "%s: symlink <%s> removed!\n", progname, path);
    }
}

int set_link(const char *path, const char *target)
{
    pathmgr_unlink(path);
    if (pathmgr_symlink(target, path) != 0)
        return -1;
    return 0;
}

int clear_link(const char *path)
{
    if (pathmgr_unlink(path) != 0)
        return -1;
    return 0;
}

int not_in_link_map(const char *path)
{
    struct link_entry *e;

    if (path != NULL) {
        for (e = link_map.tqh_first; e != NULL; e = e->link.tqe_next) {
            if (strcmp(e->path, path) == 0)
                return 0;
        }
    }
    return 1;
}

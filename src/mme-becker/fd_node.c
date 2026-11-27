#include "mmeint.h"
#include <pthread.h>

struct fd_node {
    struct fd_node *next;
    int fd;
    char *path;
    int pad;
    uint64_t msid;
    int64_t type;
};

extern pthread_mutex_t fd_node_mux;

struct fd_node *fd_find_node_by_path(struct fd_node *n, const char *path) __asm__("FUN_0819bc60");
struct fd_node *fd_find_node_by_msid(struct fd_node *n, uint64_t msid) __asm__("FUN_0819bcc0");

struct fd_node *fd_add_node(struct fd_node **head, int fd, const char *path, int type, uint64_t msid)
{
    struct fd_node *n;

    n = malloc(sizeof(*n));
    if (n == NULL)
        return NULL;
    n->fd = fd;
    n->msid = msid;
    __asm__("");
    n->path = strdup(path);
    n->type = type;
    pthread_mutex_lock(&fd_node_mux);
    n->next = *head;
    *head = n;
    pthread_mutex_unlock(&fd_node_mux);
    return n;
}

struct fd_node *fd_find_node_by_path(struct fd_node *head, const char *path)
{
    struct fd_node *n;

    n = head;
    while (n != NULL && strcmp(n->path, path) != 0)
        n = n->next;
    return n;
}

struct fd_node *fd_find_node_by_msid(struct fd_node *n, uint64_t msid)
{
    while (n != NULL && n->msid != msid)
        n = n->next;
    return n;
}

int fd_remove_node(struct fd_node **head, struct fd_node *node)
{
    struct fd_node *n;
    struct fd_node *prev;
    struct fd_node *tmp;

    pthread_mutex_lock(&fd_node_mux);
    for (n = *head, prev = NULL; n != NULL; prev = n, n = n->next) {
        if (n == node) {
            tmp = n;
            if (prev != NULL)
                prev->next = tmp->next;
            else
                *head = n->next;
            free(tmp->path);
            free(tmp);
            break;
        }
    }
    pthread_mutex_unlock(&fd_node_mux);
    return 0;
}

int fd_remove_node_by_msid(struct fd_node **head, uint64_t msid)
{
    struct fd_node *n;
    struct fd_node *prev;
    struct fd_node *tmp;

    n = *head;
    prev = NULL;
    pthread_mutex_lock(&fd_node_mux);
    for (; n != NULL; prev = n, n = n->next) {
        if (n->msid == msid) {
            tmp = n;
            if (prev != NULL)
                prev->next = tmp->next;
            else
                *head = n->next;
            free(tmp->path);
            free(tmp);
            break;
        }
    }
    pthread_mutex_unlock(&fd_node_mux);
    return 0;
}

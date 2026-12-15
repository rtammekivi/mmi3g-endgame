#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <pthread.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include "mme-update.h"

struct entry {
    char *name;
    char *target;
    pthread_t tid;
    struct entry *next;
};

struct link_info {
    struct entry *entry;
    dispatch_context_t *ctp;
    dispatch_t *dpp;
    int id;
};

extern struct entry link_head __asm__("d_0804a4a8");
static struct entry *link_list = &link_head;
pthread_mutex_t link_mutex = PTHREAD_MUTEX_INITIALIZER;

struct entry *find_by_tid(pthread_t tid)
{
    struct entry *found = NULL;
    struct entry *e;

    pthread_mutex_lock(&link_mutex);
    for (e = link_list->next; e != NULL; e = e->next) {
        if (pthread_equal(tid, e->tid)) {
            found = e;
            break;
        }
    }
    pthread_mutex_unlock(&link_mutex);
    return found;
}

struct entry *find_by_name(const char *name)
{
    struct entry *found = NULL;
    struct entry *e;

    pthread_mutex_lock(&link_mutex);
    for (e = link_list->next; e != NULL; e = e->next) {
        if (e->name != NULL && strcmp(e->name, name) == 0) {
            found = e;
            break;
        }
    }
    pthread_mutex_unlock(&link_mutex);
    return found;
}

void add_entry(struct entry *e)
{
    struct entry *next = NULL;

    pthread_mutex_lock(&link_mutex);
    next = link_list->next;
    link_list->next = e;
    e->next = next;
    pthread_mutex_unlock(&link_mutex);
}

void remove_entry(struct entry *e, int release)
{
    struct entry *cur;
    struct entry *prev;

    pthread_mutex_lock(&link_mutex);
    prev = link_list;
    for (cur = link_list->next; cur != NULL; cur = cur->next) {
        if (cur == e) {
            prev->next = cur->next;
            break;
        }
        prev = cur;
    }
    if (release) {
        free(e->target);
        free(e->name);
        free(e);
    }
    pthread_mutex_unlock(&link_mutex);
}

void link_cleanup(void *arg)
{
    struct link_info *info;

    if (arg != NULL) {
        info = arg;
        remove_entry(info->entry, 1);
        dispatch_context_free(info->ctp);
        resmgr_detach(info->dpp, info->id, 0);
        dispatch_destroy(info->dpp);
    }
}

char *link_target(pthread_t tid)
{
    struct entry *e;

    e = find_by_tid(tid);
    if (e != NULL)
        return e->target;
    return "";
}

int link_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
    struct _io_connect_link_reply *link;
    char *p;
    char *target;
    char *path;
    int len;

    path = msg->connect.path;
    target = link_target(pthread_self());
    link = (void *)msg;
    p = (void *)(link + 1);
    msg->link_reply.eflag = msg->connect.eflag;
    msg->link_reply.nentries = 0;
    if (msg->connect.path_len > 1)
        sprintf(p, "%s/%s", target, path);
    else
        strcpy(p, target);
    len = strlen(p) + 1;
    len += sizeof(*link);
    msg->link_reply.path_len = len;
    _IO_SET_CONNECT_RET(ctp, _IO_CONNECT_RET_LINK);
    return _RESMGR_PTR(ctp, msg, len);
}

void *link_thread(void *arg)
{
    resmgr_connect_funcs_t connect_funcs;
    resmgr_io_funcs_t io_funcs;
    iofunc_attr_t attr;
    resmgr_attr_t resmgr_attr;
    dispatch_t *dpp;
    dispatch_context_t *ctp;
    int id;
    int cleanup = 1;
    struct entry *e;
    struct link_info info;

    if (arg == NULL)
        return NULL;
    e = arg;
    e->tid = pthread_self();
    if ((dpp = dispatch_create()) == NULL) {
        fprintf(stderr, "Unable to allocate dispatch handle.\n");
        return NULL;
    }
    memset(&resmgr_attr, 0, sizeof(resmgr_attr));
    resmgr_attr.nparts_max = 1;
    resmgr_attr.msg_max_size = 2048;
    memset(&connect_funcs, 0, sizeof(connect_funcs));
    memset(&io_funcs, 0, sizeof(io_funcs));
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect_funcs, _RESMGR_IO_NFUNCS, &io_funcs);
    connect_funcs.open = link_open;
    iofunc_attr_init(&attr, S_IFNAM | 0666, NULL, NULL);
    id = resmgr_attach(dpp, &resmgr_attr, e->name, _FTYPE_ANY, _RESMGR_FLAG_DIR, &connect_funcs, &io_funcs, &attr);
    if (id == -1) {
        fprintf(stderr, "%s: Unable to attach name.\n", e->name);
        return NULL;
    }
    ctp = dispatch_context_alloc(dpp);
    add_entry(e);
    info.entry = e;
    info.ctp = ctp;
    info.id = id;
    info.dpp = dpp;
    pthread_cleanup_push(link_cleanup, &info);
    for (;;) {
        if ((ctp = dispatch_block(ctp)) == NULL) {
            fprintf(stderr, "block error\n");
            break;
        }
        if (dispatch_handler(ctp) != 0) {
            fprintf(stderr, "%s: dispatch_handler(): %s", progname, strerror(errno));
            break;
        }
    }
    pthread_cleanup_pop(cleanup);
    return NULL;
}

int remove_symlink(const char *path)
{
    struct entry *e;
    pthread_t tid;

    e = find_by_name(path);
    if (e != NULL) {
        tid = e->tid;
        pthread_cancel(e->tid);
        pthread_join(tid, NULL);
        return 0;
    }
    return -1;
}

int make_symlink(const char *path, const char *target)
{
    int rc;
    pthread_t tid;
    struct entry *e;

    remove_symlink(path);
    e = calloc(1, sizeof(*e));
    if (e == NULL)
        return -1;
    e->target = strdup(target);
    e->name = strdup(path);
    rc = pthread_create(&tid, NULL, link_thread, e);
    if (rc != 0) {
        remove_entry(e, 1);
        return -1;
    }
    return 0;
}

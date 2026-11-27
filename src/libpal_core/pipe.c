#include "pal.h"

typedef struct {
    int fd;
    char path[56];
    int dumFd;
    char dumPath[60];
    int recvFd;
    char recvPath[60];
    int exists;
    unsigned int mode;
    int connecting;
    int closed;
    sem_t *sema;
} Pipe;

int StarRec_PAL_PipeCreate(Pipe **pipe, const char *name, unsigned int mode)
{
    Pipe *p = NULL;
    int ret = 0;
    int fd;

    if (pipe == NULL) {
        ret = 2;
    } else if (name == NULL) {
        ret = 2;
    } else if (mode > 1) {
        ret = 2;
    } else if (StarRec_PAL_strlen(name) > 29) {
        ret = 2;
    } else {
        *pipe = NULL;
        p = internStarRec_PAL_calloc(1, sizeof(Pipe));
        if (p == NULL) {
            ret = 6;
        } else if (StarRec_PAL_SemaInit(&p->sema, 1) != 0) {
            ret = 6;
        } else {
            p->mode = mode;
            p->connecting = 0;
            p->closed = 0;
            fd = open("/tmp/", O_RDONLY);
            if (fd == -1) {
                if (mkdir("/tmp/", 0666) != 0)
                    ret = 6;
            } else {
                close(fd);
            }
            fd = open("/tmp/starrec_pal_pipes/", O_RDONLY);
            if (fd == -1) {
                if (mkdir("/tmp/starrec_pal_pipes/", 0666) != 0)
                    ret = 6;
            } else {
                close(fd);
            }
            if (ret == 0) {
                if (StarRec_PAL_strncpy(p->path, "/tmp/starrec_pal_pipes/", 23) == NULL
                    || StarRec_PAL_strcat(p->path, name) == NULL
                    || StarRec_PAL_strcpy(p->recvPath, p->path) == NULL
                    || StarRec_PAL_strcat(p->recvPath, ".recv") == NULL) {
                    ret = 6;
                } else if (mknod(p->path, S_IFIFO | 0666, 0) != 0) {
                    if (errno == EEXIST)
                        p->exists = 1;
                    else
                        ret = 6;
                } else {
                    p->exists = 0;
                    if (p->mode == 0) {
                        p->dumFd = open(p->recvPath, O_CREAT | O_EXCL, S_IRUSR);
                        if (p->dumFd == -1)
                            ret = 6;
                    }
                }
            }
        }
    }
    if (ret != 0) {
        if (p != NULL)
            internStarRec_PAL_free(p);
    } else if (pipe != NULL) {
        *pipe = p;
    }
    return ret;
}

int StarRec_PAL_PipeConnect(Pipe *p)
{
    int ret = 0;
    int fd;

    if (p == NULL) {
        ret = 2;
    } else if (StarRec_PAL_SemaWait(p->sema) != 0) {
        ret = 6;
    } else {
        if (p->exists == 1) {
            StarRec_PAL_strcpy(p->dumPath, p->path);
            StarRec_PAL_strcat(p->dumPath, ".dum");
            p->dumFd = open(p->dumPath, O_CREAT | O_EXCL, S_IRUSR);
            if (p->dumFd == -1) {
                ret = 4;
            } else if (p->mode == 0) {
                p->recvFd = open(p->recvPath, O_CREAT | O_EXCL, S_IRUSR);
                if (p->recvFd == -1)
                    ret = 5;
            } else if (p->mode == 1) {
                fd = open(p->recvPath, O_CREAT | O_EXCL, S_IRUSR);
                p->recvFd = fd;
                if (fd != -1) {
                    if (close(fd) != 0)
                        ret = 6;
                    else if (remove(p->recvPath) != 0)
                        ret = 6;
                    else
                        ret = 5;
                }
            }
        }
        if (ret == 0) {
            signal(SIGPIPE, SIG_IGN);
            p->connecting = 1;
            switch (p->mode) {
            case 1:
                p->fd = open(p->path, O_WRONLY);
                if (p->fd == -1)
                    ret = 6;
                break;
            case 0:
                p->fd = open(p->path, O_RDONLY);
                if (p->fd == -1)
                    ret = 6;
                break;
            default:
                ret = 2;
                break;
            }
            p->connecting = 0;
        }
        if (ret != 0) {
            if (p != NULL && remove(p->dumPath) != 0) {
                if (errno == ENOENT)
                    ret = 0;
                else
                    ret = 6;
            }
        }
        if (StarRec_PAL_SemaSignal(p->sema) != 0)
            ret = 6;
    }
    if (p != NULL && p->closed == 1)
        ret = 3;
    return ret;
}

int StarRec_PAL_PipeWrite(Pipe *p, const void *buf, int size, int *written)
{
    int n;
    int ret = 0;

    if (p == NULL) {
        ret = 1;
    } else if (buf == NULL) {
        ret = 2;
    } else if (size == 0) {
        ret = 2;
    } else if (written == NULL) {
        ret = 2;
    } else if (p->mode != 1) {
        ret = 5;
    } else if (StarRec_PAL_SemaWait(p->sema) != 0) {
        ret = 6;
    } else {
        n = write(p->fd, buf, size);
        if (n <= 0) {
            *written = 0;
            ret = 3;
            switch (errno) {
            case EINTR:
            case EPIPE:
                break;
            default:
                ret = 6;
                break;
            }
        } else {
            *written = n;
        }
        if (StarRec_PAL_SemaSignal(p->sema) != 0)
            ret = 6;
    }
    return ret;
}

int StarRec_PAL_PipeRead(Pipe *p, void *buf, int size, int *nread)
{
    int n;
    int ret = 0;

    if (p == NULL) {
        ret = 1;
    } else if (buf == NULL) {
        ret = 2;
    } else if (size == 0) {
        ret = 2;
    } else if (nread == NULL) {
        ret = 2;
    } else if (p->mode != 0) {
        ret = 5;
    } else if (StarRec_PAL_SemaWait(p->sema) != 0) {
        ret = 6;
    } else {
        n = read(p->fd, buf, size);
        if (n == 0) {
            switch (errno) {
            case ENOENT:
                ret = 3;
                break;
            case ESRCH:
                ret = 3;
                break;
            case EINTR:
                ret = 3;
                break;
            case EEXIST:
                ret = 3;
                break;
            case EPIPE:
                ret = 3;
                break;
            default:
                ret = 6;
                break;
            }
        }
        *nread = n;
        if (StarRec_PAL_SemaSignal(p->sema) != 0)
            ret = 6;
    }
    return ret;
}

int StarRec_PAL_PipeClose(Pipe **pipe)
{
    int ret = 0;
    int fd = -1;

    if (pipe == NULL || *pipe == NULL) {
        ret = 1;
    } else {
        if ((*pipe)->connecting == 1) {
            (*pipe)->closed = 1;
            switch ((*pipe)->mode) {
            case 1:
                fd = open((*pipe)->path, O_RDONLY);
                if (fd == -1)
                    ret = 6;
                break;
            case 0:
                fd = open((*pipe)->path, O_WRONLY);
                if (fd == -1)
                    ret = 6;
                break;
            default:
                ret = 2;
                break;
            }
            if (close(fd) != 0)
                ret = 6;
        }
        if (ret != 0)
            return ret;
        if (StarRec_PAL_SemaWait((*pipe)->sema) != 0 || StarRec_PAL_SemaDeInit(&(*pipe)->sema) != 0
            || (close((*pipe)->fd) != 0 && errno != EBADF))
            ret = 6;
        if (ret != 0)
            return ret;
        if (remove((*pipe)->path) != 0 && errno != ENOENT)
            ret = 6;
        if (remove((*pipe)->dumPath) != 0) {
            if (errno == ENOENT)
                ret = 0;
            else
                ret = 6;
        }
        if (remove((*pipe)->recvPath) != 0) {
            if (errno == ENOENT)
                ret = 0;
            else
                ret = 6;
        }
        if (ret == 0) {
            internStarRec_PAL_free(*pipe);
            *pipe = NULL;
        }
    }
    return ret;
}

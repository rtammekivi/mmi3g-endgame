#include "pal.h"

#define NULL ((void *)0)

#define EINTR 4
#define EAGAIN 11
#define O_RDONLY 0
#define O_RDWR 2

#define NAD_OK 0
#define NAD_ERR 1
#define NAD_ERR_PATH 2

#define NAD_ACTIVE_LOW (-1)
#define NAD_ACTIVE_HIGH 1

int *__get_errno_ptr(void) __attribute__((__const__));
#define errno (*__get_errno_ptr())
int open(const char *path, int oflag, ...);
int close(int fd);
int read(int fd, void *buf, unsigned int nbytes);
int write(int fd, const void *buf, unsigned int nbytes);

typedef struct {
    char name[44];
    int polarity;
} NADLine;

typedef struct {
    char *wakeup;
    char *reset;
    char *status;
    char *outputs;
    int wakeupPolarity;
    int resetPolarity;
    int statusPolarity;
    int outputsPolarity;
} NAD;

int StarRec_PAL_NADOpen(NAD **handle, const char *dir, NADLine wakeup, NADLine reset, NADLine status, NADLine outputs)
{
    int ret = NAD_OK;
    int len;
    int size;

    if (handle == NULL) {
        ret = NAD_ERR;
    } else {
        *handle = internStarRec_PAL_malloc(sizeof(NAD));
        if (*handle == NULL) {
            ret = NAD_ERR;
        } else {
            len = StarRec_PAL_strlen(dir);
            if (len > 0) {
                size = StarRec_PAL_strlen(wakeup.name);
                (*handle)->wakeup = internStarRec_PAL_malloc(len + size + 1);
                if (*handle == NULL) {
                    internStarRec_PAL_free(*handle);
                    *handle = NULL;
                    ret = NAD_ERR;
                } else if (StarRec_PAL_strcpy((*handle)->wakeup, dir) == NULL) {
                    internStarRec_PAL_free((*handle)->wakeup);
                    (*handle)->wakeup = NULL;
                    internStarRec_PAL_free(*handle);
                    *handle = NULL;
                    ret = NAD_ERR;
                } else if (StarRec_PAL_strcat((*handle)->wakeup, wakeup.name) == NULL) {
                    internStarRec_PAL_free((*handle)->wakeup);
                    (*handle)->wakeup = NULL;
                    internStarRec_PAL_free(*handle);
                    *handle = NULL;
                    ret = NAD_ERR;
                }

                size = StarRec_PAL_strlen(reset.name);
                (*handle)->reset = internStarRec_PAL_malloc(len + size + 1);
                if (*handle == NULL) {
                    internStarRec_PAL_free((*handle)->wakeup);
                    (*handle)->wakeup = NULL;
                    internStarRec_PAL_free(*handle);
                    *handle = NULL;
                    ret = NAD_ERR;
                } else if (StarRec_PAL_strcpy((*handle)->reset, dir) == NULL) {
                    internStarRec_PAL_free((*handle)->reset);
                    (*handle)->reset = NULL;
                    internStarRec_PAL_free((*handle)->wakeup);
                    (*handle)->wakeup = NULL;
                    internStarRec_PAL_free(*handle);
                    *handle = NULL;
                    ret = NAD_ERR;
                } else if (StarRec_PAL_strcat((*handle)->reset, reset.name) == NULL) {
                    internStarRec_PAL_free((*handle)->reset);
                    (*handle)->reset = NULL;
                    internStarRec_PAL_free((*handle)->wakeup);
                    (*handle)->wakeup = NULL;
                    internStarRec_PAL_free(*handle);
                    *handle = NULL;
                    ret = NAD_ERR;
                }

                size = StarRec_PAL_strlen(status.name);
                (*handle)->status = internStarRec_PAL_malloc(len + size + 1);
                if (*handle == NULL) {
                    internStarRec_PAL_free((*handle)->reset);
                    (*handle)->reset = NULL;
                    internStarRec_PAL_free((*handle)->wakeup);
                    (*handle)->wakeup = NULL;
                    internStarRec_PAL_free(*handle);
                    *handle = NULL;
                    ret = NAD_ERR;
                } else if (StarRec_PAL_strcpy((*handle)->status, dir) == NULL) {
                    internStarRec_PAL_free((*handle)->status);
                    (*handle)->status = NULL;
                    internStarRec_PAL_free((*handle)->reset);
                    (*handle)->reset = NULL;
                    internStarRec_PAL_free((*handle)->wakeup);
                    (*handle)->wakeup = NULL;
                    internStarRec_PAL_free(*handle);
                    *handle = NULL;
                    ret = NAD_ERR;
                } else if (StarRec_PAL_strcat((*handle)->status, status.name) == NULL) {
                    internStarRec_PAL_free((*handle)->status);
                    (*handle)->status = NULL;
                    internStarRec_PAL_free((*handle)->reset);
                    (*handle)->reset = NULL;
                    internStarRec_PAL_free((*handle)->wakeup);
                    (*handle)->wakeup = NULL;
                    internStarRec_PAL_free(*handle);
                    *handle = NULL;
                    ret = NAD_ERR;
                }

                size = StarRec_PAL_strlen(outputs.name);
                (*handle)->outputs = internStarRec_PAL_malloc(len + size + 1);
                if (*handle == NULL) {
                    internStarRec_PAL_free((*handle)->status);
                    (*handle)->status = NULL;
                    internStarRec_PAL_free((*handle)->reset);
                    (*handle)->reset = NULL;
                    internStarRec_PAL_free((*handle)->wakeup);
                    (*handle)->wakeup = NULL;
                    internStarRec_PAL_free(*handle);
                    *handle = NULL;
                    ret = NAD_ERR;
                } else if (StarRec_PAL_strcpy((*handle)->outputs, dir) == NULL) {
                    internStarRec_PAL_free((*handle)->outputs);
                    (*handle)->outputs = NULL;
                    internStarRec_PAL_free((*handle)->status);
                    (*handle)->status = NULL;
                    internStarRec_PAL_free((*handle)->reset);
                    (*handle)->reset = NULL;
                    internStarRec_PAL_free((*handle)->wakeup);
                    (*handle)->wakeup = NULL;
                    internStarRec_PAL_free(*handle);
                    *handle = NULL;
                    ret = NAD_ERR;
                } else if (StarRec_PAL_strcat((*handle)->outputs, outputs.name) == NULL) {
                    internStarRec_PAL_free((*handle)->outputs);
                    (*handle)->outputs = NULL;
                    internStarRec_PAL_free((*handle)->status);
                    (*handle)->status = NULL;
                    internStarRec_PAL_free((*handle)->reset);
                    (*handle)->reset = NULL;
                    internStarRec_PAL_free((*handle)->wakeup);
                    (*handle)->wakeup = NULL;
                    internStarRec_PAL_free(*handle);
                    *handle = NULL;
                    ret = NAD_ERR;
                } else {
                    (*handle)->wakeupPolarity = wakeup.polarity;
                    (*handle)->resetPolarity = reset.polarity;
                    (*handle)->statusPolarity = status.polarity;
                    (*handle)->outputsPolarity = outputs.polarity;
                }
            } else {
                (*handle)->wakeup = NULL;
                (*handle)->reset = NULL;
                (*handle)->status = NULL;
                (*handle)->outputs = NULL;
                ret = NAD_ERR_PATH;
            }
        }
    }
    return ret;
}

int StarRec_PAL_NADClose(NAD **handle)
{
    int ret = NAD_OK;

    if (handle == NULL || *handle == NULL) {
        ret = NAD_ERR;
    } else {
        if ((*handle)->status != NULL) {
            internStarRec_PAL_free((*handle)->status);
            (*handle)->status = NULL;
        }
        if ((*handle)->reset != NULL) {
            internStarRec_PAL_free((*handle)->reset);
            (*handle)->reset = NULL;
        }
        if ((*handle)->wakeup != NULL) {
            internStarRec_PAL_free((*handle)->wakeup);
            (*handle)->wakeup = NULL;
        }
        if ((*handle)->outputs != NULL) {
            internStarRec_PAL_free((*handle)->outputs);
            (*handle)->outputs = NULL;
        }
        internStarRec_PAL_free(*handle);
        *handle = NULL;
    }
    return ret;
}

int StarRec_PAL_NADReset(NAD *nad)
{
    int ret = NAD_OK;
    int err = 0;
    int value = 0;
    int fd;

    if (nad == NULL) {
        ret = NAD_ERR;
    } else {
        if (nad->reset != NULL) {
            fd = open(nad->reset, O_RDWR);
            if (fd >= 0) {
            if (nad->resetPolarity == NAD_ACTIVE_LOW)
                value = 0;
            else if (nad->resetPolarity == NAD_ACTIVE_HIGH)
                value = 1;
            else
                err = 1;
            write(fd, &value, 1);
            StarRec_PAL_msleep(20);
            if (nad->resetPolarity == NAD_ACTIVE_LOW)
                value = 1;
            else if (nad->resetPolarity == NAD_ACTIVE_HIGH)
                value = 0;
            else
                err = 1;
            write(fd, &value, 1);
            close(fd);
            } else {
                err = 1;
            }
        } else {
            err = 1;
        }
        if (err)
            ret = NAD_ERR;
    }
    return ret;
}

int StarRec_PAL_NADWakeup(NAD *nad)
{
    int ret = NAD_OK;
    int err = 0;
    int value = 0;
    int fd;

    if (nad == NULL) {
        ret = NAD_ERR;
    } else {
        if (nad->wakeup != NULL) {
            fd = open(nad->wakeup, O_RDWR);
            if (fd >= 0) {
                if (nad->wakeupPolarity == NAD_ACTIVE_LOW)
                    value = 0;
                else if (nad->wakeupPolarity == NAD_ACTIVE_HIGH)
                    value = 1;
                else
                    err = 1;
                write(fd, &value, 1);
                close(fd);

                fd = open(nad->outputs, O_RDWR);
                if (fd >= 0) {
                    if (nad->outputsPolarity == NAD_ACTIVE_LOW)
                        value = 0;
                    else if (nad->outputsPolarity == NAD_ACTIVE_HIGH)
                        value = 1;
                    else
                        err = 1;
                    write(fd, &value, 1);
                    close(fd);
                }

                StarRec_PAL_msleep(500);

                fd = open(nad->wakeup, O_RDWR);
                if (nad->wakeupPolarity == NAD_ACTIVE_LOW)
                    value = 1;
                else if (nad->wakeupPolarity == NAD_ACTIVE_HIGH)
                    value = 0;
                else
                    err = 1;
                write(fd, &value, 1);
                close(fd);
            } else {
                err = 1;
            }
        } else {
            err = 1;
        }
        if (err)
            ret = NAD_ERR;
    }
    return ret;
}

int StarRec_PAL_NADGetStatus(NAD *nad)
{
    int ret = NAD_OK;
    int value;
    int fd;

    if (nad != NULL && nad->status != NULL) {
        fd = open(nad->status, O_RDONLY);
        if (fd >= 0) {
            if (nad->statusPolarity == NAD_ACTIVE_LOW)
                value = 1;
            else if (nad->statusPolarity == NAD_ACTIVE_HIGH)
                value = 0;
            if (read(fd, &value, 1) != 1) {
                if (errno == EAGAIN || errno == EINTR)
                    read(fd, &value, 1);
                else
                    value = -1;
            }
            if (nad->statusPolarity == NAD_ACTIVE_LOW) {
                if (value == 0)
                    ret = NAD_OK;
                else
                    ret = NAD_ERR;
            } else if (nad->statusPolarity == NAD_ACTIVE_HIGH)
                ret = value == 0;
            else
                ret = NAD_ERR;
        } else {
            ret = NAD_ERR;
        }
        close(fd);
    } else {
        ret = NAD_ERR;
    }
    return ret;
}

int StarRec_PAL_NADEnableOutputs(NAD *nad, int enable)
{
    int ret = NAD_OK;
    int err = 0;
    int value = 0;
    int fd;

    if (nad == NULL) {
        ret = NAD_ERR;
    } else {
        if (nad->wakeup != NULL) {
            fd = open(nad->outputs, O_RDWR);
            if (fd >= 0) {
                if (enable == 1) {
                    if (nad->outputsPolarity == NAD_ACTIVE_LOW)
                        value = 0;
                    else if (nad->outputsPolarity == NAD_ACTIVE_HIGH)
                        value = 1;
                    else
                        err = 1;
                } else {
                    if (nad->outputsPolarity == NAD_ACTIVE_LOW)
                        value = 1;
                    else if (nad->outputsPolarity == NAD_ACTIVE_HIGH)
                        value = 0;
                    else
                        err = 1;
                }
                write(fd, &value, 1);
                close(fd);
            } else {
                err = 1;
            }
        } else {
            err = 1;
        }
        if (err)
            ret = NAD_ERR;
    }
    return ret;
}

int StarRec_PAL_NADGetAvailability(void)
{
    return 1;
}

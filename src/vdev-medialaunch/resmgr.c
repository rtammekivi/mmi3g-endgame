#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include "vdev-medialaunch.h"

void ocb_free(struct ml_client *c)
{
    struct ml_class *cls;
    struct ml_interest *n;
    int rc;

    if (c == NULL)
        return;
    if ((rc = pthread_mutex_lock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: ocb_free():dev_attr_mutex lock failed %d <%s>", progname, rc, strerror(rc));
    while ((cls = TAILQ_FIRST(&c->classes)) != NULL) {
        TAILQ_REMOVE(&c->classes, cls, link);
        if (cls != NULL) {
            free(cls);
            cls = NULL;
        }
    }
    while ((n = TAILQ_FIRST(&c->interests)) != NULL) {
        TAILQ_REMOVE(&c->interests, n, link);
        free_interest(n);
    }
    TAILQ_REMOVE(&clients, c, link);
    free(c);
    ml_attr.ctrl.nclients--;
    if ((rc = pthread_mutex_unlock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: ocb_free():dev_attr_mutex unlock failed %d <%s>", progname, rc, strerror(rc));
}

int io_close_ocb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
    iofunc_notify_remove(ctp, ml_attr.notify);
    return iofunc_close_ocb_default(ctp, reserved, ocb);
}

int io_notify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb)
{
    int known;
    int ret = 0;
    int counts[3] = {1, 1, 1};
    int rc;
    int trig = 0;
    struct ml_dev *dev;
    struct ml_interest *n;
    struct ml_class *cls;
    struct ml_card *card;

    if ((rc = pthread_mutex_lock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: io_notify() : dev_attr_mutex lock failed %d <%s>", progname, rc, strerror(rc));
    if (TAILQ_FIRST(&ocb->classes) != NULL) {
        known = 1;
        TAILQ_FOREACH(dev, &ml_state.devs, link) {
            TAILQ_FOREACH(cls, &ocb->classes, link) {
                if (cls->type == dev->type) {
                    known = 0;
                    TAILQ_FOREACH(n, &ocb->interests, link) {
                        if (n->dev == dev)
                            known = 1;
                    }
                    if (known == 0) {
                        trig |= _NOTIFY_COND_INPUT;
                        break;
                    }
                }
            }
        }
        if (!(trig & _NOTIFY_COND_INPUT) && TAILQ_FIRST(&ocb->interests) != NULL) {
            TAILQ_FOREACH(n, &ocb->interests, link) {
                if (n->event != NULL) {
                    trig = trig | _NOTIFY_COND_INPUT;
                    known = 0;
                    break;
                }
            }
        }
        if (!(trig & _NOTIFY_COND_INPUT)) {
            TAILQ_FOREACH(card, &cards, link) {
                TAILQ_FOREACH(cls, &ocb->classes, link) {
                    if (cls->type == card->info.type) {
                        known = 0;
                        TAILQ_FOREACH(n, &ocb->interests, link) {
                            if (n->dev == card)
                                known = 1;
                        }
                        if (known == 0) {
                            trig |= _NOTIFY_COND_INPUT;
                            break;
                        }
                    }
                }
            }
        }
    }
    ret = iofunc_notify(ctp, msg, ml_attr.notify, trig, counts, NULL);
    if ((rc = pthread_mutex_unlock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: io_notify() : dev_attr_mutex unlock failed %d <%s>", progname, rc, strerror(rc));
    return ret;
}

int io_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
    return iofunc_open_default(ctp, msg, handle, extra);
}

struct ml_client *ocb_calloc(resmgr_context_t *ctp, struct ml_attr *attr)
{
    struct ml_client *c;
    int rc;

    if ((c = calloc(1, sizeof(*c))) == NULL) {
        ml_log(0x8000, 1, 1, "%s: ocb_calloc() - %s", progname, strerror(errno));
        return NULL;
    }
    TAILQ_INIT(&c->interests);
    TAILQ_INIT(&c->classes);
    c->buf = NULL;
    c->ocb.offset = 0;
    if ((rc = pthread_mutex_lock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: mutex lock failed %d <%s>", progname, rc, strerror(rc));
    ml_attr.ctrl.nclients++;
    TAILQ_INSERT_TAIL(&clients, c, link);
    if ((rc = pthread_mutex_unlock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: mutex unlock failed %d <%s>", progname, rc, strerror(rc));
    return c;
}

int io_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
    int status;
    unsigned nbytes;
    size_t len;
    int known = 0;
    int nparts;
    struct ml_dev *dev;
    struct ml_card *card;
    struct ml_interest *n;
    struct ml_class *cls;
    char *path;
    int rc;
    int nleft;
    struct ml_mnt *m;

    if ((rc = pthread_mutex_lock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: io_read() : dev_attr_mutex lock failed %d <%s>", progname, rc, strerror(rc));
    if ((rc = pthread_mutex_lock(&massctrl_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: io_read() : MassCtrl_mutex lock failed %d <%s>", progname, rc, strerror(rc));
    if ((status = iofunc_read_verify(ctp, msg, ocb, NULL)) != EOK)
        return status;
    if (msg->i.xtype & _IO_XTYPE_READCOND)
        return ENOSYS;
    if (TAILQ_FIRST(&ocb->classes) == NULL) {
        len = 0;
        if (ocb->ocb.offset == 0) {
            ocb->buf = malloc(500);
            memset(ocb->buf, 0, 500);
            TAILQ_FOREACH(dev, &ml_state.devs, link) {
                TAILQ_FOREACH(m, &dev->mounts, link) {
                    if (m->path != NULL)
                        path = strdup(m->path);
                    else
                        path = strdup("Device Not Mounted");
                    if (!(dev->flags & 0x10) && m->mode != 0) {
                        sprintf(ocb->buf + len, "ADD_USB_%s_%s\n", type_name(dev->type), path);
                        len = strlen(ocb->buf);
                    } else {
                        sprintf(ocb->buf + len, "%s\n", path);
                        len = strlen(ocb->buf);
                    }
                    free(path);
                }
            }
            TAILQ_FOREACH(card, &cards, link) {
                TAILQ_FOREACH(m, &card->mounts, link) {
                    if (m->path != NULL)
                        path = strdup(m->path);
                    else
                        path = strdup("Device Not Mounted");
                    if (!(card->flags & 0x10) && m->mode != 0) {
                        sprintf(ocb->buf + len, "ADD_SDC_MSD_%s\n", path);
                        len = strlen(ocb->buf);
                    } else {
                        sprintf(ocb->buf + len, "%s\n", path);
                        len = strlen(ocb->buf);
                    }
                    free(path);
                }
            }
            ocb->size = strlen(ocb->buf);
        }
        nleft = ocb->size - ocb->ocb.offset;
        nbytes = min(msg->i.nbytes, nleft);
        if (nbytes != 0) {
            SETIOV(ctp->iov, ocb->buf + ocb->ocb.offset, nbytes);
            _IO_SET_READ_NBYTES(ctp, nbytes);
            ocb->ocb.offset += nbytes;
            nparts = 1;
        } else {
            _IO_SET_READ_NBYTES(ctp, 0);
            nparts = 0;
            ocb->ocb.offset = 0;
            free(ocb->buf);
        }
    } else {
        len = 0;
        if (ocb->ocb.offset == 0) {
            ocb->buf = malloc(500);
            memset(ocb->buf, 0, 500);
            if ((ocb->flags & 0x1000) && (ocb->flags & 1)) {
                sprintf(ocb->buf + len, "DETECTION_IN_PROGRESS\n");
                len = strlen(ocb->buf);
                ocb->flags = 0x1000;
            } else {
                if (TAILQ_FIRST(&ocb->interests) != NULL) {
                    TAILQ_FOREACH(n, &ocb->interests, link) {
                        if (n->event != NULL) {
                            TAILQ_FOREACH(m, &n->event->mounts, link) {
                                if (m->path != NULL)
                                    path = strdup(m->path);
                                else
                                    path = strdup("Device_Not_Mounted");
                                if (!(n->event->flags & 0x10) && m->mode != 0) {
                                    if (ml_attr.ctrl.timestamps)
                                        sprintf(ocb->buf + len, "REM_%s_%s_%s_<%f>\n", bus_name(n->event->bus),
                                                type_name(n->event->type), path,
                                                n->event->time.tv_sec + n->event->time.tv_nsec * 1e-9);
                                    else
                                        sprintf(ocb->buf + len, "REM_%s_%s_%s\n", bus_name(n->event->bus),
                                                type_name(n->event->type), path);
                                    len = strlen(ocb->buf);
                                } else {
                                    if (ml_attr.ctrl.timestamps)
                                        sprintf(ocb->buf + len, "REM_%s_<%f>\n", path + 4,
                                                n->event->time.tv_sec + n->event->time.tv_nsec * 1e-9);
                                    else
                                        sprintf(ocb->buf + len, "REM_%s\n", path + 4);
                                    len = strlen(ocb->buf);
                                }
                                free(path);
                            }
                            TAILQ_REMOVE(&ocb->interests, n, link);
                            free_interest(n);
                        }
                    }
                }
                TAILQ_FOREACH(dev, &ml_state.devs, link) {
                    TAILQ_FOREACH(cls, &ocb->classes, link) {
                        if (cls->type == dev->type) {
                            known = 0;
                            TAILQ_FOREACH(n, &ocb->interests, link) {
                                if (n->dev == dev)
                                    known = 1;
                            }
                            if (known == 0) {
                                TAILQ_FOREACH(m, &dev->mounts, link) {
                                    if (m->path != NULL)
                                        path = strdup(m->path);
                                    else
                                        path = strdup("Device_Not_Mounted");
                                    if (!(dev->flags & 0x10) && m->mode != 0) {
                                        if (ml_attr.ctrl.timestamps)
                                            sprintf(ocb->buf + len, "ADD_USB_%s_%s_<%f>\n", type_name(dev->type), path,
                                                    dev->inserted.tv_sec + dev->inserted.tv_nsec * 1e-9);
                                        else
                                            sprintf(ocb->buf + len, "ADD_USB_%s_%s\n", type_name(dev->type), path);
                                        len = strlen(ocb->buf);
                                    } else {
                                        if (ml_attr.ctrl.timestamps)
                                            sprintf(ocb->buf + len, "%s_<%f>\n", path,
                                                    dev->inserted.tv_sec + dev->inserted.tv_nsec * 1e-9);
                                        else
                                            sprintf(ocb->buf + len, "%s\n", path);
                                        len = strlen(ocb->buf);
                                    }
                                    free(path);
                                }
                                if ((rc = add_interest(ocb, dev)) != 0)
                                    ml_log(0x8000, 1, 2, "%s: failed to update event delivered! <%s>", progname,
                                           strerror(rc));
                            }
                        }
                    }
                }
                TAILQ_FOREACH(card, &cards, link) {
                    TAILQ_FOREACH(cls, &ocb->classes, link) {
                        if (cls->type == card->info.type) {
                            known = 0;
                            TAILQ_FOREACH(n, &ocb->interests, link) {
                                if (n->dev == card)
                                    known = 1;
                            }
                            if (known == 0) {
                                TAILQ_FOREACH(m, &card->mounts, link) {
                                    if (m->path != NULL)
                                        path = strdup(m->path);
                                    else
                                        path = strdup("Device Not Mounted");
                                    if (!(card->flags & 0x10) && m->mode != 0) {
                                        if (ml_attr.ctrl.timestamps)
                                            sprintf(ocb->buf + len, "ADD_SDC_MSD_%s_<%f>\n", path,
                                                    card->inserted.tv_sec + card->inserted.tv_nsec * 1e-9);
                                        else
                                            sprintf(ocb->buf + len, "ADD_SDC_MSD_%s\n", path);
                                        len = strlen(ocb->buf);
                                    } else {
                                        if (ml_attr.ctrl.timestamps)
                                            sprintf(ocb->buf + len, "%s_<%f>\n", path,
                                                    card->inserted.tv_sec + card->inserted.tv_nsec * 1e-9);
                                        else
                                            sprintf(ocb->buf + len, "%s\n", path);
                                        len = strlen(ocb->buf);
                                    }
                                    free(path);
                                }
                                if ((rc = add_interest(ocb, card)) != 0)
                                    ml_log(0x8000, 1, 2, "%s: failed to update event delivered! <%s>", progname,
                                           strerror(rc));
                            }
                        }
                    }
                }
            }
            ocb->size = strlen(ocb->buf);
        }
        nleft = ocb->size - ocb->ocb.offset;
        nbytes = min(msg->i.nbytes, nleft);
        if (nbytes != 0) {
            SETIOV(ctp->iov, ocb->buf + ocb->ocb.offset, nbytes + 1);
            _IO_SET_READ_NBYTES(ctp, nbytes + 1);
            ocb->ocb.offset += nbytes;
            nparts = 1;
        } else {
            _IO_SET_READ_NBYTES(ctp, 0);
            nparts = 0;
            ocb->ocb.offset = 0;
            free(ocb->buf);
        }
    }
    if (msg->i.nbytes > 0)
        ocb->ocb.flags |= IOFUNC_ATTR_ATIME;
    if ((rc = pthread_mutex_unlock(&massctrl_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: io_read() : MassCtrl_mutex unlock failed %d <%s>", progname, rc, strerror(rc));
    if ((rc = pthread_mutex_unlock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: io_read() : dev_attr_mutex unlock failed %d <%s>", progname, rc, strerror(rc));
    return _RESMGR_NPARTS(nparts);
}

int io_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
    int status;
    int nonblock;
    char *buf;

    if ((status = iofunc_write_verify(ctp, msg, ocb, &nonblock)) != EOK)
        return status;
    if (msg->i.xtype & _IO_XTYPE_READCOND)
        return ENOSYS;
    _IO_SET_WRITE_NBYTES(ctp, msg->i.nbytes);
    if ((buf = malloc(msg->i.nbytes + 1)) == NULL)
        return ENOMEM;
    if (msg->i.nbytes > 0) {
        if (resmgr_msgread(ctp, buf, msg->i.nbytes, sizeof(msg->i)) == -1)
            ml_log(0x8000, 1, 1, "%s: io_write():resmgr_msgread() failed %d <%s>", progname, errno, strerror(errno));
        buf[msg->i.nbytes] = '\0';
        ocb->ocb.flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
    }
    process_data(buf, ocb);
    free(buf);
    return _RESMGR_NPARTS(0);
}

int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
    int nbytes;
    int status;
    int rc;
    struct ml_card *card;
    void *data;

    if ((status = iofunc_devctl_default(ctp, msg, ocb)) != _RESMGR_DEFAULT)
        return status;
    nbytes = 0;
    status = 0;
    data = _DEVCTL_DATA(msg->i);
    switch ((unsigned)msg->i.dcmd) {
    case DCMD_ML_ENABLE_USB:
        ml_log(0x8000, 1, 1, "%s: devctl(ENABLE_DISABLE_USB) not implemented!\n", progname);
        break;
    case DCMD_ML_ENABLE_HISPEED:
        ml_log(0x8000, 1, 4, "%s: devctl( ENABLE_DISABLE_HISPEED ) received!\n", progname);
        if (switch_usb_driver(*(int *)data, 3) != 0)
            ml_log(0x8000, 1, 2, "%s: mounting/unmounting EHCI driver failed!", progname);
        nbytes = 0;
        break;
    case DCMD_ML_GET_DESCRIPTORS:
        ml_log(0x8000, 1, 4, "%s: devctl( GET_DEVICE_DESCRIPTORS ) received!\n", progname);
        if ((rc = get_descriptors(data)) == 0)
            nbytes = sizeof(struct ml_desc);
        else
            ml_log(0x8000, 1, 2, "%s: devctl( GET_DEVICE_DESCRIPTORS ) failed! [%s]", progname, strerror(rc));
        break;
    case DCMD_ML_UNPLUG:
        ml_log(0x8000, 1, 4, "%s: devctl( UNPLUG_DEVICE ) received!", progname);
        break;
    case DCMD_ML_CARD_INSERTED:
        ml_log(0x8000, 1, 4, "%s: devctl( CARD_INSERTED ) received!\n", progname);
        if (data == NULL)
            return EINVAL;
        if ((card = calloc(1, sizeof(*card))) == NULL)
            return ENOMEM;
        memcpy(&card->info, data, sizeof(card->info));
        memset(&msg->o, 0, sizeof(msg->o));
        msg->o.ret_val = 0;
        msg->o.nbytes = 0;
        if (MsgReply(ctp->rcvid, 0, msg, 0) == -1)
            ml_log(0x8000, 1, 1, "%s: io_devctl():MsgReply() failed %d <%s>", progname, errno, strerror(errno));
        if ((rc = card_device_insertion(card)) != 0)
            ml_log(0x8000, 1, 2, "%s: card_device_insertion failed : %s\n", progname, strerror(rc));
        return EOK;
    case DCMD_ML_CARD_REMOVED:
        ml_log(0x8000, 1, 4, "%s: devctl( CARD_REMOVED ) received!\n", progname);
        if ((rc = card_device_removal(data)) != 0)
            ml_log(0x8000, 1, 2, "%s: card_device_removal failed : %s\n", progname, strerror(rc));
        break;
    default:
        ml_log(0x8000, 1, 1, "%s: Unknown devctl() received!\n", progname);
        return ENOSYS;
    }
    memset(&msg->o, 0, sizeof(msg->o));
    msg->o.ret_val = status;
    msg->o.nbytes = nbytes;
    SETIOV(ctp->iov, &msg->o, sizeof(msg->o) + nbytes);
    return _RESMGR_NPARTS(1);
}

#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include "resmgr.h"
#include "hblog.h"
#include "hb_i2c.h"

typedef struct {
    int tid;
    int pid;
    int rcvid;
} lock_client_t;

typedef struct lock_node {
    lock_client_t client;
    struct lock_node *next;
} lock_node_t;

static int owner_pid = -1;
static int owner_tid = -1;
static lock_node_t *queue;

static int queue_add(lock_client_t *client)
{
    lock_node_t *node;
    lock_node_t *cur;

    node = calloc(1, sizeof(*node));
    if (node != NULL && client != NULL) {
        node->client.tid = client->tid;
        node->client.pid = client->pid;
        node->client.rcvid = client->rcvid;
        if (queue == NULL) {
            queue = node;
        } else {
            cur = queue;
            while (cur->next != NULL)
                cur = cur->next;
            cur->next = node;
        }
        return 0;
    }
    free(node);
    return ENOMEM;
}

void queue_remove(lock_client_t *client)
{
    lock_node_t *cur = queue;
    lock_node_t *prev;

    if (cur != NULL && client != NULL) {
        prev = cur;
        do {
            if (client->tid == cur->client.tid && client->pid == cur->client.pid) {
                if (cur == queue)
                    queue = cur->next;
                else
                    prev->next = cur->next;
                free(cur);
                break;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != NULL);
    }
}

int queue_get(lock_client_t *client)
{
    lock_node_t *cur = queue;

    if (cur != NULL && client != NULL) {
        queue = cur->next;
        client->tid = cur->client.tid;
        client->pid = cur->client.pid;
        client->rcvid = cur->client.rcvid;
        free(cur);
        return 0;
    }
    return -1;
}

int bus_lock(lock_client_t *client)
{
    if (owner_tid != -1 && owner_pid != -1)
        return EBUSY;
    if (client == NULL)
        return -1;
    owner_tid = client->tid;
    owner_pid = client->pid;
    return 0;
}

int bus_unlock(lock_client_t *client)
{
    if (owner_tid == -1 || owner_pid == -1)
        return EINVAL;
    owner_tid = -1;
    owner_pid = -1;
    return 0;
}

int i2c_unblock(resmgr_context_t *ctp, io_pulse_t *msg, i2c_ocb_t *ocb)
{
    int ret;
    lock_client_t client;

    ret = iofunc_unblock_default(ctp, msg, (void *)ocb);
    if (ret != _RESMGR_DEFAULT)
        return ret;
    if (ocb != NULL && ctp != NULL) {
        if (iofunc_attr_lock((void *)ocb) == EOK) {
            if (ctp->info.tid == owner_tid && ctp->info.pid == owner_pid) {
                client.tid = ctp->info.tid;
                client.pid = ctp->info.pid;
                client.rcvid = -1;
                if (bus_unlock(&client) == 0 && queue_get(&client) != -1) {
                    bus_lock(&client);
                    MsgReply(client.rcvid, 0, NULL, 0);
                }
            } else {
                client.tid = ctp->info.tid;
                client.pid = ctp->info.pid;
                client.rcvid = -1;
                queue_remove(&client);
            }
            iofunc_attr_unlock((void *)ocb);
        }
        return 0;
    }
    return -1;
}

int i2c_connect_unblock(resmgr_context_t *ctp, io_pulse_t *msg, void *reserved)
{
    int ret;
    lock_client_t client;

    ret = iofunc_unblock_default(ctp, msg, reserved);
    if (ret != _RESMGR_DEFAULT)
        return ret;
    if (ctp != NULL) {
        if (iofunc_attr_lock((void *)reserved) == EOK) {
            if (ctp->info.tid == owner_tid && ctp->info.pid == owner_pid) {
                client.tid = ctp->info.tid;
                client.pid = ctp->info.pid;
                client.rcvid = -1;
                if (bus_unlock(&client) == 0 && queue_get(&client) != -1) {
                    bus_lock(&client);
                    MsgReply(client.rcvid, 0, NULL, 0);
                }
            } else {
                client.tid = ctp->info.tid;
                client.pid = ctp->info.pid;
                client.rcvid = -1;
                queue_remove(&client);
            }
            iofunc_attr_unlock((void *)reserved);
        }
        return 0;
    }
    return -1;
}

int i2c_close_ocb(resmgr_context_t *ctp, void *reserved, i2c_ocb_t *ocb)
{
    lock_client_t client;

    if (ctp != NULL && ocb != NULL) {
        if (iofunc_attr_lock((void *)ocb) == EOK) {
            if (ctp->info.tid == owner_tid && ctp->info.pid == owner_pid) {
                client.tid = ctp->info.tid;
                client.pid = ctp->info.pid;
                client.rcvid = -1;
                if (bus_unlock(&client) == 0 && queue_get(&client) != -1) {
                    bus_lock(&client);
                    MsgReply(client.rcvid, 0, NULL, 0);
                }
            }
            iofunc_attr_unlock((void *)ocb);
        }
        return iofunc_close_ocb_default(ctp, reserved, (void *)ocb);
    }
    return -1;
}

void log_devctl(hb_i2c_t *dev, int cmd, int tid, int pid)
{
    if (dev != NULL && dev->verbose > 2) {
        switch (cmd) {
        case DCMD_I2C_MASTER_RECV:
            hb_info("DCMD_I2C_MASTER_RECV: pid=%d, tid=%d", pid, tid);
            break;
        case DCMD_I2C_UNLOCK:
            hb_info("DCMD_I2C_UNLOCK: pid=%d, tid=%d", pid, tid);
            break;
        case DCMD_I2C_MASTER_SEND:
            hb_info("DCMD_I2C_MASTER_SEND: pid=%d, tid=%d", pid, tid);
            break;
        case DCMD_I2C_RECV:
            hb_info("DCMD_I2C_RECV, pid=%d: tid=%d", pid, tid);
            break;
        case DCMD_I2C_SET_BUS_SPEED:
            hb_info("DCMD_I2C_SET_BUS_SPEED: pid=%d, tid=%d", pid, tid);
            break;
        case DCMD_I2C_LOCK:
            hb_info("DCMD_I2C_LOCK: pid=%d, tid=%d", pid, tid);
            break;
        case DCMD_I2C_SET_SLAVE_ADDR:
            hb_info("DCMD_I2C_SET_SLAVE_ADDR: pid=%d, tid=%d", pid, tid);
            break;
        case DCMD_I2C_SENDRECV:
            hb_info("DCMD_I2C_SENDRECV: pid=%d, tid=%d", pid, tid);
            break;
        case DCMD_I2C_SEND:
            hb_info("DCMD_I2C_SEND, pid=%d: tid=%d", pid, tid);
            break;
        case DCMD_I2C_DRIVER_INFO:
            hb_info("DCMD_I2C_DRIVER_INFO: pid=%d, tid=%d", pid, tid);
            break;
        }
    }
}

int i2c_devctl(resmgr_context_t *ctp, io_devctl_t *msg, i2c_ocb_t *ocb)
{
    i2c_dev_t *dev;
    int ret;
    int status;
    int err;
    lock_client_t client;
    lock_client_t owner;
    int nbytes;
    int info;

    if (msg != NULL && ctp != NULL && ocb != NULL) {
        dev = ocb->hdr.attr;
        ret = iofunc_devctl_default(ctp, msg, (void *)ocb);
        if (ret != _RESMGR_DEFAULT)
            return ret;
        log_devctl(dev->hdl, msg->i.dcmd, ctp->info.tid, ctp->info.pid);
        switch (msg->i.dcmd) {
        case DCMD_I2C_SET_SLAVE_ADDR:
            if (msg->i.nbytes < (int)sizeof(i2c_addr_t))
                return EINVAL;
            ocb->slave = *(i2c_addr_t *)_DEVCTL_DATA(msg->i);
            memset(&msg->o, 0, sizeof(msg->o));
            msg->o.ret_val = 0;
            msg->o.nbytes = 0;
            return _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o));
        case DCMD_I2C_SET_BUS_SPEED:
            if (msg->i.nbytes < (int)sizeof(uint32_t))
                return EINVAL;
            ocb->bus_speed = *(uint32_t *)_DEVCTL_DATA(msg->i);
            memset(&msg->o, 0, sizeof(msg->o));
            msg->o.ret_val = 0;
            msg->o.nbytes = 0;
            return _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o));
        case DCMD_I2C_MASTER_SEND:
        case DCMD_I2C_SEND:
            return devctl_send(ctp, msg, ocb);
        case DCMD_I2C_MASTER_RECV:
        case DCMD_I2C_RECV:
            return devctl_recv(ctp, msg, ocb);
        case DCMD_I2C_SENDRECV:
            return devctl_sendrecv(ctp, msg, ocb);
        case DCMD_I2C_LOCK:
            err = iofunc_attr_lock((void *)ocb);
            if (err == EOK) {
                client.tid = ctp->info.tid;
                client.pid = ctp->info.pid;
                client.rcvid = ctp->rcvid;
                if (bus_lock(&client) == EBUSY) {
                    if (queue_add(&client) == 0) {
                        iofunc_attr_unlock((void *)ocb);
                        return _RESMGR_NOREPLY;
                    }
                    iofunc_attr_unlock((void *)ocb);
                    return ENOMEM;
                }
                iofunc_attr_unlock((void *)ocb);
            }
            return err;
        case DCMD_I2C_UNLOCK:
            err = iofunc_attr_lock((void *)ocb);
            if (err == EOK) {
                owner.tid = ctp->info.tid;
                owner.pid = ctp->info.pid;
                owner.rcvid = -1;
                status = bus_unlock(&owner);
                if (status != 0) {
                    iofunc_attr_unlock((void *)ocb);
                    return status;
                }
                if (queue_get(&owner) != -1) {
                    bus_lock(&owner);
                    MsgReply(owner.rcvid, 0, NULL, 0);
                }
                iofunc_attr_unlock((void *)ocb);
            }
            return err;
        case DCMD_I2C_DRIVER_INFO:
            if (dev->mfuncs.driver_info(dev->hdl, _DEVCTL_DATA(msg->i)) == -1)
                return EIO;
            memset(&msg->o, 0, sizeof(msg->o));
            msg->o.ret_val = 0;
            msg->o.nbytes = sizeof(i2c_driver_info_t);
            return _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + sizeof(i2c_driver_info_t));
        default:
            ret = dev->mfuncs.ctl(dev->hdl, msg->i.dcmd, _DEVCTL_DATA(msg->i), msg->i.nbytes, &nbytes, &info);
            if (ret != EOK)
                return ret;
            memset(&msg->o, 0, sizeof(msg->o));
            msg->o.ret_val = info;
            msg->o.nbytes = nbytes;
            return _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + nbytes);
        }
    }
    return ENOSYS;
}

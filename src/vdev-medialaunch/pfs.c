#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <spawn.h>
#include <sys/stat.h>
#include <sys/usbdi.h>
#include "vdev-medialaunch.h"

int send_usb_command(struct usbd_pipe *pipe, _uint32 flags, _uint16 request, _uint16 rtype, _uint16 value,
                     _uint16 index, void *buf, _uint32 len)
{
    int rc = EINVAL;
    struct usbd_urb *urb = NULL;
    void *mem = NULL;
    _uint32 length;
    _uint32 status = -1;

    if ((mem = usbd_alloc(len)) != NULL) {
        if ((urb = usbd_alloc_urb(NULL)) != NULL) {
            usbd_setup_vendor(urb, flags, request, rtype, value, index, mem, len);
            if ((rc = usbd_io(urb, pipe, NULL, NULL, 0)) == 0) {
                if ((rc = usbd_urb_status(urb, &status, &length)) == 0 && !(status & USBD_STATUS_CMP_ERR)) {
                    memcpy(buf, mem, length < len ? length : len);
                } else if (status & USBD_STATUS_TIMEOUT) {
                    rc = ETIMEDOUT;
                } else if ((status & USBD_USB_STATUS_MASK) == USBD_STATUS_STALL) {
                    rc = ENODATA;
                } else if ((status & USBD_USB_STATUS_MASK) == USBD_STATUS_NOT_ACCESSED) {
                    rc = ENODEV;
                }
            } else {
                ml_log(0x8000, 1, 1, "%s: send_usb_command(): <%s>", progname, strerror(rc));
                rc = EIO;
            }
            usbd_free_urb(urb);
        }
        if (mem != NULL)
            usbd_free(mem);
    } else {
        rc = ENOMEM;
    }
    return rc;
}

int get_ms_os_descriptor(usbd_device_instance_t *inst, struct usbd_device *dev, unsigned char *out)
{
    int i;
    int found = 0;
    int rc = ENODEV;
    struct usbd_desc_node *ifnode = NULL;
    struct usbd_desc_node *node = NULL;
    usbd_descriptors_t *desc = NULL;
    usbd_interface_descriptor_t *ifdesc = NULL;
    struct usbd_pipe *pipe = NULL;
    unsigned char buf[40];
    unsigned char ext[40];

    if (inst == NULL || dev == NULL || out == NULL)
        return EINVAL;
    memset(buf, 0, 40);
    ifdesc = usbd_interface_descriptor(dev, inst->config, inst->iface, inst->alternate, &ifnode);
    found = 0;
    i = 0;
    while ((desc = usbd_parse_descriptors(dev, ifnode, USB_DESC_ENDPOINT, i, &node)) != NULL) {
        switch (desc->endpoint.bmAttributes) {
        case USB_ATTRIB_CONTROL:
            if (usbd_open_pipe(dev, desc, &pipe) == 0)
                found = 1;
            break;
        }
        i++;
    }
    if (found) {
        if (pipe != NULL)
            rc = send_usb_command(pipe, 1, 6, 0x80, 0x3ee, 0, buf, 18);
        if (rc != 0 && rc != ENODATA) {
            usbd_reset_device(dev);
        } else {
            *out = buf[16];
            rc = ENODEV;
            if (memcmp(&buf[2], ms_os_signature, 14) == 0 && buf[17] == 0) {
                if ((rc = send_usb_command(pipe, 1, *out, 0xc0, 0, 4, ext, 40)) == 0)
                    memcpy(out + 1, &ext[16], 24);
            }
        }
        usbd_close_pipe(pipe);
    }
    return rc;
}

int is_pfs_device(usbd_device_instance_t *inst, struct usbd_device *dev)
{
    unsigned char info[25];
    struct ml_cfg *cfg;

    cfg = find_config(inst->ident.vendor, inst->ident.device, "PFS");
    if (cfg != NULL && cfg->type != NULL && cfg->driver != NULL && strcmp(cfg->type, "PFS") == 0 &&
        cfg->vendor == inst->ident.vendor && cfg->device == inst->ident.device)
        return 1;
    if (get_ms_os_descriptor(inst, dev, info) == 0 && strcmp((char *)&info[3], "MTP") == 0)
        return 1;
    return 0;
}

int pfs_index(void)
{
    char path[50];
    int i;

    for (i = 0; i <= 126; i++) {
        sprintf(path, "/fs/pfs%d", i);
        if (access(path, F_OK) != 0)
            break;
    }
    return i;
}

int pfs_add_mount(struct ml_dev *dev, int idx)
{
    char path[50];
    int retries = 100;
    unsigned wait = 100;
    struct stat64 st;
    int ret = 0;
    int left;

    memset(path, 0, 50);
    sprintf(path, "/fs/pfs%d", idx);
    while (stat64(path, &st) == -1 && --retries != 0) {
        left = wait;
        while (left = delay(left), left != 0)
            ;
    }
    if (retries == 0) {
        ret = ENOENT;
    } else if (access(path, R_OK | W_OK) == 0) {
        if ((ret = add_mount(dev, 0, "PFS", path, path, 1)) != 0)
            ml_log(0x8000, 1, 2, "%s: Failed to add mount: <%s>", progname, strerror(ret));
    } else if (access(path, R_OK) == 0) {
        if ((ret = add_mount(dev, 0, "PFS", path, path, 2)) != 0)
            ml_log(0x8000, 1, 2, "%s: Failed to add mount: <%s>", progname, strerror(ret));
    } else {
        report_event(0, 8, dev, 0, "ADD_USB_PFS_IGN_%d_BUS_%d_DEV_%d", 4, dev->busno, dev->devno);
        ml_log(0x8000, 1, 4, "%s: Possible corrupt filesystem : %s\n", progname, path);
    }
    return ret;
}

int pfs_stop_driver(struct ml_dev *dev)
{
    struct ml_client *c;
    struct ml_interest *n;
    int ret;

    TAILQ_FOREACH(c, &clients, link) {
        TAILQ_FOREACH(n, &c->interests, link) {
            if (n->dev == dev) {
                if ((ret = add_removal_event(n, dev)) != 0)
                    ml_log(0x8000, 1, 2, "%s: add_removal_event failed! : <%s>", progname, strerror(ret));
            }
        }
    }
    if (dev->pid != 0)
        stop_driver(dev->pid);
    return 0;
}

int pfs_start_driver(struct ml_dev *dev)
{
    char *argv[20];
    char opts[50];
    char path[50];
    int idx;
    int argc;
    int ret;
    pid_t pid;
    struct ml_cfg *cfg;
    struct inheritance inherit;

    ret = 0;
    cfg = dev->cfg;
    idx = argc = 0;
    memset(path, 0, 50);
    memset(&inherit, 0, sizeof(inherit));
    inherit.flags = SPAWN_SEARCH_PATH;
    ml_log(0x8000, 1, 4, "Starting io-fs-media (-dpfs) driver - Vendor 0x%x ( %s ) - Device 0x%x (%s)", dev->vid,
           dev->manufacturer ? dev->manufacturer : "", dev->did, dev->product ? dev->product : "");
    idx = pfs_index();
    argv[argc++] = cfg != NULL && cfg->driver != NULL ? cfg->driver : "io-fs-media";
    sprintf(opts, "-dpfs,%s,device=%d:%d:%d,mount=/fs/pfs%d",
            cfg->args != NULL ? spaces_to_commas(cfg->args) : "ignore=0b951720,ignore=0b957720,debug=0",
            dev->busno, dev->devno, dev->iface, idx);
    argv[argc++] = opts;
    argv[argc] = NULL;
    if ((pid = spawn(argv[0], 0, NULL, &inherit, argv, NULL)) != -1) {
        dev->pid = pid;
        if (pfs_add_mount(dev, idx) != 0) {
            report_event(16, 8, dev, 0, "ADD_USB_PFS_IGN_%d_BUS_%d_DEV_%d", 3, dev->busno, dev->devno);
            ml_log(0x8000, 1, 4, "%s - PFS Driver didn't create device entry", progname);
            ret = ENODEV;
        }
    } else {
        ret = errno;
        ml_log(0x8000, 1, 4, "%s - spawnning io-fs-media driver failed.<%d>[%s]", progname, ret, strerror(ret));
        report_event(16, 8, dev, 0, "ADD_USB_PFS_IGN_%d_BUS_%d_DEV_%d", 7, dev->busno, dev->devno);
    }
    return ret;
}

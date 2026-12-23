#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <pthread.h>
#include <sys/usbdi.h>
#include "vdev-medialaunch.h"

int remove_device_interests(struct ml_dev *dev)
{
    struct ml_client *c;
    struct ml_interest *n;
    int rc;

    TAILQ_FOREACH(c, &clients, link) {
        TAILQ_FOREACH(n, &c->interests, link) {
            if (n->dev == dev) {
                if ((rc = add_removal_event(n, dev)) != 0)
                    ml_log(0x8000, 1, 2, "%s: add_removal_event failed! : <%s>", progname, strerror(rc));
            }
        }
    }
    remove_mounts(dev);
    if (dev->pid)
        stop_driver(dev->pid);
    return 0;
}

int hub_start_driver(struct ml_dev *dev)
{
    return 0;
}

void get_topology(struct usbd_connection *conn, usbd_device_instance_t *inst, struct ml_dev *dev)
{
    usbd_bus_topology_t topo;
    int rc;

    if ((rc = usbd_topology_ext(conn, inst->path, &topo)) != 0) {
        ml_log(0x8000, 1, 2, "%s: usbd_topology_ext():<%s>", progname, strerror(rc));
        dev->hub_devno = 0;
        dev->hub_port = 0;
        dev->port_speed = 0;
    } else {
        dev->hub_devno = topo.ports[inst->devno].upstream_devno;
        dev->hub_port = topo.ports[inst->devno].upstream_port;
        dev->port_speed = topo.ports[inst->devno].upstream_port_speed;
    }
}

void get_strings(struct usbd_device *device, usbd_device_descriptor_t *ddesc, struct ml_dev *dev)
{
    char *s;

    if ((s = usbd_string(device, ddesc->iManufacturer, 0)) != NULL)
        dev->manufacturer = strdup(s);
    if ((s = usbd_string(device, ddesc->iProduct, 0)) != NULL)
        dev->product = strdup(s);
    if ((s = usbd_string(device, ddesc->iSerialNumber, 0)) != NULL)
        dev->serial = strdup(s);
}

int check_duplicate(usbd_device_instance_t *inst)
{
    struct usbd_device *device;
    struct usbd_connection *conn = NULL;
    usbd_device_ident_t ident = {USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD,
                                 USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD};
    usbd_connect_parm_t parm = {NULL, USB_VERSION, USBD_VERSION, 0, 0, NULL, 0, &ident, NULL, 60};
    struct ml_dev *d;
    usbd_bus_topology_t topo;
    int rc = 0;

    if ((rc = usbd_connect(&parm, &conn)) == 0) {
        if ((rc = usbd_attach(conn, inst, 0, &device)) == 0) {
            if ((rc = usbd_topology_ext(conn, inst->path, &topo)) == 0) {
                ml_log(0x8000, 5, 3,
                       "%s: Device Connected <vid:0x%x> <did:0x%x> <busno:%d> <devno:%d> <upstream_port:%d> "
                       "<upstream_device:%d>",
                       progname, inst->ident.vendor, inst->ident.device, inst->path, inst->devno,
                       topo.ports[inst->devno].upstream_port, topo.ports[inst->devno].upstream_devno);
                TAILQ_FOREACH(d, &ml_state.devs, link) {
                    if (d->vid == inst->ident.vendor && d->did == inst->ident.device && d->iface == inst->iface &&
                        d->hub_port == topo.ports[inst->devno].upstream_port &&
                        d->hub_devno == topo.ports[inst->devno].upstream_devno && d->devno == inst->devno &&
                        d->busno == inst->path) {
                        ml_log(0x8000, 1, 1,
                               "%s: Multiple callback from USB stack for <vid:0x%x> <did:0x%x> <devno:%d> "
                               "<upstream_port:%d> <upstream_device:%d>",
                               progname, inst->ident.vendor, inst->ident.device, inst->devno,
                               topo.ports[inst->devno].upstream_port, topo.ports[inst->devno].upstream_devno);
                        rc = EEXIST;
                    }
                }
            }
            usbd_detach(device);
        }
        usbd_disconnect(conn);
    }
    return rc;
}

void usb_device_insertion(struct usbd_connection *conn, usbd_device_instance_t *inst)
{
    struct ml_dev *dev = NULL;
    struct usbd_device *device = NULL;
    usbd_device_descriptor_t *ddesc = NULL;
    int rc;
    int pfs = 0;
    int retry = 0;
    struct ml_client *c;

    ml_log(0x8000, 5, 4, "%s: Received Insertion Callback from USB stack \n", progname);
    if (inst == NULL) {
        ml_log(0x8000, 1, 0, "%s: usb_device_insertion(): NULL pointer returned by stack.\n", progname);
        return;
    }
    if (inst->ident.dclass == 9) {
        ml_log(0x8000, 1, 4, "%s: HUB inserted, vendor <0x%04X> device <0x%04X>\n", progname, inst->ident.vendor,
               inst->ident.device);
        return;
    }
    if ((rc = check_duplicate(inst)) == 0) {
        do {
            if ((rc = usbd_attach(conn, inst, 0, &device)) == 0) {
                if ((dev = calloc(1, sizeof(*dev))) == NULL) {
                    ml_log(0x8000, 1, 1, "%s: umass_insertion():calloc():<%s>", progname, strerror(errno));
                    return;
                }
                memcpy(&dev->busno, inst, sizeof(*inst));
                if ((ddesc = usbd_device_descriptor(device, NULL)) != NULL) {
                    get_strings(device, ddesc, dev);
                    get_topology(conn, inst, dev);
                }
                if (ml_attr.ctrl.dev_ign_off) {
                    TAILQ_FOREACH(c, &clients, link) {
                        if ((c->flags >> 12) & 1)
                            c->flags |= 1;
                    }
                } else if (dev->hub_devno == 0) {
                    TAILQ_FOREACH(c, &clients, link) {
                        if ((c->flags >> 12) & 1)
                            c->flags |= 1;
                    }
                }
                ml_trigger_notify(1, 4, 0);
                if (clock_gettime(CLOCK_REALTIME, &dev->inserted) == -1)
                    ml_log(0x8000, 1, 4, "%s: clock_gettime() : %s", progname, strerror(errno));
                ml_log(0x8000, 1, 4, "Detected: Device 0x%x ( %s ) - Vendor 0x%x (%s)\n", dev->vid,
                       dev->manufacturer ? dev->manufacturer : "", dev->did, dev->product ? dev->product : "");
                if ((pfs = is_pfs_device(inst, device)) == 1)
                    ml_log(0x8000, 1, 4, "%s: MTP/PFS device detected! ", progname);
                if (usbd_detach(device) != 0)
                    ml_log(0x8000, 1, 0, "%s: Detaching from the USB device failed <%s>", progname, strerror(errno));
                if ((rc = pthread_mutex_lock(&massctrl_mutex)) != 0)
                    ml_log(0x8000, 1, 1, "%s: usb_device_insertion(): MassCtrl_mutex lock failed %d <%s>", progname,
                           rc, strerror(rc));
                TAILQ_INIT(&dev->mounts);
                TAILQ_INSERT_TAIL(&ml_state.devs, dev, link);
                if (ml_attr.ctrl.dev_ign_off == 0 && dev->hub_devno != 0) {
                    report_event(16, 7, dev, 0, "ADD_USB_DEV_IGN_%d_BUS_%d_DEV_%d", 8, dev->busno, dev->devno);
                } else if (pfs) {
                    dev->type = 8;
                    if (ml_attr.mtp_ignore)
                        report_event(16, 8, dev, 0, "ADD_USB_MTP_IGN_%d_BUS_%d_DEV_%d", 2, dev->busno, dev->devno);
                    else
                        start_device(dev);
                } else {
                    if (inst->ident.dclass == 8)
                        dev->type = 1;
                    if (ml_attr.umass_free == 0) {
                        ml_attr.umass_ignored++;
                        report_event(16, 1, dev, 0, "ADD_USB_MSD_IGN_%d_BUS_%d_DEV_%d", 1, dev->busno, dev->devno);
                        ml_log(0x8000, 1, 4, "%s: Device Ignored. maximum device limit reached! ", progname);
                    } else {
                        start_device(dev);
                    }
                }
                if ((rc = pthread_mutex_unlock(&massctrl_mutex)) != 0)
                    ml_log(0x8000, 1, 1, "%s: usb_device_insertion() : MassCtrl_mutex unlock failed %d <%s>",
                           progname, rc, strerror(rc));
                TAILQ_FOREACH(c, &clients, link) {
                    if (c->flags & 0x1001)
                        c->flags &= 0x1000;
                }
                ml_trigger_notify(1, 4, 0);
                return;
            }
            ml_log(0x8000, 1, 0, "%s:Unable to attach to device: <vid:0x%x>,<did:0x%x><errno:%d><%s> : <retry %d>",
                   progname, inst->ident.vendor, inst->ident.device, rc, strerror(rc), ++retry);
        } while (retry < 10);
    }
    __asm__("");
}

int start_device(struct ml_dev *dev)
{
    struct ml_cfg *cfg;
    int ret = 0;
    usbd_device_instance_t *inst = (usbd_device_instance_t *)&dev->busno;
    struct ml_mnt *m;

    while ((m = TAILQ_FIRST(&dev->mounts)) != NULL) {
        TAILQ_REMOVE(&dev->mounts, m, link);
        if (m != NULL) {
            free(m);
            m = NULL;
        }
    }
    if (clock_gettime(CLOCK_REALTIME, &dev->inserted) == -1)
        ml_log(0x8000, 1, 4, "%s: clock_gettime() : %s", progname, strerror(errno));
    if ((cfg = find_config(dev->vid, dev->did, type_name(dev->type))) != NULL) {
        dev->cfg = cfg;
        if (inst->ident.dclass == 8) {
            dev->type = 1;
            if (ml_attr.umass_ignore) {
                report_event(16, 1, dev, 0, "ADD_USB_MSD_IGN_%d_BUS_%d_DEV_%d", 2, dev->busno, dev->devno);
            } else {
                if ((ret = umass_start_driver(dev)) != 0)
                    ml_log(0x8000, 1, 2, "%s: umass_start_driver(): <%s>", progname, strerror(ret));
            }
        } else if (cfg->type != NULL && cfg->driver != NULL && strcmp(cfg->type, "SER") == 0) {
            dev->type = 6;
            if (ml_attr.serial_ignore) {
                report_event(16, 6, dev, 0, "ADD_USB_SER_IGN_%d_BUS_%d_DEV_%d", 2, dev->busno, dev->devno);
            } else {
                if ((ret = serial_start_driver(dev)) == 0)
                    ml_log(0x8000, 5, 4, "%s: Started serial driver successfully!", progname);
            }
        } else if (cfg->type != NULL && cfg->driver != NULL && strcmp(cfg->type, "ETH") == 0) {
            dev->type = 3;
            if (ml_attr.net_ignore) {
                report_event(16, 3, dev, 0, "ADD_USB_ETH_IGN_%d_BUS_%d_DEV_%d", 2, dev->busno, dev->devno);
            } else {
                if (ml_attr.net_free == 0) {
                    report_event(16, 3, dev, 0, "ADD_USB_ETH_IGN_%d_BUS_%d_DEV_%d", 1, dev->busno, dev->devno);
                    ret = -1;
                } else {
                    if ((ret = usb_net_mount(dev)) == 0)
                        ml_log(0x8000, 5, 4, "%s: Mounted network driver in io-net stack!", progname);
                }
            }
        } else if (dev->type == 8) {
            if ((ret = pfs_start_driver(dev)) != 0)
                ml_log(0x8000, 1, 2, "%s: pfs_start_driver(): <%s>", progname, strerror(ret));
        } else {
            report_event(16, 7, dev, 0, "ADD_USB_DEV_IGN_%d_BUS_%d_DEV_%d", 2, dev->busno, dev->devno);
            ret = -1;
        }
    } else if (dev->type == 8) {
        if ((ret = pfs_start_driver(dev)) != 0)
            ml_log(0x8000, 1, 2, "%s: pfs_start_driver(): <%s>", progname, strerror(ret));
    } else if (inst->ident.dclass == 8) {
        dev->type = 1;
        if (ml_attr.umass_ignore) {
            report_event(16, 1, dev, 0, "ADD_USB_MSD_IGN_%d_BUS_%d_DEV_%d", 2, dev->busno, dev->devno);
        } else {
            if (hub_start_driver(dev) == 0) {
                if ((ret = umass_start_driver(dev)) != 0)
                    ml_log(0x8000, 1, 2, "%s: umass_start_driver(): <%s>", progname, strerror(ret));
            } else {
                ml_log(0x8000, 1, 4, "Device 0x%x ( %s ) - Vendor 0x%x (%s) not suitable for use", dev->vid,
                       dev->manufacturer ? dev->manufacturer : "", dev->did, dev->product ? dev->product : "");
                report_event(16, 1, dev, 0, "ADD_USB_MSD_IGN_%d_BUS_%d_DEV_%d", 2, dev->busno, dev->devno);
                ret = -1;
            }
        }
    } else {
        ml_log(0x8000, 1, 4, "%s: Unsupported device: vendor <0x%04X> device <0x%04X>\n", progname, dev->vid,
               dev->did);
        report_event(16, 7, dev, 0, "ADD_USB_DEV_IGN_%d_BUS_%d_DEV_%d", 2, dev->busno, dev->devno);
        ret = -1;
    }
    return ret;
}

void restart_ignored_devices(void)
{
    struct ml_dev *dev;
    struct ml_interest *n;
    struct ml_client *c;
    struct usbd_device *device;

    TAILQ_FOREACH(dev, &ml_state.devs, link) {
        if (dev->type == 1 && !(dev->flags & 0x40)) {
            if (usbd_attach(ml_state.conn, (usbd_device_instance_t *)&dev->busno, 0, &device) == 0) {
                if (usbd_detach(device) == 0)
                    ml_log(0x8000, 1, 4, "%s: Reconfiguring device ignored earlier due to MAX device constraint",
                           progname);
                if (ml_attr.umass_free != 0) {
                    if (dev->flags & 0x10)
                        dev->flags ^= 0x10;
                    TAILQ_FOREACH(c, &clients, link) {
                        TAILQ_FOREACH(n, &c->interests, link) {
                            if (n->dev == dev) {
                                if (add_removal_event(n, dev) != 0)
                                    ml_log(0x8000, 1, 2, "%s: add_removal_event failed!", progname);
                                break;
                            }
                        }
                    }
                    ml_attr.umass_ignored--;
                    start_device(dev);
                }
            }
        }
    }
}

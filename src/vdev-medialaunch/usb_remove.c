#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <pthread.h>
#include "vdev-medialaunch.h"

void usb_device_removal(struct usbd_connection *conn, usbd_device_instance_t *inst)
{
    struct ml_dev *dev;
    int rc;
    struct ml_client *c;
    struct ml_interest *n;

    ml_log(0x8000, 5, 4, "%s: Received Removal Callback from USB stack \n", progname);
    if (inst == NULL) {
        ml_log(0x8000, 1, 0, "%s: usb_device_removal(): NULL pointer returned by stack.\n", progname);
        return;
    }
    if (inst->ident.dclass == 9) {
        ml_log(0x8000, 1, 4, "%s: HUB removed, vendor <0x%04X> device <0x%04X>\n", progname, inst->ident.vendor,
               inst->ident.device);
        return;
    }
    ml_log(0x8000, 5, 4, "%s: Removed USB device: Vendor 0x%x - Device 0x%x ", progname, inst->ident.vendor,
           inst->ident.device);
    if ((rc = pthread_mutex_lock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: usb_device_removal():dev_attr_mutex lock failed %d <%s>", progname, rc,
               strerror(rc));
    if ((rc = pthread_mutex_lock(&massctrl_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: usb_device_removal():MassCtrl_mutex lock failed %d <%s>", progname, rc,
               strerror(rc));
    if ((dev = find_device(inst)) != NULL) {
        if (clock_gettime(CLOCK_REALTIME, &dev->inserted) == -1)
            ml_log(0x8000, 1, 4, "%s: clock_gettime() : %s", progname, strerror(errno));
        switch (dev->type) {
        case 1:
            if (remove_device_interests(dev) != 0)
                ml_log(0x8000, 1, 2, "%s: umass_stop_driver() failed! ", progname);
            if (dev->flags & 0x40)
                ml_attr.umass_free++;
            break;
        case 6:
            if (serial_stop_driver(dev) == 0)
                ml_log(0x8000, 5, 4, "%s: Stopped serial driver successfully!", progname);
            break;
        case 3:
            if (usb_net_unmount(dev) == 0)
                ml_log(0x8000, 5, 4, "%s: Unmounted network driver from io-net!", progname);
            break;
        case 8:
            if (pfs_stop_driver(dev) == 0)
                ml_log(0x8000, 5, 4, "%s: PFS driver stopped successfully!", progname);
            break;
        default:
            TAILQ_FOREACH(c, &clients, link) {
                TAILQ_FOREACH(n, &c->interests, link) {
                    if (n->dev == dev) {
                        if ((rc = add_removal_event(n, dev)) != 0)
                            ml_log(0x8000, 1, 2, "%s: add_removal_event failed! : <%s>", progname, strerror(rc));
                    }
                }
            }
            break;
        }
        TAILQ_REMOVE(&ml_state.devs, dev, link);
        free_device(dev);
    } else {
        ml_log(0x8000, 1, 4, "%s: Unable to find the removed device in the current device list\n", progname);
    }
    if (ml_attr.umass_free != 0 && ml_attr.umass_ignored > 0)
        restart_ignored_devices();
    if ((rc = pthread_mutex_unlock(&massctrl_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: usb_device_removal():MassCtrl_mutex unlock failed %d <%s>", progname, rc,
               strerror(rc));
    if ((rc = pthread_mutex_unlock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: usb_device_removal():dev_attr_mutex unlock failed %d <%s>", progname, rc,
               strerror(rc));
    ml_trigger_notify(1, 4, 0);
}

int usb_net_noop(void)
{
    return 0;
}

int net_add_pending(struct ml_dev *dev)
{
    int ret = 0;
    struct ml_pending *p;

    if (ml_attr.net_ready == 0) {
        ret = 1;
        if ((p = calloc(1, sizeof(*p))) == NULL) {
            ml_log(0x8000, 1, 1, "%s: usb_net_mount():calloc():<%s>", progname, strerror(errno));
        } else {
            dev->flags |= 0x20;
            p->dev = dev;
            TAILQ_INSERT_TAIL(&ml_attr.pending, p, link);
            ml_attr.net_pending++;
            ml_log(0x8000, 1, 4, "%s: usb network device configuration pending!", progname);
        }
    }
    return ret;
}

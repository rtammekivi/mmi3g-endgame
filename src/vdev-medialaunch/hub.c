#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include "vdev-medialaunch.h"

int check_existing_hub_device(struct usbd_connection *conn, usbd_device_instance_t *inst)
{
    struct ml_dev *dev;
    struct usbd_device *device;
    int rc = 0;
    struct ml_client *c;
    struct ml_interest *n;

    if (inst != NULL) {
        TAILQ_FOREACH(dev, &ml_state.devs, link) {
            if (dev->type == 2 && inst->ident.vendor == dev->vid && inst->ident.device == dev->did &&
                inst->devno == dev->devno && inst->path == dev->busno)
                return 1;
        }
    } else {
        TAILQ_FOREACH(dev, &ml_state.devs, link) {
            if (dev->type == 2) {
                if (usbd_attach(conn, (usbd_device_instance_t *)&dev->busno, 0, &device) == 0) {
                    if ((rc = usbd_detach(device)) != 0)
                        ml_log(0x8000, 1, 1, "%s: check_existing_hub_device() : usbd_detach() failed %d <%s>", progname,
                               rc, strerror(rc));
                } else {
                    if ((rc = pthread_mutex_lock(&dev_attr_mutex)) != 0)
                        ml_log(0x8000, 1, 1, "%s: check_existing_hub_device():dev_attr_mutex lock failed %d <%s>",
                               progname, rc, strerror(rc));
                    TAILQ_FOREACH(c, &clients, link) {
                        TAILQ_FOREACH(n, &c->interests, link) {
                            if (n->dev == dev) {
                                if ((rc = add_removal_event(n, dev)) != 0)
                                    ml_log(0x8000, 1, 2,
                                           "%s: check_existing_hub_device(): add_removal_event failed! : <%s>",
                                           progname, strerror(rc));
                            }
                        }
                    }
                    TAILQ_REMOVE(&ml_state.devs, dev, link);
                    free_device(dev);
                    if ((rc = pthread_mutex_unlock(&dev_attr_mutex)) != 0)
                        ml_log(0x8000, 1, 1, "%s: check_existing_hub_device():dev_attr_mutex unlock failed %d <%s>",
                               progname, rc, strerror(rc));
                    return 1;
                }
            }
        }
    }
    return 0;
}

int hub_monitor(void)
{
    struct usbd_device *device;
    int devno;
    int path;
    int changed = 0;
    int poll;
    int rc;
    usbd_device_instance_t inst;
    usbd_device_descriptor_t *ddesc;
    struct usbd_connection *conn = NULL;
    struct ml_dev *dev;
    usbd_device_ident_t ident = {USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD,
                                 USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD};
    usbd_connect_parm_t parm = {NULL, USB_VERSION, USBD_VERSION, 0, 0, NULL, 0, &ident, NULL, 60};
    int left;

    if (usbd_connect(&parm, &conn) != 0) {
        ml_log(0x8000, 1, 1, "%s: Ronly connection for HUB detection failed [%s]", strerror(errno));
        rc = errno;
    } else {
        while (!terminate) {
            poll = ml_attr.ctrl.poll;
            left = poll;
            while (left = delay(left), left != 0)
                ;
            for (path = 0; path <= 2; path++) {
                for (devno = 0; devno <= 9; devno++) {
                    memset(&inst, USBD_CONNECT_WILDCARD, sizeof(inst));
                    inst.path = path;
                    inst.devno = devno;
                    device = NULL;
                    if (usbd_attach(conn, &inst, 0, &device) == 0) {
                        if (inst.ident.dclass == 9) {
                            if ((rc = pthread_mutex_lock(&massctrl_mutex)) != 0)
                                ml_log(0x8000, 1, 1, "%s: hub_monitor(): MassCtrl_mutex lock failed %d <%s>", progname,
                                       rc, strerror(rc));
                            if (check_existing_hub_device(NULL, &inst) == 0) {
                                ml_log(0x8000, 5, 4,
                                       "%s: HUB Detected <vid:0x%x> <did:0x%x> <busno:%d> <devno:%d> "
                                       "<upstream_port:%d> <upstream_device:%d>",
                                       progname, inst.ident.vendor, inst.ident.device, inst.path, inst.devno);
                                if ((dev = calloc(1, sizeof(*dev))) == NULL)
                                    ml_log(0x8000, 1, 1, "%s: hub_monitor():calloc():<%s>", progname, strerror(errno));
                                memcpy(&dev->busno, &inst, sizeof(inst));
                                dev->type = 2;
                                TAILQ_INIT(&dev->mounts);
                                if ((ddesc = usbd_device_descriptor(device, NULL)) != NULL) {
                                    get_strings(device, ddesc, dev);
                                    get_topology(conn, &inst, dev);
                                }
                                report_event(16, 2, dev, 0, "ADD_USB_HUB_BUS_%d_DEV_%d", inst.path, inst.devno);
                                TAILQ_INSERT_TAIL(&ml_state.devs, dev, link);
                                changed = 1;
                            }
                            if ((rc = pthread_mutex_unlock(&massctrl_mutex)) != 0)
                                ml_log(0x8000, 1, 1, "%s: hub_monitor() : MassCtrl_mutex unlock failed %d <%s>",
                                       progname, rc, strerror(rc));
                        }
                        if ((rc = usbd_detach(device)) != 0)
                            ml_log(0x8000, 1, 1, "%s: hub_monitor() : usbd_detach() failed %d <%s>", progname, rc,
                                   strerror(rc));
                    }
                }
            }
            if (changed == 0)
                changed = check_existing_hub_device(conn, NULL);
            if (changed != 0) {
                changed = !changed;
                ml_trigger_notify(1, 9, 0);
            }
        }
        usbd_disconnect(conn);
        rc = 0;
    }
    return rc;
}

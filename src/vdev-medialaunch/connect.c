#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <sys/neutrino.h>
#include "vdev-medialaunch.h"

unsigned char ms_os_signature[16] = { 'M', 0, 'S', 0, 'F', 0, 'T', 0, '1', 0, '0', 0, '0', 0, 0, 0 };

usbd_funcs_t usb_funcs = { _USBDI_NFUNCS, usb_device_insertion, usb_device_removal, NULL };

usbd_device_ident_t usb_interest = {
    USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD, USBD_CONNECT_WILDCARD,
};

usbd_connect_parm_t usb_parm = {
    NULL, USB_VERSION, USBD_VERSION, 0, 0, NULL, 0, &usb_interest, &usb_funcs, USBD_CONNECT_WAIT,
};

iofunc_funcs_t ocb_funcs = { _IOFUNC_NFUNCS, (void *)ocb_calloc, (void *)ocb_free };

iofunc_mount_t ml_mount = { 0, 0, 0, 0, &ocb_funcs };

int usb_connect(void)
{
    int rc = 0;
    struct usbd_connection *conn = NULL;

    if ((rc = usbd_connect(&usb_parm, &conn)) != 0) {
        ml_log(0x8000, 1, 0, "%s: - %s", progname, strerror(errno));
    } else {
        ml_state.conn = conn;
        if (ml_attr.ctrl.hub_detect)
            rc = pthread_create(NULL, NULL, (void *(*)(void *))hub_monitor, NULL);
    }
    return rc;
}

void ml_trigger_notify(int trig, int count, int index)
{
    iofunc_notify_event_t *ev;
    iofunc_notify_t *nop;
    int rc;

    if ((rc = pthread_mutex_lock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: trigger_iofunc_notify():dev_attr_mutex lock failed %d <%s>", progname, rc,
               strerror(rc));
    nop = &ml_attr.notify[index];
    for (ev = nop->list; ev != NULL; ev = ev->next) {
        if (ev->event.sigev_notify > 0 && ev->event.sigev_notify <= 4 && ev->event.sigev_code == SI_NOTIFY)
            ev->event.sigev_value.sival_int |= _NOTIFY_COND_INPUT << index;
        if (MsgDeliverEvent(ev->rcvid, &ev->event) == -1)
            ml_log(0x8000, 1, 1, "%s: trigger_iofunc_notify():MsgDeliverEvent() failed %d <%s>", progname, errno,
                   strerror(errno));
        ev->event.sigev_notify = SIGEV_NONE;
    }
    if ((rc = pthread_mutex_unlock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: trigger_iofunc_notify():dev_attr_mutex unlock failed %d <%s>", progname, rc,
               strerror(rc));
}

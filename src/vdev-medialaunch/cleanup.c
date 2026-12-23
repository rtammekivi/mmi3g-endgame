#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <pthread.h>
#include <sys/wait.h>
#include "vdev-medialaunch.h"

resmgr_connect_funcs_t connect_funcs = { 0 };
resmgr_io_funcs_t io_funcs = { 0 };
char *progname = NULL;
struct ml_drvopts *drvopts = NULL;
int terminate = 0;
unsigned serial_delay = 0;

static void free_cdevice_entries(void);
static void free_clients(void);

void cleanup(void)
{
    if (usbd_disconnect(ml_state.conn) == 0)
        ml_log(0x8000, 5, 4, "%s: Disconnected from the USB stack!", progname);
    else
        ml_log(0x8000, 5, 1, "%s: Failed to disconnect from the USB stack!", progname);
    ml_trigger_notify(1, 4, 0);
    terminate = 1;
    free_cdevice_entries();
    if (free_config() != 0)
        ml_log(0x8000, 5, 2, "%s: Failed to free device config list!", progname);
    free_clients();
    if (ml_attr.net_path != NULL) {
        free(ml_attr.net_path);
        ml_attr.net_path = NULL;
    }
    if (ml_attr.usb_path != NULL) {
        free(ml_attr.usb_path);
        ml_attr.usb_path = NULL;
    }
    if (ml_attr.card_path != NULL) {
        free(ml_attr.card_path);
        ml_attr.card_path = NULL;
    }
    if (ml_attr.ctrl.str[2] != NULL) {
        free(ml_attr.ctrl.str[2]);
        ml_attr.ctrl.str[2] = NULL;
    }
    if (ml_attr.ctrl.str[1] != NULL) {
        free(ml_attr.ctrl.str[1]);
        ml_attr.ctrl.str[1] = NULL;
    }
    if (ml_attr.ctrl.str[0] != NULL) {
        free(ml_attr.ctrl.str[0]);
        ml_attr.ctrl.str[0] = NULL;
    }
    if (ml_attr.ctrl.cfgfile != NULL) {
        free(ml_attr.ctrl.cfgfile);
        ml_attr.ctrl.cfgfile = NULL;
    }
    if (ml_state.prefix != NULL) {
        free(ml_state.prefix);
        ml_state.prefix = NULL;
    }
}

static void free_cdevice_entries(void)
{
    struct ml_dev *dev;
    int rc;

    if ((rc = pthread_mutex_lock(&massctrl_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: free_cdevice_entries() : MassCtrl_mutex lock failed %d <%s>", progname, rc,
               strerror(rc));
    TAILQ_FOREACH(dev, &ml_state.devs, link) {
        TAILQ_REMOVE(&ml_state.devs, dev, link);
        if (dev->type == 1 || dev->type == 6) {
            if (dev->type == 1)
                remove_mounts(dev);
            if (dev->pid != 0) {
                if (kill(dev->pid, SIGKILL) != 0)
                    ml_log(0x8000, 5, 4, "%s: Process with PID:%d already dead!", progname, dev->pid);
                if (waitpid(dev->pid, NULL, WEXITED) == -1)
                    ml_log(0x8000, 1, 2, "%s: waitpid error:<%s>", progname, strerror(errno));
            }
        } else if (dev->type == 3) {
            if (usb_net_unmount(dev) == 0)
                ml_log(0x8000, 5, 4, "%s: Unmounted network driver from io-net!", progname);
        }
        free_device(dev);
    }
    if ((rc = pthread_mutex_unlock(&massctrl_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: free_cdevice_entries() : MassCtrl_mutex unlock failed %d <%s>", progname, rc,
               strerror(rc));
}

static void free_clients(void)
{
    struct ml_client *c;

    while ((c = TAILQ_FIRST(&clients)) != NULL)
        ocb_free(c);
}

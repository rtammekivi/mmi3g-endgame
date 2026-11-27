#include "mmeint.h"

struct devattr {
    char pad0[0x78];
    uint64_t ctrlid;
    void *cc;
    char pad84[0xc];
};

struct shutdown_event {
    unsigned type;
    unsigned pad[5];
};

extern unsigned max_controlcontexts;
extern struct devattr *deviceattr;

int ntfy_add_event(uint64_t ntfy, int c, int type, void *data, int size);
int cc_stop(void *cc, int flags, uint64_t a);
void db_cleanup_stop(void);
int mediacopier_disable(void *hdl, int a);
int sync_terminate(void);
void device_detection_stop(void);
int ievent_raise(void *hdl, unsigned *event, int *action);

char shutdownFlag = 0;

int mme_shutdown(void *hdl)
{
    struct shutdown_event ev;
    int action;
    unsigned i;

    shutdownFlag = 1;
    ntfy_add_event(0, 8, 17, NULL, 0);
    for (i = 0; i < max_controlcontexts; i++) {
        if (deviceattr[i].ctrlid != 0)
            cc_stop(deviceattr[i].cc, 32, 0);
    }
    db_cleanup_stop();
    mediacopier_disable(hdl, 0);
    sync_terminate();
    device_detection_stop();
    memset(&ev, 0, sizeof ev);
    ev.type = 2;
    ievent_raise(hdl, &ev.type, &action);
    ntfy_add_event(0, 8, 18, NULL, 0);
    return 1;
}

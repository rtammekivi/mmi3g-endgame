#include "mmeint.h"
#include <fcntl.h>
#include <unistd.h>
#include <devctl.h>
#include <sys/neutrino.h>

struct hbdrv_info {
    int mech;
    int disc;
    char pad[0x104];
};

static const char *disc_status_str(int status)
{
    const char *s;

    s = "<invalid status>";
    switch (status) {
    case 0:
        s = "unknown";
        break;
    case 1:
        s = "initialising";
        break;
    case 2:
        s = "no disc";
        break;
    case 3:
        s = "ejected";
        break;
    case 4:
        s = "loaded";
        break;
    case 5:
        s = "in a slot";
        break;
    case 6:
        s = "eject failure";
        break;
    }
    return s;
}

static const char *mech_status_str(int status)
{
    const char *s;

    s = "<invalid status>";
    switch (status) {
    case 0:
        s = "unknown";
        break;
    case 1:
        s = "initialising";
        break;
    case 2:
        s = "ejecting";
        break;
    case 3:
        s = "loading";
        break;
    case 4:
        s = "changing slot";
        break;
    case 5:
        s = "steady (all stopped)";
        break;
    }
    return s;
}

int hbdrv_wait_for_eject(void)
{
    struct hbdrv_info info;
    int notify;
    uint64_t timeout;
    int done;
    int fd;
    int rc;

    timeout = 2000000000;
    done = 0;
    fd = open64("/srv/hbdrv0", O_RDWR);
    if (fd == -1) {
        mme_log(2, "hbdrv_wait_for_eject", 115, 0, "Could not open %s", "/srv/hbdrv0");
        return -1;
    }
    memset(&info, 0, sizeof info);
    if ((rc = devctl(fd, 0xc10c0506, &info, sizeof info, NULL)) == -1) {
        MME_LOG(2, "hbdrv_wait_for_eject", 123, 0, "Unable to get loader info");
        close(fd);
        return -1;
    }
    MME_VLOG(4, 5, "hbdrv_wait_for_eject", 130, 5, "Initial status: discstatus=%s mechstatus=%s", disc_status_str(info.disc), mech_status_str(info.mech));
    if (info.disc == 2) {
        MME_VLOG(4, 5, "hbdrv_wait_for_eject", 133, 5, "No disc present, ejecting");
        return 1;
    }
    notify = 20;
    rc = devctl(fd, 0xc0040509, &notify, 4, NULL);
    if (rc != 0) {
        MME_LOG(2, "hbdrv_wait_for_eject", 143, 0, "devctl DCMD_HBDRV_CREATE_NOTIFICATION_BUF failed: %s (%d).", strerror(rc), rc);
        close(fd);
        return -1;
    }
    while (!done) {
        memset(&info, 0, sizeof info);
        info.mech = notify;
        TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_REPLY, NULL, &timeout, NULL);
        rc = devctl(fd, 0xc10c0507, &info, sizeof info, NULL);
        if (rc != 0) {
            if (rc == 4) {
                memset(&info, 0, sizeof info);
                if ((rc = devctl(fd, 0xc10c0506, &info, sizeof info, NULL)) == -1) {
                    MME_LOG(2, "hbdrv_wait_for_eject", 168, 0, "Unable to get loader info");
                    continue;
                }
                MME_VLOG(4, 5, "hbdrv_wait_for_eject", 173, 5, "Periodic check discstatus=%s", disc_status_str(info.disc));
                if (info.disc == 2) {
                    MME_VLOG(4, 5, "hbdrv_wait_for_eject", 176, 5, "No disc present, ejecting");
                    done = 1;
                    break;
                }
                continue;
            }
            MME_LOG(2, "hbdrv_wait_for_eject", 185, 0, "devctl DCMD_HBDRV_GETLOADERINFO_QUEUED failed: %s (%d).", strerror(rc), rc);
            if (rc == 5) {
                delay(250);
                continue;
            }
            if (rc == 9) {
                for (;;) {
                    MME_VLOG(4, 5, "hbdrv_wait_for_eject", 193, 5, "Attempting to reopen %s", "/srv/hbdrv0");
                    fd = open64("/srv/hbdrv0", O_RDWR);
                    if (fd != -1) {
                        if ((rc = devctl(fd, 0xc10c0506, &info, sizeof info, NULL)) == -1) {
                            MME_LOG(2, "hbdrv_wait_for_eject", 198, 0, "Unable to get loader info");
                            close(fd);
                            return -1;
                        }
                        if (info.disc == 2) {
                            MME_VLOG(4, 5, "hbdrv_wait_for_eject", 204, 5, "No disc present, ejecting");
                            close(fd);
                            return 1;
                        }
                        notify = 20;
                        rc = devctl(fd, 0xc0040509, &notify, 4, NULL);
                        if (rc != 0) {
                            MME_LOG(2, "hbdrv_wait_for_eject", 215, 0, "devctl DCMD_HBDRV_CREATE_NOTIFICATION_BUF failed: %s (%d).", strerror(rc), rc);
                            close(fd);
                            return -1;
                        }
                        break;
                    }
                    sleep(1);
                }
            }
        }
        MME_VLOG(4, 5, "hbdrv_wait_for_eject", 228, 5, "Got notification discstatus=%s mechstatus=%s", disc_status_str(info.disc), mech_status_str(info.mech));
        if (info.mech == 2) {
            MME_VLOG(4, 5, "hbdrv_wait_for_eject", 231, 5, "Drive is ejecting");
            done = 1;
            break;
        }
    }
    if (fd != -1) {
        devctl(fd, 0x8004050a, &notify, 4, NULL);
        close(fd);
    }
    return done;
}

#include "mmeint.h"

struct devattr {
    char pad0[0x78];
    uint64_t ctrlid;
    void *cc;
    char pad84[0xc];
};

struct cc_status {
    uint64_t fid;
    uint64_t time;
    int state;
    uint64_t duration __attribute__((packed, aligned(4)));
    int speed;
};

struct cc_playinginfo {
    uint64_t fid;
    uint64_t msid;
    char pad[48];
};

struct mme_hdl {
    char pad0[24];
    struct devattr *dev;
};

extern unsigned max_controlcontexts;
extern struct devattr *deviceattr;

int cc_stop(void *cc, int flags, uint64_t msid);
int cc_mediachange(void *cc, int flags, uint64_t msid);
int cc_getstatus(void *cc, int flags, struct cc_status *st);
int cc_getplayinginfo(void *cc, int flags, struct cc_playinginfo *info);
int ntfy_get_event(void *ntfy, void *a, void *b, void *c);

int mme_mediastore_change(uint64_t msid, int oldstate, int newstate)
{
    unsigned i;
    void *cc;

    if (oldstate != newstate) {
        for (i = 0; i < max_controlcontexts; i++) {
            cc = deviceattr[i].cc;
            if (cc != NULL) {
                if (oldstate == 3) {
                    cc_stop(cc, 0, msid);
                    cc_mediachange(cc, 0, msid);
                } else if (newstate == 2) {
                    cc_mediachange(cc, 0, msid);
                }
            }
        }
    }
    return 0;
}

int mme_get_event(void *hdl, void *a, void *b, void *c)
{
    int rc;

    rc = -1;
    if (ntfy_get_event(*(void **)((char *)hdl + 0x1b00), a, b, c) == 1)
        rc = 0;
    return rc;
}

int mme_get_play_status(struct mme_hdl *hdl, struct cc_status *out)
{
    struct cc_status st;

    if (cc_getstatus(hdl->dev->cc, 0, &st) == -1)
        return -1;
    out->fid = st.fid;
    out->time = st.time;
    out->state = st.state;
    out->duration = st.duration;
    out->speed = st.speed;
    return 0;
}

int mme_getfid(struct devattr *dev, uint64_t *fid)
{
    struct cc_playinginfo info;

    if (cc_getplayinginfo(dev->cc, 0, &info) == -1)
        return -1;
    *fid = info.fid;
    return 0;
}

int mme_getmsid(struct devattr *dev, uint64_t *msid)
{
    struct cc_playinginfo info;

    if (cc_getplayinginfo(dev->cc, 0, &info) == -1)
        return -1;
    *msid = info.msid;
    return 0;
}

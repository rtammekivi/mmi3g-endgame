#include "mmeint.h"

struct folder_sync_event {
    uint64_t msid;
    uint64_t folderid;
    int type;
    int status;
    int count;
    int pad;
    uint64_t fid;
};

extern char sync_folder_events_enabled;

int ntfy_add_event(uint64_t ntfy, int c, int type, void *data, int size);

int folder_sync_event_started(uint64_t msid, int type, uint64_t folderid)
{
    struct folder_sync_event ev;

    if (!sync_folder_events_enabled)
        return 0;
    ev.msid = msid;
    ev.type = type;
    ev.folderid = folderid;
    ev.status = 0;
    ev.count = 0;
    ev.fid = 0;
    return ntfy_add_event(0, 2, 46, &ev, sizeof ev);
}

int folder_sync_event_completed(uint64_t msid, int type, uint64_t folderid, int status, int count, uint64_t fid)
{
    struct folder_sync_event ev;

    if (!sync_folder_events_enabled)
        return 0;
    ev.msid = msid;
    ev.type = type;
    ev.folderid = folderid;
    ev.status = status;
    ev.count = count;
    ev.fid = fid;
    return ntfy_add_event(0, 2, 47, &ev, sizeof ev);
}

int folder_sync_event_contents_completed(uint64_t msid, int type, uint64_t folderid, int count)
{
    struct folder_sync_event ev;

    if (!sync_folder_events_enabled)
        return 0;
    ev.msid = msid;
    ev.type = type;
    ev.folderid = folderid;
    ev.status = 0;
    ev.count = count;
    ev.fid = 0;
    return ntfy_add_event(0, 2, 48, &ev, sizeof ev);
}

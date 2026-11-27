#include "mmeint.h"

struct sync_thread {
    char pad[0x1f6a];
    char file[1];
};

#define sync_target_file_get(t) (((struct sync_thread *)(t))->file[0] ? ((struct sync_thread *)(t))->file : NULL)

int mss_fsrecurse_sync_files(struct sync_ctx *c)
{
    char *folder, *file;
    int r;

    if (sync_thread_is_cancelled(c->thread))
        return 0x85;
    folder = sync_target_folder_get(c->thread);
    file = sync_target_file_get(c->thread);
    if (file)
        r = mss_sync_file(c, folder, file);
    else if (folder == 0)
        r = mss_bfs_sync_device_pass1(c);
    else
        r = mss_bfs_sync_folder_pass1(c, folder);
    return r;
}

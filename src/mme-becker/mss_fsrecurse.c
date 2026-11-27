#include "mmeint.h"

int mss_fsrecurse_sync(struct sync_ctx *c, unsigned pass)
{
    switch (pass) {
    case 0:
        return mss_fsrecurse_sync_files(c);
    case 1:
        return mss_fsrecurse_sync_metadata(c);
    case 2:
        return mss_fsrecurse_syncplaylists(c);
    }
    return 6;
}

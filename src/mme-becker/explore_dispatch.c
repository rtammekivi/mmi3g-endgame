#include "explore.h"

int explore(int client, void *db, void *ctp, struct explore_msg *msg, int msglen, void **reply, unsigned replysize)
{
    int rc = -1;

    switch (msg->type) {
    case 0:
        rc = explore_start(client, db, ctp, msg, msglen, *reply);
        break;
    case 1:
        rc = explore_end(db, ctp, msg->session);
        break;
    case 2:
        rc = explore_get_items(db, ctp, msg, *reply);
        break;
    case 3:
        rc = explore_set_pos(db, ctp, msg);
        break;
    case 4:
        rc = explore_get(db, ctp, msg, reply, replysize);
        break;
    default:
        MME_LOG(2, "explore", 994, 0, "Unsupported explore message type received (%d).", msg->type);
        errno = ENOSYS;
        break;
    }
    return rc;
}

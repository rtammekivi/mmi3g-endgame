#include "mmeint.h"
#include <alloca.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/neutrino.h>

struct mme_ctx {
    char pad[0x78];
    uint64_t ccid;
    void *cc;
    int pad84;
    int clients;
};

struct mme_ocb {
    void *attr;
    int ioflag;
    char pad08[0x18 - 0x08];
    struct mme_ctx *ctx;
    char pad1c[0x1b00 - 0x1c];
    void *ntfy;
    char hdl[0];
    int hdl0;
    void *tv_data;
    int hdl8;
    int tv_size;
    void *ms_data;
    int hdl14;
    int ms_size;
};

struct mme_iomsg {
    uint32_t hdr0;
    uint16_t hdr4;
    uint16_t type;
    union {
        int32_t v;
        char c;
        short h;
        uint64_t q;
        char name[1];
        struct {
            int32_t v;
            char name[1];
        } s;
        struct {
            int32_t v;
            int32_t v2;
        } p;
    } arg;
    union {
        uint64_t id;
        short h;
        char name[1];
        struct {
            int32_t flags;
            char path[1];
        } d;
        struct {
            int32_t v;
            int32_t v2;
        } p;
    } x;
    union {
        int32_t v;
        char name[1];
        char *fields[16];
    } y;
};

struct mme_reply {
    int value;
    int pad;
    uint64_t id;
    uint64_t id2;
    uint64_t id3;
};

int cc_play(void *cc, int flags, uint64_t fid);
int cc_stop(void *cc, int flags, uint64_t a);
int cc_setspeed(void *cc, int flags, int speed);
int cc_getspeed(void *cc, int flags, void *reply);
int cc_seektotime(void *cc, int flags, uint64_t time);
int cc_seektitlechapter(void *cc, int flags, uint64_t title, uint64_t chapter);
int cc_next(void *cc, int flags);
int cc_prev(void *cc, int flags);
int cc_setrandom(void *cc, int flags, int mode);
int cc_setrepeat(void *cc, int flags, int mode);
int cc_getrandom(void *cc, int flags, void *reply);
int cc_getrepeat(void *cc, int flags, void *reply);
int cc_button(void *cc, int flags, int type);
int cc_gettrksessioninfo(void *cc, int flags, void *a, void *b, void *c);
int cc_trkview_update(void *cc, int flags);
int cc_setscanmode(void *cc, int flags, uint64_t mode);
int cc_getscanmode(void *cc, int flags, void *mode);
int browse_start(struct mme_ocb *ocb, uint64_t msid);
int browse_end(struct mme_ocb *ocb);
int browse_list(struct mme_ocb *ocb, uint64_t bid);
int browse_back(struct mme_ocb *ocb, uint64_t bid, void *reply);
int sync_set_prioritized_folderid(void *hdl, uint64_t folderid);
int mme_shutdown(void *hdl);
int sync_resync_msid(void *hdl, uint64_t msid, int flags, uint64_t folderid);
int ms_api_delete(void *hdl, int flags);
int cc_setautopause(void *cc, int flags, int value);
int cc_getautopause(void *cc, int flags, char *value);
int cc_bookmarkcreate(void *cc, int flags, const char *name, uint64_t *id);
int cc_bookmarkdelete(void *cc, int flags, uint64_t id, uint64_t fid);
int cc_playbookmark(void *cc, int flags, uint64_t id);
int cc_outputsetpermanent(void *cc, int flags, void *hdl, int zoneid, uint64_t outputid);
int cc_outputattach(void *cc, int flags, uint64_t zoneid, uint64_t outputid);
int cc_outputdetach(void *cc, int flags, uint64_t zoneid, uint64_t outputid);
int cc_setzone(void *cc, int flags, uint64_t zone);
int cc_getzone(void *cc, int flags, void *zone);
int cc_createzone(void *cc, int flags, void *hdl, const char *name, void *zone);
int cc_deletezone(void *cc, int flags, uint64_t zone);
int trk_rm(void *hdl, uint64_t trksessionid);
int cc_settrksession(void *cc, int flags, uint64_t trksessionid);
int mediacopier_enable(void *hdl, int value);
int mediacopier_disable(void *hdl, int value);
int mediacopier_setmode(int mode);
int mediacopier_getmode(void *reply);
int device_detection_start(void);
int sync_terminate(void);
int sync_cancel_all(uint64_t msid);
int sync_suspend_on_ms(uint64_t msid, int wait);
int sync_resume_on_ms(uint64_t msid);
int cc_setoutputattr(void *cc, int flags, uint64_t outputdevid, void *attr);
int cc_getoutputattr(void *cc, int flags, void *hdl, void *reply, uint64_t outputdevid);
int cc_getplayinginfo(void *cc, int flags, void *reply);
int cc_getvideo(void *cc, int flags, void *msg, void *reply);
int cc_setvideo(void *cc, int flags, void *msg);
int cc_getdvdstatus(void *cc, int flags, void *reply);
int cc_gettitlechapter(void *cc, int flags, void *a, void *b, void *c, void *d);
int cc_setnotifyinterval(void *cc, int flags, uint64_t time);
int cc_trksessionsavestate(void *cc, int flags);
int cc_trksessionresumestate(void *cc, int flags);
int cc_trksessionsetmsid(void *cc, int flags, uint64_t msid);
int cc_resumemsid(void *cc, int flags, uint64_t msid);
int ntfy_register(void *ntfy, int cls, int rcvid, void *event);
int char_convert_setup(void *hdl, const char *encoding, int detect);
int sync_directed(void *hdl, uint64_t msid, const char *path, int a, uint64_t b, int flags);
int sync_cancel_dir(int syncid);
int sync_file(void *hdl, uint64_t oldfid, const char *filename, uint64_t msid);
int cc_playfile(void *cc, int flags, uint64_t msid, const char *filename);
int set_debug(int a, int b);
int mediacopier_cleanup_incomplete(void *hdl);
int cc_getaudiostatus(void *cc, int flags, void *reply);
int mmpl_metadata_set(void *hdl, uint64_t fid, char **fields, uint64_t flags);
int cc_play_at(void *cc, int flags, unsigned offset, int a);
int cc_trkview_info(void *cc, int flags, int track, unsigned title, void *reply);
int cc_trkview_metadata(void *cc, int flags, void *hdl, int f, int track, int title, int chapter, const char *type, void *reply);
int metadata_ms_get(void *hdl, int flags, uint64_t msid, const char *file, const char *type, void *reply);
char *explore_msg_type_get(int type);
int explore(struct mme_ocb *ocb, void *hdl, int flags, void *msg, int size, void *replyp, int max);
int trk_getfid(void *hdl, uint64_t trksessionid, void *buf, int64_t start, int *count, int size);
int setup_unblocked(struct mme_ocb *ocb);
int is_unblocked(struct mme_ocb *ocb);
uint64_t plss_create_playlist(void *hdl, const char *name, uint64_t msid, int a);
int plss_delete_playlist(void *hdl, uint64_t plid, int a);
int plss_setstatement_playlist(void *hdl, uint64_t plid, const char *statement, int a);

static int chkstr(resmgr_context_t *ctp, int size, const char *name) __asm__("FUN_081bdb00");
static int io_handle_msg(resmgr_context_t *ctp, void *m, struct mme_ocb *ocb, struct mme_reply **replyp, int *nbytes) __asm__("FUN_081bdba0");

static int chkstr(resmgr_context_t *ctp, int size, const char *name)
{
    if (ctp->info.msglen != ctp->info.srcmsglen || ctp->info.msglen < size) {
        MME_LOG(2, "chkstr", 54, 0, "%s, bad size (%u bytes)", name, ctp->info.msglen);
        errno = 240;
        return -1;
    }
    if (((char *)ctp->msg)[ctp->size - 1] != 0) {
        MME_LOG(2, "chkstr", 61, 0, "%s, string not terminated", name);
        errno = EINVAL;
        return -1;
    }
    return 0;
}

static int io_handle_msg(resmgr_context_t *ctp, void *m, struct mme_ocb *ocb, struct mme_reply **replyp, int *nbytes)
{
    struct mme_iomsg *msg = m;
    char c;
    uint64_t id;
    uint64_t trksid;
    int cnt;
    int off;
    struct mme_reply *reply;
    int rc;
    int flags;
    char **fields;
    char *p;
    char *e;
    unsigned len;
    unsigned size;
    int i;
    int n;
    int k;
    int tlen;
    int max;
    void *buf;
    int total;

    reply = *replyp;
    *nbytes = 0;
    rc = 0;
    flags = ocb->ioflag & 0xa0;
    switch (msg->type) {
    case 1:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 89, 3, "RCV -> MME_IOMSG_TYPE_PLAY: \"fid=%llu\"", msg->x.id);
        rc = cc_play(ocb->ctx->cc, flags, msg->x.id);
        break;
    case 2:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 93, 3, "RCV -> MME_IOMSG_TYPE_STOP");
        rc = cc_stop(ocb->ctx->cc, flags, 0);
        break;
    case 5:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 98, 3, "RCV -> MME_IOMSG_TYPE_SETSPEED: \"Speed=%d\"", msg->arg.v);
        rc = cc_setspeed(ocb->ctx->cc, flags, msg->arg.v);
        break;
    case 6:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 102, 7, "RCV -> MME_IOMSG_TYPE_GETSPEED");
        rc = cc_getspeed(ocb->ctx->cc, flags, reply);
        if (rc != -1)
            *nbytes = 16;
        break;
    case 9:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 111, 3, "RCV -> MME_IOMSG_TYPE_SEEKTOTIME:: \"Time=%llu\"", msg->x.id);
        rc = cc_seektotime(ocb->ctx->cc, flags, msg->x.id);
        break;
    case 73:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 118, 3, "RCV -> MME_IOMSG_TYPE_SEEKTOTIME:: \"Title=%llu, Chapter=%llu\"", msg->arg.q, msg->x.id);
        rc = cc_seektitlechapter(ocb->ctx->cc, flags, msg->arg.q, msg->x.id);
        break;
    case 10:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 124, 3, "RCV -> MME_IOMSG_TYPE_NEXT");
        rc = cc_next(ocb->ctx->cc, flags);
        break;
    case 11:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 128, 3, "RCV -> MME_IOMSG_TYPE_PREV");
        rc = cc_prev(ocb->ctx->cc, flags);
        break;
    case 12:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 133, 3, "RCV -> MME_IOMSG_TYPE_SETRANDOM: \"mode=%d\"", msg->arg.v);
        rc = cc_setrandom(ocb->ctx->cc, flags, msg->arg.v);
        break;
    case 13:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 138, 3, "RCV -> MME_IOMSG_TYPE_SETREPEAT: \"mode=%d\"", msg->arg.v);
        rc = cc_setrepeat(ocb->ctx->cc, flags, msg->arg.v);
        break;
    case 14:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 142, 7, "RCV -> MME_IOMSG_TYPE_GETRANDOM");
        rc = cc_getrandom(ocb->ctx->cc, flags, reply);
        if (rc != -1)
            *nbytes = 16;
        break;
    case 15:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 149, 7, "RCV -> MME_IOMSG_TYPE_GETREPEAT");
        rc = cc_getrepeat(ocb->ctx->cc, flags, reply);
        if (rc != -1)
            *nbytes = 16;
        break;
    case 16:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 156, 7, "RCV -> MME_IOMSG_TYPE_GETCLIENTCOUNT");
        reply->value = ocb->ctx->clients;
        *nbytes = 16;
        break;
    case 17:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 161, 7, "RCV -> MME_IOMSG_TYPE_GETCCID");
        reply->id = ocb->ctx->ccid;
        *nbytes = 16;
        break;
    case 18:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 167, 3, "RCV -> MME_IOMSG_TYPE_BUTTON: \"type=%d\"", msg->arg.v);
        rc = cc_button(ocb->ctx->cc, flags, msg->arg.v);
        break;
    case 20:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 171, 7, "RCV -> MME_IOMSG_TYPE_GETTRKSESSIONINFO");
        rc = cc_gettrksessioninfo(ocb->ctx->cc, flags, reply, &reply->id, &reply->id2);
        *nbytes = 24;
        break;
    case 78:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 182, 3, "RCV -> MME_IOMSG_TYPE_TRKVIEW_UPDATE");
        rc = cc_trkview_update(ocb->ctx->cc, flags);
        break;
    case 21:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 187, 3, "RCV -> MME_IOMSG_TYPE_SETSCANMODE: \"ScanMode=%llu\"", msg->x.id);
        rc = cc_setscanmode(ocb->ctx->cc, flags, msg->x.id);
        break;
    case 22:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 192, 7, "RCV -> MME_IOMSG_TYPE_GETSCANMODE");
        rc = cc_getscanmode(ocb->ctx->cc, flags, &reply->id);
        *nbytes = 16;
        break;
    case 23:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 199, 3, "RCV -> MME_IOMSG_TYPE_BROWSESTART: \"msid=%llu\"", msg->x.id);
        rc = browse_start(ocb, msg->x.id);
        break;
    case 24:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 203, 3, "RCV -> MME_IOMSG_TYPE_BROWSEEND");
        rc = browse_end(ocb);
        break;
    case 25:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 208, 3, "RCV -> MME_IOMSG_TYPE_BROWSEENTER: \"bid=%llu\"", msg->x.id);
        rc = browse_list(ocb, msg->x.id);
        break;
    case 27:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 213, 3, "RCV -> MME_IOMSG_TYPE_BROWSEBACK: \"bid=%llu\"", msg->x.id);
        rc = browse_back(ocb, msg->x.id, &reply->id);
        *nbytes = 16;
        break;
    case 28:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 220, 3, "RCV -> MME_IOMSG_TYPE_SETPRIORITYFOLDER: \"Folder=%llu\"", msg->x.id);
        rc = sync_set_prioritized_folderid(ocb->hdl, msg->x.id);
        break;
    case 29:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 225, 3, "RCV -> MME_IOMSG_TYPE_SHUTDOWN");
        rc = mme_shutdown(ocb->hdl);
        break;
    case 43:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 233, 3, "RCV -> MME_IOMSG_TYPE_SYNCRESYNCMS: \"msid=%llu, folderid=%llu, flags=%x\"", msg->arg.q, msg->x.id, msg->y.v);
        rc = sync_resync_msid(ocb->hdl, msg->arg.q, msg->y.v, msg->x.id);
        break;
    case 94:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 241, 3, "RCV -> MME_IOMSG_TYPE_DELETE_MEDIASTORES: \"flags=%u\"", msg->arg.v);
        rc = ms_api_delete(ocb->hdl, msg->arg.v);
        break;
    case 30:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 246, 3, "RCV -> MME_IOMSG_TYPE_SETAUTOPAUSE: \"value=%d\"", msg->arg.v);
        k = msg->arg.v > 0;
        rc = cc_setautopause(ocb->ctx->cc, flags, k);
        break;
    case 31:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 255, 7, "RCV -> MME_IOMSG_TYPE_GETAUTOPAUSE");
        rc = cc_getautopause(ocb->ctx->cc, flags, &c);
        if (c)
            reply->value = 1;
        else
            reply->value = 0;
        *nbytes = 16;
        break;
    case 62:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 271, 3, "RCV -> MME_IOMSG_TYPE_BOOKMARKCREATE: \"name=%s\"", msg->y.name ? msg->y.name : "NULL");
        rc = cc_bookmarkcreate(ocb->ctx->cc, flags, msg->y.name, &id);
        if (rc == 0) {
            reply->id = id;
            *nbytes = 16;
        }
        break;
    case 63:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 285, 3, "RCV -> MME_IOMSG_TYPE_BOOKMARKDELETE: \"id=%llu fid=%llu\"", msg->x.id, msg->arg.q);
        rc = cc_bookmarkdelete(ocb->ctx->cc, flags, msg->x.id, msg->arg.q);
        break;
    case 64:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 291, 3, "RCV -> MME_IOMSG_TYPE_BOOKMARKPLAY");
        rc = cc_playbookmark(ocb->ctx->cc, flags, msg->x.id);
        break;
    case 65:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 296, 3, "RCV -> MME_IOMSG_TYPE_OUTPUTPERMANENT");
        rc = cc_outputsetpermanent(ocb->ctx->cc, flags, ocb->hdl, msg->arg.v, msg->x.id);
        break;
    case 66:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 304, 3, "RCV -> MME_IOMSG_TYPE_ATTACHOUTPUT: \"zoneid=%d outputid=%llu\"", msg->arg.v, msg->x.id);
        rc = cc_outputattach(ocb->ctx->cc, flags, msg->arg.v, msg->x.id);
        break;
    case 67:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 311, 3, "RCV -> MME_IOMSG_TYPE_DETACHOUTPUT: \"zoneid=%d outputid=%llu\"", msg->arg.v, msg->x.id);
        rc = cc_outputdetach(ocb->ctx->cc, flags, msg->arg.v, msg->x.id);
        break;
    case 68:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 317, 3, "RCV -> MME_IOMSG_TYPE_SETZONE: \"zone=%llu\"", msg->x.id);
        rc = cc_setzone(ocb->ctx->cc, flags, msg->x.id);
        break;
    case 69:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 321, 7, "RCV -> MME_IOMSG_TYPE_GETZONE");
        rc = cc_getzone(ocb->ctx->cc, flags, &reply->id);
        *nbytes = 16;
        break;
    case 70:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 330, 3, "RCV -> MME_IOMSG_TYPE_CREATEZONE: \"name=%s\"", msg->arg.name ? msg->arg.name : "NULL");
        rc = cc_createzone(ocb->ctx->cc, flags, ocb->hdl, msg->arg.name, &reply->id);
        *nbytes = 16;
        break;
    case 71:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 338, 3, "RCV -> MME_IOMSG_TYPE_DELETEZONE: \"zoneid=%llu\"", msg->x.id);
        rc = cc_deletezone(ocb->ctx->cc, flags, msg->x.id);
        break;
    case 32:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 344, 3, "RCV -> MME_IOMSG_TYPE_RMTRKSESSION: \"trksessionid=%llu\"", msg->x.id);
        rc = trk_rm(ocb->hdl, msg->x.id);
        break;
    case 33:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 349, 3, "RCV -> MME_IOMSG_TYPE_SETTRKSESSION: \"trksessionid=%llu\"", msg->x.id);
        rc = cc_settrksession(ocb->ctx->cc, flags, msg->x.id);
        break;
    case 35:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 355, 3, "RCV -> MME_IOMSG_TYPE_COPYENABLE: \"value=%d\"", msg->arg.v);
        rc = mediacopier_enable(ocb->hdl, msg->arg.v);
        break;
    case 36:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 360, 3, "RCV -> MME_IOMSG_TYPE_COPYDISABLE: \"value=%d\"", msg->arg.v);
        rc = mediacopier_disable(ocb->hdl, msg->arg.v);
        break;
    case 38:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 365, 3, "RCV -> MME_IOMSG_TYPE_COPYSETMODE: \"value=%d\"", msg->arg.v);
        rc = mediacopier_setmode(msg->arg.v);
        break;
    case 39:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 369, 7, "RCV -> MME_IOMSG_TYPE_COPYGETMODE");
        rc = mediacopier_getmode(reply);
        *nbytes = 16;
        break;
    case 40:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 375, 3, "RCV -> MME_IOMSG_TYPE_DEVICEDETECTSTART");
        rc = device_detection_start();
        break;
    case 42:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 380, 3, "RCV -> MME_IOMSG_TYPE_SYNCCANCEL: \"msid=%llu\"", msg->x.id);
        if (msg->x.id == 0 && (flags & 0x20))
            rc = sync_terminate();
        else
            rc = sync_cancel_all(msg->x.id);
        break;
    case 87:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 389, 3, "RCV -> MME_IOMSG_TYPE_SYNCSUSPEND: \"msid=%llu, wait=%u\"", msg->x.id, msg->arg.v);
        rc = sync_suspend_on_ms(msg->x.id, msg->arg.c);
        break;
    case 88:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 394, 3, "RCV -> MME_IOMSG_TYPE_SYNCRESUME: \"msid=%llu\"", msg->x.id);
        rc = sync_resume_on_ms(msg->x.id);
        break;
    case 3:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 399, 3, "RCV -> MME_IOMSG_TYPE_SETOUTPUT: \"outputdevid=%llu\"", msg->arg.q);
        rc = cc_setoutputattr(ocb->ctx->cc, flags, msg->arg.q, &msg->x.id);
        break;
    case 4:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 405, 7, "RCV -> MME_IOMSG_TYPE_GETOUTPUT: \"outputdevid=%llu\"", msg->arg.q);
        rc = cc_getoutputattr(ocb->ctx->cc, flags, ocb->hdl, reply, msg->arg.q);
        if (rc != -1)
            *nbytes = 24;
        break;
    case 8:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 412, 7, "RCV -> MME_IOMSG_TYPE_GETPLAYINFO");
        rc = cc_getplayinginfo(ocb->ctx->cc, flags, reply);
        if (rc != -1)
            *nbytes = 64;
        break;
    case 44:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 419, 3, "RCV -> MME_IOMSG_TYPE_VIDEOGET");
        rc = cc_getvideo(ocb->ctx->cc, flags, msg, reply);
        if (rc != -1)
            *nbytes = 104;
        break;
    case 45:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 427, 3, "RCV -> MME_IOMSG_TYPE_VIDEOSET");
        rc = cc_setvideo(ocb->ctx->cc, flags, msg);
        if (rc != -1)
            *nbytes = 104;
        break;
    case 50:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 434, 7, "RCV -> MME_IOMSG_TYPE_DVDGET");
        rc = cc_getdvdstatus(ocb->ctx->cc, flags, reply);
        if (rc != -1)
            *nbytes = 80;
        break;
    case 74:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 442, 7, "RCV -> MME_IOMSG_TYPE_GETTITLECHAPTER");
        rc = cc_gettitlechapter(ocb->ctx->cc, flags, reply, &reply->id, &reply->id2, &reply->id3);
        if (rc != -1)
            *nbytes = 32;
        break;
    case 53:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 457, 3, "RCV -> MME_IOMSG_TYPE_SETTIMENOTIFICATION: \"time=%llu\"", msg->x.id);
        rc = cc_setnotifyinterval(ocb->ctx->cc, flags, msg->x.id);
        break;
    case 54:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 462, 3, "RCV -> MME_IOMSG_TYPE_TRKSESSIONSAVESTATE");
        rc = cc_trksessionsavestate(ocb->ctx->cc, flags);
        break;
    case 55:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 466, 3, "RCV -> MME_IOMSG_TYPE_TRKSESSIONRESUMESTATE");
        rc = cc_trksessionresumestate(ocb->ctx->cc, flags);
        break;
    case 56:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 471, 3, "RCV -> MME_IOMSG_TYPE_TRKSESSIONSETMSID: \"msid=%llu\"", msg->x.id);
        rc = cc_trksessionsetmsid(ocb->ctx->cc, flags, msg->x.id);
        break;
    case 57:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 477, 3, "RCV -> MME_IOMSG_TYPE_RESUMEMSID: \"msid=%llu\"", msg->x.id);
        rc = cc_resumemsid(ocb->ctx->cc, flags, msg->x.id);
        break;
    case 58:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 483, 3, "RCV -> MME_IOMSG_TYPE_REGISTER: \"class=%d\"", msg->arg.v);
        if (msg->arg.p.v2 == 1)
            rc = ntfy_register(ocb->ntfy, msg->arg.v, ctp->rcvid, &msg->x);
        else
            rc = ntfy_register(ocb->ntfy, msg->arg.v, ctp->rcvid, 0);
        break;
    case 95:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 496, 3, "RCV -> MME_IOMSG_TYPE_CHARCONVERT_SETUP: \"default_encoding='%s', allow_detection='%d'\"", msg->arg.s.name, msg->arg.v);
        rc = char_convert_setup(ocb->hdl, msg->arg.s.name, msg->arg.v);
        break;
    case 59:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 505, 3, "RCV -> MME_IOMSG_TYPE_SYNCDIRSYNC: \"msid=%llu path=%s flags=%x\"", msg->arg.q, msg->x.d.path ? msg->x.d.path : "NULL", msg->x.d.flags);
        rc = sync_directed(ocb->hdl, msg->arg.q, msg->x.d.path, 0, 0, msg->x.d.flags);
        if (rc != -1) {
            reply->value = rc;
            *nbytes = 4;
            rc = 0;
        }
        break;
    case 60:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 517, 3, "RCV -> MME_IOMSG_TYPE_SYNCDIRCANCEL: \"syncid=%d\"", msg->arg.v);
        rc = sync_cancel_dir(msg->arg.v);
        break;
    case 61:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 526, 3, "RCV -> MME_IOMSG_TYPE_SYNCFILE: \"oldfid=%llu msid=%llu, filename=%s\"", msg->arg.q, msg->x.id, msg->y.name ? msg->y.name : "NULL");
        rc = sync_file(ocb->hdl, msg->arg.q, msg->y.name, msg->x.id);
        if (rc != -1) {
            reply->value = rc;
            *nbytes = 4;
            rc = 0;
        }
        break;
    case 85:
        if (ctp->info.srcmsglen - 16U > 4000) {
            rc = -1;
            errno = EINVAL;
            MME_LOG(2, "io_handle_msg", 541, 0, "play file filename is too long");
            break;
        }
        if (msg->x.name[ctp->info.srcmsglen - 17] != 0) {
            rc = -1;
            errno = EINVAL;
            MME_LOG(2, "io_handle_msg", 547, 0, "play file filename is not null terminated");
            break;
        }
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 554, 3, "RCV -> MME_IOMSG_TYPE_PLAY_FILE: \"msid=%llu, filename=%s\"", msg->arg.q, msg->x.name ? msg->x.name : "NULL");
        rc = cc_playfile(ocb->ctx->cc, flags, msg->arg.q, msg->x.name);
        break;
    case 72:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 558, 3, "RCV -> MME_IOMSG_TYPE_DEBUG");
        set_debug(msg->arg.h, msg->x.h);
        break;
    case 79:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 563, 3, "RCV -> MME_IOMSG_TYPE_MEDIACOPIER_CLEANUP");
        rc = mediacopier_cleanup_incomplete(ocb->hdl);
        break;
    case 75:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 567, 7, "RCV -> MME_IOMSG_TYPE_AUDIOSTATUS");
        rc = cc_getaudiostatus(ocb->ctx->cc, flags, reply);
        if (rc != -1)
            *nbytes = 64;
        break;
    case 76:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 577, 3, "RCV -> MME_IOMSG_TYPE_METADATASET: \"fid=%llu flags=%llu\"", msg->arg.q, msg->x.id);
        fields = msg->y.fields;
        p = (char *)msg + 112;
        len = ctp->info.msglen;
        size = ctp->msg_max_size;
        if (len == ctp->info.srcmsglen && len <= size && len > 111) {
            len -= 112;
            for (i = 0; i < 16; i++) {
                if (fields[i]) {
                    fields[i] = p;
                    e = memchr(p, 0, len);
                    if (!e) {
                        MME_LOG(2, "io_handle_msg", 599, 0, "METADATASET: non NULL string found");
                        errno = EINVAL;
                        rc = -1;
                        break;
                    }
                    k = e - p + 1;
                    len -= k;
                    p += k;
                }
            }
            if (rc == 0) {
                if (len == 0) {
                    rc = mmpl_metadata_set(ocb->hdl, msg->arg.q, fields, msg->x.id);
                } else {
                    MME_LOG(2, "io_handle_msg", 620, 0, "METADATASET: size mismatch, %u bytes left", len);
                    errno = EINVAL;
                    rc = -1;
                }
            }
        } else {
            if (verbose > 0)
                MME_LOG(5, "io_handle_msg", 627, 1, "METADATASET: length %u bigger than %u", len, size);
            errno = E2BIG;
            rc = -1;
        }
        break;
    case 77:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 635, 3, "RCV -> MME_IOMSG_TYPE_PLAY_AT: \"offset=%llu\"", msg->x.id);
        rc = cc_play_at(ocb->ctx->cc, flags, msg->x.id, msg->arg.v);
        break;
    case 80:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 642, 7, "RCV -> MME_IOMSG_TYPE_TRKVIEW_INFO:: \"Track=%d, Title=%llu\"", msg->arg.v, msg->x.id);
        rc = cc_trkview_info(ocb->ctx->cc, flags, msg->arg.v, msg->x.id, reply);
        *nbytes = 56;
        break;
    case 81:
        rc = chkstr(ctp, 24, "TRKVIEW_METADATA");
        if (rc)
            break;
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 660, 7, "RCV -> MME_IOMSG_TYPE_TRKVIEW_METADATA:: \"Flags=%u, Track=%u, Title=%u, Chapter=%u, Type=%s\"", msg->arg.p.v, msg->arg.p.v2, msg->x.p.v, msg->x.p.v2, msg->y.name);
        rc = cc_trkview_metadata(ocb->ctx->cc, flags, ocb->hdl, msg->arg.p.v, msg->arg.p.v2, msg->x.p.v, msg->x.p.v2, msg->y.name, reply);
        *nbytes = 4;
        break;
    case 82:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 672, 7, "RCV -> MME_IOMSG_TYPE_TRKVIEW_METADATA_FETCH");
        *replyp = ocb->tv_data;
        *nbytes = ocb->tv_size;
        break;
    case 83:
        rc = chkstr(ctp, 24, "MS_METADATA");
        if (rc)
            break;
        if (strlen(msg->y.name) + 1 == ctp->size - 24) {
            MME_LOG(2, "io_handle_msg", 688, 0, "strlen %d, ctp %d, sizeof %d", strlen(msg->y.name), ctp->size, 24);
            MME_LOG(2, "io_handle_msg", 689, 0, "MS_METADATA types string not terminated");
            errno = EINVAL;
            rc = -1;
            break;
        }
        tlen = strlen(msg->y.name) + 1;
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 701, 7, "RCV -> MME_IOMSG_TYPE_MS_METADATA:: \"flags=%u, msid=%llu, file=%s, Type=%s\"", msg->x.p.v, msg->arg.q, msg->y.name, &msg->y.name[tlen]);
        rc = metadata_ms_get(ocb->hdl, msg->x.p.v, msg->arg.q, msg->y.name, &msg->y.name[tlen], reply);
        *nbytes = 4;
        break;
    case 84:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 711, 7, "RCV -> MME_IOMSG_TYPE_MS_METADATA_FETCH");
        *replyp = ocb->ms_data;
        *nbytes = ocb->ms_size;
        break;
    case 86:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 718, 3, "RCV -> MME_IOMSG_TYPE_EXPLORE: \"type=%s\"", explore_msg_type_get(msg->arg.v));
        rc = explore(ocb, ocb->hdl, flags, msg, ctp->info.srcmsglen, replyp, ctp->info.dstmsglen);
        if (rc != -1) {
            *nbytes = rc;
            rc = 0;
        }
        break;
    case 89:
        if (verbose > 6)
            MME_LOG(5, "io_handle_msg", 733, 7, "RCV -> MME_IOMSG_TYPE_TRKVIEW_READ: \"ntracks=%u,size=%u\"", msg->y.v, msg->x.p.v);
        if (msg->x.p.v == 8) {
            rc = cc_gettrksessioninfo(ocb->ctx->cc, flags, &trksid, 0, 0);
            if (rc != 0 || trksid == 0) {
                MME_LOG(2, "io_handle_msg", 739, 0, "Couldn't get trksessionid rc=%d, trksessionid=%llu", rc, trksid);
                if (trksid == 0)
                    errno = ENOENT;
                rc = -1;
                break;
            }
            max = msg->y.v;
            if (max > 500)
                max = 500;
            buf = alloca(max * msg->x.p.v);
            if (!buf)
                break;
        } else {
            MME_LOG(2, "io_handle_msg", 755, 0, "Bad size %u", msg->x.p.v);
            errno = EINVAL;
            break;
        }
        for (off = 0, total = msg->y.v; off < total;) {
            n = total - off;
            if (n > max)
                n = max;
            cnt = n;
            rc = trk_getfid(ocb->hdl, trksid, buf, msg->x.p.v2 + off, &cnt, 4);
            if (rc == -1)
                break;
            MsgWrite(ctp->rcvid, buf, cnt * msg->x.p.v, off * msg->x.p.v + 4);
            rc = 0;
            off += cnt;
            if (cnt < n)
                break;
        }
        MsgWrite(ctp->rcvid, &off, 4, 0);
        *nbytes = 0;
        break;
    case 90:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 787, 3, "RCV -> MME_IOMSG_TYPE_TRKVIEW_WRITEDB");
        rc = cc_trkview_flush(ocb->ctx->cc, flags);
        break;
    case 91:
        rc = chkstr(ctp, 24, "PLAYLISTCREATE");
        if (rc)
            break;
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 797, 3, "RCV -> MME_IOMSG_TYPE_PLAYLISTCREATE: \"msid=%llu, name=%s\"", msg->x.id, msg->y.name);
        reply->id = plss_create_playlist(ocb->hdl, msg->y.name, msg->x.id, 2);
        if (reply->id == 0)
            rc = -1;
        else
            *nbytes = 16;
        break;
    case 92:
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 813, 3, "RCV -> MME_IOMSG_TYPE_PLAYLISTDELETE: \"plid=%llu\"", msg->arg.q);
        rc = plss_delete_playlist(ocb->hdl, msg->arg.q, 2);
        break;
    case 93:
        rc = chkstr(ctp, 24, "PLAYLISTSETSTATEMENT");
        if (rc)
            break;
        if (verbose > 2)
            MME_LOG(5, "io_handle_msg", 824, 3, "RCV -> MME_IOMSG_TYPE_PLAYLISTSETSTATEMENT: \"plid=%llu, statement=%s\"", msg->arg.q, msg->y.name);
        rc = plss_setstatement_playlist(ocb->hdl, msg->arg.q, msg->y.name, 2);
        break;
    case 0:
    case 7:
    case 19:
    case 26:
    case 34:
    case 37:
    case 41:
    case 46:
    case 47:
    case 48:
    case 49:
    case 51:
    case 52:
        errno = ENOSYS;
        rc = -1;
        break;
    }
    if (verbose > 6)
        MME_LOG(5, "io_handle_msg", 848, 7, "END: return=%d", rc);
    return rc;
}

int io_msg(resmgr_context_t *ctp, io_msg_t *msg, struct mme_ocb *ocb)
{
    char buf[224];
    struct _msg_info info;
    struct mme_reply *reply;
    int nbytes;
    int rc;

    rc = 0;
    nbytes = 0;
    reply = (struct mme_reply *)buf;
    if (msg->i.mgrid != 19)
        return ENOSYS;
    if (setup_unblocked(ocb) == 1) {
        if (MsgInfo(ctp->rcvid, &info) != -1 && (info.flags & _NTO_MI_UNBLOCK_REQ))
            MsgError(ctp->rcvid, EINTR);
        return _RESMGR_NOREPLY;
    }
    memset(buf, 0, sizeof(buf));
    rc = io_handle_msg(ctp, msg, ocb, &reply, &nbytes);
    if (is_unblocked(ocb) == 1)
        return _RESMGR_NOREPLY;
    if (rc == -1)
        return errno;
    if (nbytes < 0) {
        MME_LOG(1, "io_msg", 884, 0, "Invalid replysize of %d.", nbytes);
        return EINVAL;
    }
    if (nbytes > 0)
        MsgWrite(ctp->rcvid, reply, nbytes, 0);
    return 0;
}

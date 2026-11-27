#include "mmeint.h"

#define Q(o) (*(uint64_t *)(d + (o)))
#define L(o) (*(unsigned *)(d + (o)))
#define W(o) (*(unsigned short *)(d + (o)))
#define S(o) ((char *)(d + (o)))

const char *mme_ms_state_str(int state);
const char *sync_error_str(int err) __asm__("FUN_0819a760");
void ntfy_log_event(int type, void *data) __asm__("FUN_0819a8e0");

const char *sync_error_str(int err)
{
    const char *s;

    s = "unknown sync error string";
    switch (err) {
    case 0:
        s = "none";
        break;
    case 1:
        s = "media is busy";
        break;
    case 2:
        s = "read";
        break;
    case 3:
        s = "network";
        break;
    case 4:
        s = "unsupported media";
        break;
    case 5:
        s = "user cancelled";
        break;
    case 6:
        s = "not specified";
        break;
    case 7:
        s = "library limit reached";
        break;
    case 8:
        s = "folder limit reached";
        break;
    }
    return s;
}

void ntfy_log_event(int type, void *data)
{
    char *d;

    d = data;
    switch (type) {
    case 0:
    case 1:
        break;
    case 2:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 450, 3, "MME_EVENT_TRACKCHANGE(actual=%llu,req=%llu)", Q(0), Q(8));
        break;
    case 3:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 453, 3, "MME_EVENT_PLAYLIST");
        break;
    case 4:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 459, 3, "MME_EVENT_PLAYSTATE(playstate=%d,speed=%d)", L(0), L(4));
        break;
    case 5:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 463, 3, "MME_EVENT_FINISHED(trksessionid: %llu)", Q(0));
        break;
    case 45:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 467, 3, "MME_EVENT_FINISHED_WITH_ERROR(trksessionid: %llu)", Q(0));
        break;
    case 25:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 473, 3, "MME_EVENT_MEDIACOPIER_STARTFID(cqid: %llu; srcfid: %llu; dstfid: %llu)", Q(16), Q(0), Q(8));
        break;
    case 6:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 479, 3, "MME_EVENT_MEDIACOPIER_COPYFID(cqid: %llu; srcfid: %llu; dstfid: %llu)", Q(16), Q(0), Q(8));
        break;
    case 26:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 485, 3, "MME_EVENT_MEDIACOPIER_SKIPFID(cqid: %llu; srcfid: %llu; dstfid: %llu)", Q(16), Q(0), Q(8));
        break;
    case 27:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 489, 3, "MME_EVENT_MEDIACOPIER_COMPLETE");
        break;
    case 28:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 493, 3, "MME_EVENT_MEDIACOPIER_DISABLED");
        break;
    case 15:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 502, 3, "MME_EVENT_MS_UPDATE(Flags %u; Op ID: %u; Mediastore %llu; files %llu; folders %llu.)", L(28), L(24), Q(0), Q(8), Q(16));
        break;
    case 7:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 505, 3, "MME_EVENT_USERMSG");
        break;
    case 8:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 508, 3, "MME_EVENT_OUTPUTATTRCHANGE");
        break;
    case 9:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 512, 3, "MME_EVENT_REPEATCHANGE(%d)", L(0));
        break;
    case 10:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 516, 3, "MME_EVENT_RANDOMCHANGE(%d)", L(0));
        break;
    case 11:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 520, 3, "MME_EVENT_SCANMODECHANGE(%lld)", Q(0));
        break;
    case 12:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 523, 3, "MME_EVENT_BROWSEUPDATE");
        break;
    case 29:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 528, 3, "MME_EVENT_SYNCABORTED(media store %llu, operation ID %u)", Q(0), L(8));
        break;
    case 34:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 533, 3, "MME_EVENT_MS_SYNC_PENDING(media store %llu, operation ID %u)", Q(0), L(8));
        break;
    case 31:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 538, 3, "MME_EVENT_MS_SYNC_STARTED(media store %llu, operation ID %u)", Q(0), L(8));
        break;
    case 13:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 543, 3, "MME_EVENT_MS_1PASSCOMPLETE(media store %llu, operation ID %u)", Q(0), L(8));
        break;
    case 32:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 548, 3, "MME_EVENT_MS_2PASSCOMPLETE(media store %llu, operation ID %u)", Q(0), L(8));
        break;
    case 33:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 553, 3, "MME_EVENT_MS_3PASSCOMPLETE(media store %llu, operation ID %u)", Q(0), L(8));
        break;
    case 14:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 558, 3, "MME_EVENT_MS_SYNCCOMPLETE(media store %llu, operation ID %u)", Q(0), L(8));
        break;
    case 16:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 561, 3, "MME_EVENT_BROWSECOMPLETE");
        break;
    case 20:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 565, 3, "MME_EVENT_AUTOPAUSECHANGED(%lld)", Q(0));
        break;
    case 21:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 568, 3, "MME_EVENT_PLAYAUTOPAUSED");
        break;
    case 19:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 573, 3, "MME_EVENT_MS_SYNCFIRSTFID(%llu on mediastore %llu)", Q(0), Q(8));
        break;
    case 22:
        switch (L(0)) {
        case 18:
        case 19:
            if (verbose > 2)
                MME_LOG(5, "ntfy_log_event", 584, 3, "MME_EVENT_PLAY_ERROR(type: %d; command: %d; button: %d; fid %lld)", L(0), L(8), L(12), Q(16));
            break;
        default:
            if (verbose > 2)
                MME_LOG(5, "ntfy_log_event", 589, 3, "MME_EVENT_PLAY_ERROR(type: %d; fid/trksessionid: %lld)", L(0), Q(8));
            break;
        }
        break;
    case 50:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 597, 3, "MME_EVENT_PLAY_WARNING(warning %3u; flags %08X)", L(0), L(4));
        break;
    case 23:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 605, 3, "MME_EVENT_SYNC_ERROR(%s; msid: %lld; opid: %u; param: %u)", sync_error_str(L(0)), Q(8), L(16), L(20));
        break;
    case 24:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 611, 3, "MME_EVENT_COPY_ERROR(type: %d; cqid: %lld; data: %llu)", L(0), Q(8), Q(16));
        break;
    case 30:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 615, 3, "MME_EVENT_SYNC_SKIPPED(%lld)", Q(0));
        break;
    case 37:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 619, 3, "MME_EVENT_TRKSESSION(%lld)", Q(0));
        break;
    case 36:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 627, 3, "MME_EVENT_VIDEO_STATUS(width %u, height %u, aspect ratio %u x %u)", L(0), L(4), W(8), W(10));
        break;
    case 35:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 636, 3, "MME_EVENT_DVD_STATUS(reason %#x, domain %u, title %u, chapter %u, chap. start time %llu)", L(80), L(12), L(16), L(20), Q(24));
        break;
    case 17:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 639, 3, "MME_EVENT_SHUTDOWN");
        break;
    case 18:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 642, 3, "MME_EVENT_SHUTDOWN_COMPLETED");
        break;
    case 38:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 646, 3, "MME_EVENT_NEWOUTPUT(%lld)", Q(0));
        break;
    case 39:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 650, 3, "MME_EVENT_OUTPUTREMOVED(%lld)", Q(0));
        break;
    case 43:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 655, 3, "MME_EVENT_TRKSESSIONVIEW_COMPLETE(%lld)", Q(0));
        break;
    case 42:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 660, 3, "MME_EVENT_TRKSESSIONVIEW_UPDATE(%lld)", Q(0));
        break;
    case 44:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 665, 3, "MME_EVENT_TRKSESSIONVIEW_INVALID(%lld)", Q(0));
        break;
    case 40:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 674, 3, "MME_EVENT_MS_STATECHANGE(Media store %llu; %s->%s; device type %u, storage type %u)", Q(0), mme_ms_state_str(L(8)), mme_ms_state_str(L(12)), W(16), W(18));
        break;
    case 41:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 678, 3, "MME_EVENT_NOWPLAYING_METADATA()");
        break;
    case 46:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 685, 3, "MS_SYNC_FOLDER_STARTED(Media store %llu; folder %llu, pass %u)", Q(0), Q(8), L(16));
        break;
    case 47:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 694, 3, "MS_SYNC_FOLDER_COMPLETE(Media store %llu; folder %llu, pass %u, files %u, folders %u)", Q(0), Q(8), L(16), L(20), L(24));
        break;
    case 48:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 702, 3, "MS_SYNC_FOLDER_CONTENTS_COMPLETE(Media store %llu; folder %llu, pass %u, folders %u)", Q(0), Q(8), L(16), L(24));
        break;
    case 49:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 709, 3, "METADATA_LICENSING(Media store %llu; fid %llu; licensing '%s')", Q(0), Q(8), S(16));
        break;
    case 51:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 712, 3, "MS_DETECTION_ENABLED");
        break;
    case 52:
        if (verbose > 2)
            MME_LOG(5, "ntfy_log_event", 715, 3, "MS_DETECTION_DISABLED");
        break;
    }
}

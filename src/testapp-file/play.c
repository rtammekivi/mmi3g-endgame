#include "iomedia.h"

#ifdef __USAGE
%C [options] URL...

Options:

  -t type  Graph type
  -f name  Graph instance name
  -o path  Output device
  -b       Use non-blocking iom_read_events() and signals
  -s speed Playback speed (1000 = normal)
  -n time  Time between notifications, in ms (default=1000)
#endif

static void handler(int signo)
{
}

static void iomerror(int gfd, const char *msg)
{
    iom_error_info_t info;

    if (errno != EIO)
        perror(msg);
    else if (iom_get_error_info(gfd, &info) != 0)
        fprintf(stderr, "%s: EIO but iom_get_error_info() failed (%d)\n", msg, errno);
    else
        fprintf(stderr, "%s: iom_errno=0x%X value_type=%u value=%llu\n", msg, info.iom_errno, info.value_type,
                info.value);
}

int main(int argc, char *argv[])
{
    char *type = "trackplayer";
    char *name = "playtest";
    char *output = "/dev/snd/pcmPreferredp";
    int block = 1;
    unsigned notify = 1000;
    int speed = 1000;
    unsigned char volume[4] = { 100, 50, 50, 0 };
    char events[108];
    struct sigevent ev;
    iom_status_t status;
    iom_time_t time;
    iom_event_t *e;
    uint64_t *trkid;
    char *url;
    int c, gfd, outid, idx, nleft, n;

    while ((c = getopt(argc, argv, "l:s:t:f:n:o:b")) != -1) {
        switch (c) {
        case 't':
            type = optarg;
            break;
        case 'f':
            name = optarg;
            break;
        case 'o':
            output = optarg;
            break;
        case 'b':
            block = 0;
            signal(SIGUSR1, handler);
            break;
        case 's':
            speed = strtol(optarg, NULL, 10);
            break;
        case 'n':
            notify = strtoul(optarg, NULL, 10);
            break;
        case 'l':
            volume[0] = strtoul(optarg, NULL, 10);
            break;
        case '?':
            return 1;
        }
    }
    if ((gfd = iom_create_graph(type, name, 0)) < 0) {
        perror("iom_create_graph");
        return 1;
    }
    if (iom_set_play_speed(gfd, speed) < 0)
        iomerror(gfd, "iom_set_play_speed");
    if (iom_set_time_notification(gfd, notify) < 0)
        iomerror(gfd, "iom_set_time_notification");
    if ((outid = iom_attach_output_to_graph(gfd, output)) < 0) {
        iomerror(gfd, "iom_attach_output_to_graph");
        goto done;
    }
    idx = optind;
    nleft = argc - idx;
    if (iom_set_volume(gfd, outid, volume) < 0)
        iomerror(gfd, "iom_set_volume");
    if (nleft == 0) {
        puts("No files to play");
        goto done;
    }
    url = argv[idx];
    printf("Enqueuing URL '%s' (%u)\n", url, idx);
    if (iom_attach_input(gfd, argv[idx], idx) < 0) {
        iomerror(gfd, "iom_attach_input");
        goto done;
    }
    if (iom_play(gfd) < 0) {
        iomerror(gfd, "iom_play");
        goto done;
    }
    do {
        if (block) {
            puts("Waiting for some events");
            n = iom_read_events(gfd, events, sizeof events, NULL);
        } else {
            ev.sigev_notify = SIGEV_SIGNAL;
            ev.sigev_signo = SIGUSR1;
            puts("Checking for events");
            while ((n = iom_read_events(gfd, events, sizeof events, &ev)) == 0) {
                puts("No events, armed a signal");
                pause();
                puts("Got a signal, retrying the read");
            }
        }
        if (n < 0) {
            perror("iom_read_events");
            goto done;
        }
        e = (iom_event_t *)events;
        if (e->size > sizeof events) {
            fputs("Buffer too small\n", stderr);
            goto done;
        }
        printf("Got %u bytes of events:\n", n);
        do {
            trkid = &e->u.trkid;
            printf("  Event %d (%d bytes): ", e->type, e->size);
            switch (e->type) {
            case IOM_EVENT_INPUT_EOF:
                if (++idx == argc) {
                    printf("INPUT_EOF (%llu), this was the last URL\n", *trkid);
                } else {
                    url = argv[idx];
                    printf("INPUT_EOF (%llu), enqueuing URL '%s' (%u)\n", *trkid, url, idx);
                    if (iom_detach_input(gfd) < 0)
                        iomerror(gfd, "iom_detach_input");
                    if (iom_attach_input(gfd, url, idx) < 0)
                        iomerror(gfd, "iom_attach_input");
                }
                break;
            case IOM_EVENT_FINISHED:
                nleft--;
                printf("FINISHED (%llu), %d left to do\n", *trkid, nleft);
                if (nleft != 0 && iom_play(gfd) < 0)
                    iomerror(gfd, "iom_play");
                break;
            case IOM_EVENT_TRACK:
                nleft--;
                printf("TRACK, %d left to do\n", nleft);
                break;
            case IOM_EVENT_ERROR:
                printf("ERROR!!!\n");
                break;
            case IOM_EVENT_STATUS:
                status = e->u.status;
                printf("STATUS; trk=%llu, state=%u, speed=%d\n", status.trkid, status.state, status.speed);
                break;
            case IOM_EVENT_TIME:
                if (e->size == 8 + sizeof time) {
                    time = e->u.time;
                } else if (iom_get_time(gfd, &time) < 0) {
                    printf("TIME; iom_get_time failed(%d)\n", errno);
                    break;
                }
                printf("TIME; trk=%llu, cur=%lld, total=%llu\n", time.trkid, time.cur, time.total);
                break;
            default:
                printf("OTHER (%d)\n", e->type);
                break;
            }
            n -= (e->size + 7) & ~7;
            e = (iom_event_t *)((char *)e + ((e->size + 7) & ~7));
        } while (n > 7);
        puts("Done processing latest batch of events");
    } while (nleft != 0);
done:
    puts("Done, destroying the graph");
    iom_destroy_graph(gfd);
    return 1;
}

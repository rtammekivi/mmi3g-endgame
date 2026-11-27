#include "iomedia.h"

#ifdef __USAGE
%C [options] URL...

Options:

  -t type   Graph type
  -f name   Graph instance name
  -o path   Output device
  -b        Use non-blocking iom_read_events() and signals
  -s speed  Ripping speed (1000 = 1X playback)
  -n time   Time between notifications, in ms (default=1000)
  -m format Format to encode to (aac = AAC, wav = WAV, none = straight copy)
  -r rate   Bit rate for the encode, in bits/sec (default = 64000 bps)
  -p prio   Priority at which to run the encoding thread
  -w speed  Maximum write speed in bytes per second
#endif

static void handler(int signo)
{
}

int main(int argc, char *argv[])
{
    char *type = "trackcopier";
    char *name = "riptest";
    char *output = NULL;
    char *format = NULL;
    int c, gfd, block = 1, idx, nleft, n, i, nstrings;
    int speed = 0;
    unsigned notify = 1000;
    int rate = 0;
    int prio = 0;
    int wspeed = 0;
    char events[108];
    struct sigevent ev;
    iom_status_t status;
    iom_time_t time;
    iom_event_t *e;
    iom_status_t *s;
    iom_track_info_t *info;
    iom_track_metadata_t *md;
    uint64_t *trkid;
    char *url;

    while ((c = getopt(argc, argv, "s:t:f:n:o:b:m:r:p:w:")) != -1) {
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
        case 'm':
            format = optarg;
            break;
        case 'r':
            rate = strtol(optarg, NULL, 10);
            break;
        case 'p':
            prio = strtol(optarg, NULL, 10);
            break;
        case 'w':
            wspeed = strtol(optarg, NULL, 10);
            break;
        case '?':
            return 1;
        }
    }
    if (output == NULL) {
        fprintf(stderr, "Output file specification required.");
        exit(0);
    }
    if (rate != 0)
        printf("Encoding at %d bps.\n", rate);
    if ((gfd = iom_create_graph(type, name, 0)) < 0) {
        perror("iom_create_graph");
        return 1;
    }
    if (iom_set_time_notification(gfd, notify) < 0)
        perror("iom_set_time_notification");
    if (iom_set_output_file(gfd, output, format) < 0) {
        perror("iom_set_output_file");
        goto done;
    }
    idx = optind;
    nleft = argc - idx;
    if (nleft == 0) {
        puts("No files to play");
        goto done;
    }
    url = argv[idx];
    printf("Enqueuing URL '%s' (%u)\n", url, idx);
    if (iom_attach_input(gfd, argv[idx], idx) < 0) {
        perror("iom_attach_input");
        goto done;
    }
    if (rate != 0 && iom_set_resource(gfd, "EncodingBitrate", &rate, sizeof rate) != 0)
        fprintf(stderr, "This graph does not support specifying the encoding bitrate.\n");
    if (wspeed != 0 && iom_set_resource(gfd, "GraphMaxWriteSpeed", &wspeed, sizeof wspeed) != 0)
        fprintf(stderr, "This graph does not support specifying the maximum write speed.\n");
    if (speed != 0 && iom_set_resource(gfd, "GraphMaxRipSpeed", &speed, sizeof speed) != 0)
        fprintf(stderr, "This graph does not support specifying the maximum ripping speed.\n");
    if (iom_play(gfd) < 0) {
        perror("iom_play");
        goto done;
    }
    if (prio != 0 && iom_set_resource(gfd, "GraphBasePrio", &prio, sizeof prio) != 0)
        fprintf(stderr, "This graph does not support specifying the thread priority.\n");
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
                        perror("iom_detach_input");
                    if (iom_attach_input(gfd, url, idx) < 0)
                        perror("iom_attach_input");
                }
                break;
            case IOM_EVENT_ERROR:
                printf("ERROR (%llu), exiting\n", *trkid);
                nleft = 0;
                break;
            case IOM_EVENT_FINISHED:
                nleft--;
                printf("FINISHED (%llu), %d left to do\n", *trkid, nleft);
                if (nleft != 0 && iom_play(gfd) < 0)
                    perror("iom_play");
                break;
            case IOM_EVENT_TRACK:
                nleft--;
                printf("TRACK, %d left to do\n", nleft);
                break;
            case IOM_EVENT_STATUS:
                if ((s = &e->u.status) != NULL) {
                    status = *s;
                    printf("STATUS; trk=%llu, state=%u, speed=%d\n", status.trkid, status.state, status.speed);
                }
                break;
            case IOM_EVENT_TIME:
                if (iom_get_time(gfd, &time) < 0) {
                    printf("TIME; iom_get_time failed(%d)\n", errno);
                    break;
                }
                printf("TIME; trk=%llu, cur=%llu, total=%llu\n", time.trkid, time.cur, time.total);
                break;
            case IOM_EVENT_TRACK_INFO:
                if ((info = iom_get_track_info(gfd, NULL, NULL)) != NULL) {
                    printf("Track id %llu, ", info->trkid);
                    if (info->format == NULL) {
                        printf("no audio info");
                    } else {
                        printf("audio info: codec='%s', bitrate=%u, %dch %uHz", info->format->codec,
                               info->format->bitrate, info->format->channels, info->format->rate);
                    }
                    if (info->metadata == NULL) {
                        puts(", no metadata");
                    } else {
                        md = info->metadata;
                        nstrings = 0;
                        printf("\n  Have metadata, release date = %04u-%02u-%02u:\n", md->year, md->month, md->day);
                        for (i = 0; i < IOM_TRACK_NSTRINGS; i++) {
                            if (md->strings[i] != NULL) {
                                printf("  [%d] -> '%s'\n", i, md->strings[i]);
                                nstrings++;
                            }
                        }
                        if (nstrings == 0)
                            puts("All strings are empty though");
                    }
                    iom_free_track_info(info);
                }
                break;
            default:
                printf("OTHER (%d)\n", e->type);
                break;
            }
            n -= (e->size + 7) & ~7;
            e = (iom_event_t *)((char *)e + ((e->size + 7) & ~7));
        } while (n >= sizeof e->size + sizeof e->type);
        puts("Done processing latest batch of events");
    } while (nleft != 0);
done:
    puts("Done, destroying the graph");
    iom_destroy_graph(gfd);
    return 1;
}

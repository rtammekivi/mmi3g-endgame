#include "cmdline.h"
#include "iomedia.h"

typedef struct {
    uint8_t vol;
    uint8_t bal;
    uint8_t spare;
    uint8_t mute;
} volume_t;

typedef struct {
    uint32_t flags;
    uint32_t width;
    uint32_t height;
    char spare[56];
} video_info_t;

typedef struct {
    uint32_t fade;
    int32_t gap;
    uint64_t scan;
} transition_t;

typedef struct {
    uint32_t ntitles;
    uint32_t spare[3];
} device_info_t;

typedef struct {
    uint32_t spare;
    uint8_t total;
    int8_t current;
    uint8_t reserved[2];
} angle_info_t;

typedef struct {
    uint32_t spare;
    char total;
    char current;
    char reserved[50];
} audio_info_t;

typedef struct {
    uint32_t spare;
    uint8_t total;
    int8_t current;
    uint8_t reserved[98];
} subtitle_info_t;

static int AttachInput(int gfd, struct arg *a, const char *prefix)
{
    evlog("%s Calling iom_attach_input( \"%s\", %lld )\n", prefix, a[1].str, a[2].num);
    return iom_attach_input(gfd, a[1].str, a[2].num);
}

static int DetachInput(int gfd, struct arg *a, const char *prefix)
{
    evlog("%s Calling iom_detach_input()\n", prefix);
    return iom_detach_input(gfd);
}

static int Play(int gfd, struct arg *a, const char *prefix)
{
    evlog("%s Calling iom_play()\n", prefix);
    return iom_play(gfd);
}

static int Stop(int gfd, struct arg *a, const char *prefix)
{
    evlog("%s Calling iom_stop()\n", prefix);
    return iom_stop(gfd);
}

static int SendCommand(int gfd, struct arg *a, const char *prefix)
{
    static const struct button {
        int value;
        const char *name;
    } buttons[] = {
        { 0x00, "NEXT" },
        { 0x01, "PREV" },
        { 0x02, "TOP" },
        { 0x03, "CURSOR_LEFT" },
        { 0x04, "CURSOR_RIGHT" },
        { 0x05, "CURSOR_UP" },
        { 0x06, "CURSOR_DOWN" },
        { 0x07, "ENTER" },
        { 0x08, "RETURN" },
        { 0x09, "GOUP" },
        { 0x0a, "MENU_TITLE" },
        { 0x0b, "MENU_ROOT" },
        { 0x0c, "MENU_AUDIO" },
        { 0x0d, "MENU_ANGLE" },
        { 0x0e, "MENU_SUBTITLE" },
        { 0x0f, "MENU_PTT" },
        { 0x10, "REPEAT_AB_OFF" },
        { 0x11, "REPEAT_AB_POINT_A" },
        { 0x12, "REPEAT_AB_POINT_B" },
        { 0x13, "REPEAT_OFF" },
        { 0x14, "REPEAT_CHAPTER" },
        { 0x15, "REPEAT_TITLE" },
        { 0x16, "REPEAT_DISC" },
        { 0x17, "RESUME" },
        { 0x18, "FRAME_ADVANCE" },
        { 0x19, "FRAME_REVERSE" },
        { 0x1a, "PAUSE" },
        { 0x1b, "PLAY" },
        { 0x1c, "STOP" },
        { 0x1d, "0" },
        { 0x1e, "1" },
        { 0x1f, "2" },
        { 0x20, "3" },
        { 0x21, "4" },
        { 0x22, "5" },
        { 0x23, "6" },
        { 0x24, "7" },
        { 0x25, "8" },
        { 0x80, "99" },
    };
    static const char prfx[] = "MM_BUTTON_";
    const struct button *b = buttons;
    const char *name = a[1].str;
    const char *s;
    char *end;
    long value;

    if (strcmp(name, "?") == 0) {
        do
            printf("%5d %s\n", b->value, b->name);
        while (++b != buttons + sizeof buttons / sizeof buttons[0]);
        return 0;
    }
    value = strtol(name, &end, 10);
    if (*end == '\0') {
        for (;;) {
            if (value == b->value) {
                name = b->name;
                break;
            }
            if (++b == buttons + sizeof buttons / sizeof buttons[0]) {
                name = "unknown";
                break;
            }
        }
    } else {
        s = name;
        if (strncasecmp(name, prfx, sizeof prfx - 1) == 0)
            s += sizeof prfx - 1;
        while (strcasecmp(b->name, s) != 0) {
            if (++b == buttons + sizeof buttons / sizeof buttons[0]) {
                printf("'%s' is not a valid button name.\nUse a numeric value or type '%s ?' for list of button names.\n",
                       name, a[0].str);
                return -1;
            }
        }
        name = b->name;
        value = b->value;
    }
    printf("%s Calling iom_send_command( %ld (%s) )\n", prefix, value, name);
    return iom_send_command(gfd, value);
}

static int SetPlaySpeed(int gfd, struct arg *a, const char *prefix)
{
    evlog("%s Calling iom_set_play_speed( %lld )\n", prefix, a[1].num);
    return iom_set_play_speed(gfd, a[1].num);
}

static int JumpFrames(int gfd, struct arg *a, const char *prefix)
{
    printf("Calling iom_jump_frames( %lld )\n", a[1].num);
    return iom_jump_frames(gfd, a[1].num);
}

static int SetVolume(int gfd, struct arg *a, const char *prefix)
{
    volume_t vol = { a[2].num, a[3].num, a[4].num };

    evlog("%s Calling iom_set_volume( output=%lld, vol=%lld, bal=%lld, mute=%lld )\n", prefix, a[1].num, a[2].num,
          a[3].num, a[4].num);
    return iom_set_volume(gfd, a[1].num, &vol);
}

static int GetVolume(int gfd, struct arg *a, const char *prefix)
{
    volume_t vol;
    int ret;

    evlog("%s Calling iom_get_volume( %lld )\n", prefix, a[1].num);
    if ((ret = iom_get_volume(gfd, a[1].num, &vol)) == 0)
        printf("iom_get_volume( %lld ) returned vol=%d bal=%d mute=%d\n", a[1].num, vol.vol, vol.bal, vol.mute);
    return ret;
}

static int GetVideoInfo(int gfd, struct arg *a, const char *prefix)
{
    video_info_t info;
    int ret;

    evlog("%s Calling iom_get_video_info()\n", prefix);
    if ((ret = iom_get_video_info(gfd, &info)) == 0)
        printf("iom_get_video_info() returned w=%u h=%u....\n", info.width, info.height);
    return ret;
}

static int GraphCapabilities(int gfd, struct arg *a, const char *prefix)
{
    int ret;

    evlog("%s Calling iom_graph_capabilities( set=0x%X, unset=0x%X )\n", prefix, a[1].num, a[2].num);
    if ((ret = iom_graph_capabilities(gfd, a[1].num, a[2].num)) >= 0) {
        static const struct cap {
            const char *name;
            unsigned bit;
        } caps[] = {
            { "PLAYBACK", 0x0001 },
            { "METADATA", 0x0002 },
        };
        const struct cap *c = caps;

        printf("... caps = 0x%X:", ret);
        do {
            printf(" %s(%d)%s", c->name, c->bit, ret & c->bit ? "on" : "off");
            ret &= ~c->bit;
        } while (++c != caps + sizeof caps / sizeof caps[0]);
        if (ret != 0) {
            printf(" unknown=%d", ret);
            ret = 0;
        }
        putchar('\n');
    }
    return ret;
}

static int AttachOutputToGraph(int gfd, struct arg *a, const char *prefix)
{
    int ret;

    evlog("%s Calling iom_attach_output_to_graph( \"%s\" )\n", prefix, a[1].str);
    if ((ret = iom_attach_output_to_graph(gfd, a[1].str)) >= 0) {
        printf("... ID = %d\n", ret);
        ret = 0;
    }
    return ret;
}

static int DetachOutputFromGraph(int gfd, struct arg *a, const char *prefix)
{
    evlog("%s Calling iom_detach_output_from_graph( %lld )\n", prefix, a[1].num);
    return iom_detach_output_from_graph(gfd, a[1].num);
}

static int SetOutputFile(int gfd, struct arg *a, const char *prefix)
{
    char *options = a[2].str;

    char c = *options;

    if (c == '\0' || ((c == '"' || c == '\'') && options[1] == c && options[2] == '\0')) {
        evlog("%s Calling iom_set_output_file( \"%s\", NULL )\n", prefix, a[1].str);
        options = NULL;
    } else {
        evlog("%s Calling iom_set_output_file( \"%s\", \"%s\" )\n", prefix, a[1].str, options);
    }
    return iom_set_output_file(gfd, a[1].str, options);
}

static int SetMetadata(int gfd, struct arg *a, const char *prefix)
{
    iom_metadata_t md;
    int i;

    memset(&md, 0, sizeof md);
    for (i = 0; i < 6; i++)
        md.strings[i] = a[i + 1].str;
    evlog("%s Calling iom_set_metadata( \"%s\", \"%s\", \"%s\", \"%s\", \"%s\", \"%s\" )\n", prefix, a[1].str, a[2].str,
          a[3].str, a[4].str, a[5].str, a[6].str);
    return iom_set_metadata(gfd, &md);
}

static int GetTime(int gfd, struct arg *a, const char *prefix)
{
    iom_time_t time;
    int ret;

    evlog("%s Calling iom_get_time()\n", prefix);
    if ((ret = iom_get_time(gfd, &time)) == 0)
        printf("... track=%llu, pos=%lld/%llu, prefetch=%lu/%lu\n", time.trkid, time.cur, time.total,
               time.prefetch_cur, time.prefetch_total);
    return ret;
}

static int SeekTime(int gfd, struct arg *a, const char *prefix)
{
    evlog("%s Calling iom_seek_time( %llu, %llu )\n", prefix, a[1].num, a[2].num);
    return iom_seek_time(gfd, a[1].num, a[2].num);
}

static int SeekTitle(int gfd, struct arg *a, const char *prefix)
{
    evlog("%s Calling iom_seek_title( %lld, %lld )\n", prefix, a[1].num, a[2].num);
    return iom_seek_title(gfd, (uint16_t)a[1].num, a[2].num);
}

static int SeekChapter(int gfd, struct arg *a, const char *prefix)
{
    evlog("%s Calling iom_seek_chapter( %lld, %lld, %lld )\n", prefix, a[1].num, a[2].num, a[3].num);
    return iom_seek_chapter(gfd, (uint16_t)a[1].num, (uint16_t)a[2].num, a[3].num);
}

static int GetChapterTime(int gfd, struct arg *a, const char *prefix)
{
    iom_time_t time;
    iom_chapter_pos_t chapter;
    int ret;

    evlog("%s Calling iom_get_chapter_time()\n", prefix);
    if ((ret = iom_get_chapter_time(gfd, &time, &chapter)) == 0)
        printf("... chapter %u.%u (%llums @ %llums), pos %llu/%llu\n", chapter.title, chapter.chapter, chapter.length,
               chapter.start, time.cur, time.total);
    return ret;
}

static int GetStatus(int gfd, struct arg *a, const char *prefix)
{
    iom_status_t status;
    int ret;

    evlog("%s Calling iom_get_status()\n", prefix);
    if ((ret = iom_get_status(gfd, &status)) == 0)
        printf("... track %llu, state=%d, speed=%d\n", status.trkid, status.state, status.speed);
    return ret;
}

static int GetDeviceInfo(int gfd, struct arg *a, const char *prefix)
{
    device_info_t info;
    int ret;

    evlog("%s Calling iom_get_device_info()\n", prefix);
    if ((ret = iom_get_device_info(gfd, &info)) == 0)
        printf("... has %d titles\n", info.ntitles);
    return ret;
}

static int GetErrorInfo(int gfd, struct arg *a, const char *prefix)
{
    iom_error_info_t info;
    int ret;

    evlog("%s Calling iom_get_error_info()\n", prefix);
    if ((ret = iom_get_error_info(gfd, &info)) == 0)
        printf("... iom_errno=%u value_type=%u value=%llu\n", info.iom_errno, info.value_type, info.value);
    return ret;
}

static int GetTitleInfo(int gfd, struct arg *a, const char *prefix)
{
    iom_title_info_t info;
    int ret;

    evlog("%s Calling iom_get_title_info(title=%lld)\n", prefix, a[1].num);
    if ((ret = iom_get_title_info(gfd, a[1].num, &info)) == 0)
        printf("... has %d chapters, %llu seconds\n", (int)info.trkid, info.length / 1000);
    return ret;
}

static int GetTrackInfo(int gfd, struct arg *a, const char *prefix)
{
    iom_track_info_t *info;
    iom_track_metadata_t *md;
    const char *url = a[1].str;
    int i, n;

    evlog("%s Calling iom_get_track_info(%s)\n", prefix, url != NULL ? url : "NULL");
    if ((info = iom_get_track_info(gfd, url, NULL)) == NULL)
        return -1;
    printf("Track id %llu", info->trkid);
    if (info->format == NULL)
        printf(", no audio");
    else
        printf(", audio ('%s', %ubps, %dch %uHz)", info->format->codec, info->format->bitrate, info->format->channels,
               info->format->rate);
    if (info->video == NULL)
        printf(", no video");
    else
        printf(", video ('%s', %uHz %ux%u)", info->video->codec, info->video->rate, info->video->width,
               info->video->height);
    if (info->metadata == NULL) {
        puts(", no metadata");
    } else {
        md = info->metadata;
        n = 0;
        printf("\n  Have metadata, release date = %04u-%02u-%02u:\n", md->year, md->month, md->day);
        for (i = 0; i < IOM_TRACK_NSTRINGS; i++) {
            if (md->strings[i] != NULL) {
                printf("  [%d] -> '%s'\n", i, md->strings[i]);
                n++;
            }
        }
        if (n == 0)
            puts("All strings are empty though");
    }
    iom_free_track_info(info);
    return 0;
}

static int GetChapterInfo(int gfd, struct arg *a, const char *prefix)
{
    iom_chapter_info_t info;
    int ret;

    evlog("%s Calling iom_get_chapter_info(title=%lld, chapter=%lld)\n", prefix, a[1].num, a[2].num);
    if ((ret = iom_get_chapter_info(gfd, a[1].num, a[2].num, &info)) == 0)
        printf("... goes from %llu seconds to %llu seconds\n", info.start / 1000, info.length / 1000);
    return ret;
}

static int SetTransition(int gfd, struct arg *a, const char *prefix)
{
    transition_t tr = { a[1].num, a[2].num, a[3].num };

    evlog("%s Calling iom_set_transition( fade=%u, gap=%d, scan=%llu )\n", prefix, tr.fade, tr.gap, tr.scan);
    return iom_set_transition(gfd, &tr);
}

static int GetTransition(int gfd, struct arg *a, const char *prefix)
{
    transition_t tr;
    int ret;

    evlog("%s Calling iom_get_transition()\n", prefix);
    if ((ret = iom_get_transition(gfd, &tr)) == 0)
        printf("... fade=%u, gap=%d, scan=%llu\n", tr.fade, tr.gap, tr.scan);
    return ret;
}

static int SetTimeNotification(int gfd, struct arg *a, const char *prefix)
{
    evlog("%s Calling iom_set_time_notification( %lld )\n", prefix, a[1].num);
    return iom_set_time_notification(gfd, a[1].num);
}

static int SetInputDevice(int gfd, struct arg *a, const char *prefix)
{
    evlog("%s Calling iom_set_input_device( \"%s\" )\n", prefix, a[1].str);
    return iom_set_input_device(gfd, a[1].str);
}

static int SetDevice(int gfd, struct arg *a, const char *prefix)
{
    evlog("%s Calling iom_set_device( \"%s\" )\n", prefix, a[1].str);
    return iom_set_device(gfd, a[1].str);
}

static int SetResource(int gfd, struct arg *a, const char *prefix)
{
    const char *name = a[1].str;
    const char *format = a[2].str;
    char *value = a[3].str;
    char *end;
    union {
        char i8;
        short i16;
        long i32;
        long long i64;
    } u;
    long long num;
    void *data;
    size_t size;

    if (value != NULL) {
        data = NULL;
        switch (*format) {
        case 's':
            data = value;
            size = strlen(data);
            break;
        case 'z':
            data = value;
            size = strlen(data) + 1;
            break;
        case 'i':
            num = strtoll(value, &end, 0);
            size = atoi(format + 1);
            data = &u;
            switch (size) {
            case 8:
                num = u.i8 = num;
                break;
            case 16:
                num = u.i16 = num;
                break;
            case 32:
                num = u.i32 = num;
                break;
            case 64:
                u.i64 = num;
                break;
            default:
                data = NULL;
                break;
            }
            size /= 8;
            break;
        }
        if (data != NULL) {
            if (data == &u)
                printf("%s Calling iom_set_resource( \"%s\", %lld, %u )\n", prefix, name, num, size);
            else
                printf("%s Calling iom_set_resource( \"%s\", \"%s\", %u )\n", prefix, name, value, size);
            return iom_set_resource(gfd, a[1].str, data, size);
        }
    }
    printf("Usage: %s name format value,\nformat must be one of: i8 i16 i32 i64 (for integers),\nz (string including the "
           "null character), s (string without a null character)\n",
           a[0].str);
    return *format == '?' ? 0 : -1;
}

static int GetResource(int gfd, struct arg *a, const char *prefix)
{
    union {
        unsigned char b[120];
        signed char i8;
        short i16;
        long i32;
        long long i64;
    } u;
    int n;
    unsigned i;

    evlog("%s Calling iom_get_resource( \"%s\" )...\n", prefix, a[1].str);
    if ((n = iom_get_resource(gfd, a[1].str, &u, sizeof u)) >= 0) {
        for (i = 0; i < n && i < sizeof u; i++) {
            unsigned char c = u.b[i];

            if (c < ' ' || c > '~')
                break;
        }
        if (i + 1 == n && u.b[i] == '\0') {
            printf(" ... it's \"%s\"", u.b);
        } else {
            printf(" ... it's %d bytes", n);
            if (n != 0) {
                putchar(':');
                if (n > sizeof u)
                    n = sizeof u;
                for (i = 0; i < n; i++)
                    printf(" %02X", u.b[i]);
            }
        }
        switch (n) {
        case 1:
            printf(" = %d", u.i8);
            break;
        case 2:
            printf(" = %d", u.i16);
            break;
        case 4:
            printf(" = %ld", u.i32);
            break;
        case 8:
            printf(" = %lld", u.i64);
            break;
        }
        putchar('\n');
        n = 0;
    }
    return n;
}

static int GetAngleInfo(int gfd, struct arg *a, const char *prefix)
{
    angle_info_t info;
    int ret;

    evlog("%s Calling iom_get_angle_info()\n", prefix);
    if ((ret = iom_get_angle_info(gfd, &info)) == 0)
        printf("... current %d, total %d\n", info.current, info.total);
    return ret;
}

static int GetAudioInfo(int gfd, struct arg *a, const char *prefix)
{
    audio_info_t info;
    int ret;

    evlog("%s Calling iom_get_audio_info( %lld )\n", prefix, a[1].num);
    if ((ret = iom_get_audio_info(gfd, a[1].num, &info)) == 0)
        printf("... current %d, total %d\n", info.current, info.total);
    return ret;
}

static int GetSubtitleInfo(int gfd, struct arg *a, const char *prefix)
{
    subtitle_info_t info;
    int ret;

    evlog("%s Calling iom_get_subtitle_info( %lld )\n", prefix, a[1].num);
    if ((ret = iom_get_subtitle_info(gfd, a[1].num, &info)) == 0)
        printf("... current %d, total %d\n", info.current, info.total);
    return ret;
}

static int SetAngle(int gfd, struct arg *a, const char *prefix)
{
    evlog("%s Calling iom_set_angle( %lld, %lld )\n", prefix, a[1].num, a[2].num);
    return iom_set_angle(gfd, a[1].num, a[2].num);
}

static int SetAudio(int gfd, struct arg *a, const char *prefix)
{
    evlog("%s Calling iom_set_audio( %lld, %lld )\n", prefix, a[1].num, a[2].num);
    return iom_set_audio(gfd, a[1].num, a[2].num);
}

static int SetSubtitle(int gfd, struct arg *a, const char *prefix)
{
    evlog("%s Calling iom_set_subtitle( %lld, %lld )\n", prefix, a[1].num, a[2].num);
    return iom_set_subtitle(gfd, a[1].num, a[2].num);
}

static int GetTimeShiftingExtents(int gfd, struct arg *a, const char *prefix)
{
    uint64_t start, end;
    int ret;

    evlog("%s Calling iom_get_time_shifting_extents( )\n", prefix);
    if ((ret = iom_get_time_shifting_extents(gfd, &start, &end)) == 0)
        printf("... ealiest=%llu, lateset=%llu\n", start, end);
    return ret;
}

static int GetBufferingStatus(int gfd, struct arg *a, const char *prefix)
{
    unsigned status;
    int ret;

    evlog("%s Calling iom_get_buffering_status( )\n", prefix);
    if ((ret = iom_get_buffering_status(gfd, &status)) == 0)
        printf("... status=%u\n", status);
    return ret;
}

const struct cmd api_cmds[] = {
    { "AttachInput", "su", AttachInput, NULL, CMD_API },
    { "AttachOutputToGraph", "s", AttachOutputToGraph, NULL, CMD_API },
    { "DetachInput", NULL, DetachInput, NULL, CMD_API },
    { "DetachOutputFromGraph", "u", DetachOutputFromGraph, NULL, CMD_API },
    { "GetAngleInfo", NULL, GetAngleInfo, NULL, CMD_API },
    { "GetAudioInfo", "u", GetAudioInfo, NULL, CMD_API },
    { "GetChapterInfo", "uu", GetChapterInfo, NULL, CMD_API },
    { "GetChapterTime", NULL, GetChapterTime, NULL, CMD_API },
    { "GetDeviceInfo", NULL, GetDeviceInfo, NULL, CMD_API },
    { "GetErrorInfo", NULL, GetErrorInfo, NULL, CMD_API },
    { "GetResource", "s", GetResource, NULL, CMD_API },
    { "GetStatus", NULL, GetStatus, NULL, CMD_API },
    { "GetSubtitleInfo", "u", GetSubtitleInfo, NULL, CMD_API },
    { "GetTime", NULL, GetTime, NULL, CMD_API },
    { "GetTitleInfo", "u", GetTitleInfo, NULL, CMD_API },
    { "GetTrackInfo", "*", GetTrackInfo, NULL, CMD_API },
    { "GetTransition", NULL, GetTransition, NULL, CMD_API },
    { "GetVolume", "u", GetVolume, NULL, CMD_API },
    { "GetVideoInfo", "", GetVideoInfo, NULL, CMD_API },
    { "GraphCapabilities", "uu", GraphCapabilities, NULL, CMD_API },
    { "JumpFrames", "i", JumpFrames, NULL, CMD_API },
    { "Play", NULL, Play, NULL, CMD_API },
    { "SeekChapter", "uuu", SeekChapter, NULL, CMD_API },
    { "SeekTime", "uu", SeekTime, NULL, CMD_API },
    { "SeekTitle", "uu", SeekTitle, NULL, CMD_API },
    { "SendCommand", "s", SendCommand, NULL, CMD_API },
    { "SetAngle", "uu", SetAngle, NULL, CMD_API },
    { "SetAudio", "uu", SetAudio, NULL, CMD_API },
    { "SetDevice", "s", SetDevice, NULL, CMD_API },
    { "SetInputDevice", "s", SetInputDevice, NULL, CMD_API },
    { "SetMetadata", "ssssss", SetMetadata, NULL, CMD_API },
    { "SetOutputFile", "ss", SetOutputFile, NULL, CMD_API },
    { "SetPlaySpeed", "i", SetPlaySpeed, NULL, CMD_API },
    { "SetResource", "ss*", SetResource, NULL, CMD_API },
    { "SetSubtitle", "uu", SetSubtitle, NULL, CMD_API },
    { "SetTimeNotification", "u", SetTimeNotification, NULL, CMD_API },
    { "SetTransition", "uiu", SetTransition, NULL, CMD_API },
    { "SetVolume", "uuuu", SetVolume, NULL, CMD_API },
    { "Stop", NULL, Stop, NULL, CMD_API },
    { "GetTimeShiftingExtents", NULL, GetTimeShiftingExtents, NULL, CMD_API },
    { "GetBufferingStatus", NULL, GetBufferingStatus, NULL, CMD_API },
    { NULL },
};

#ifndef IOMEDIA_H
#define IOMEDIA_H

#include "qnx.h"

#define IOM_OPEN_EXISTING 0x0001
#define IOM_OPEN_NOGRAPHCHECK 0x0002
#define IOM_OPEN_WRONLY 0x0004

#define DCMD_IOM_CHECK_GRAPH 0xc0040f00
#define DCMD_IOM_ATTACH_INPUT 0x80040f01
#define DCMD_IOM_DETACH_INPUT 0x00000f02
#define DCMD_IOM_SET_RESOURCE 0x80080f03
#define DCMD_IOM_GET_RESOURCE 0xc0080f04
#define DCMD_IOM_CTRLMSG 0xc0080f05
#define DCMD_IOM_PLAY 0x00000f06
#define DCMD_IOM_STOP 0x00000f07
#define DCMD_IOM_GET_TIME 0x40200f08
#define DCMD_IOM_GET_STATUS 0x40180f09
#define DCMD_IOM_SEND_COMMAND 0x80040f0a
#define DCMD_IOM_SET_PLAY_SPEED 0x80040f0b
#define DCMD_IOM_SET_TIME_NOTIFICATION 0x80040f0c
#define DCMD_IOM_GET_TIME_NOTIFICATION 0x40040f0d
#define DCMD_IOM_SEEK_TIME 0x80100f0e
#define DCMD_IOM_SET_TRANSITION 0x80100f0f
#define DCMD_IOM_GET_TRANSITION 0x40100f10
#define DCMD_IOM_GET_ERROR_INFO 0x40100f11
#define DCMD_IOM_GET_TRACK_INFO 0xc0300f12
#define DCMD_IOM_GET_TIME_SHIFTING_EXTENTS 0x40100f13
#define DCMD_IOM_GET_BUFFERING_STATUS 0x40040f14
#define DCMD_IOM_GRAPH_CAPABILITIES 0x80080f15
#define DCMD_IOM_ATTACH_OUTPUT 0x80040f20
#define DCMD_IOM_DETACH_OUTPUT 0x80040f21
#define DCMD_IOM_SET_VOLUME 0x80080f22
#define DCMD_IOM_GET_VOLUME 0xc0080f23
#define DCMD_IOM_SET_OUTPUT_FILE 0x80080f40
#define DCMD_IOM_SET_METADATA 0x800a0f41
#define DCMD_IOM_SET_DEVICE 0x80040f60
#define DCMD_IOM_GET_DEVICE_INFO 0x40100f61
#define DCMD_IOM_GET_TITLE_INFO 0xc0180f62
#define DCMD_IOM_GET_CHAPTER_INFO 0xc0200f63
#define DCMD_IOM_SEEK_TITLE 0x80100f64
#define DCMD_IOM_SEEK_CHAPTER 0x80100f65
#define DCMD_IOM_GET_CHAPTER_TIME 0x40380f66
#define DCMD_IOM_SAVE_STATE 0x40040f67
#define DCMD_IOM_RESTORE_STATE 0x80040f68
#define DCMD_IOM_GET_ANGLE_INFO 0x40080f80
#define DCMD_IOM_GET_AUDIO_INFO 0xc0380f81
#define DCMD_IOM_GET_SUBTITLE_INFO 0x40680f82
#define DCMD_IOM_SET_ANGLE 0x80080f83
#define DCMD_IOM_SET_AUDIO 0x80080f84
#define DCMD_IOM_SET_SUBTITLE 0x80080f85
#define DCMD_IOM_GET_DVD_STATUS 0x40500f86
#define DCMD_IOM_JUMP_FRAMES 0x80040fa0
#define DCMD_IOM_GET_VIDEO_STATUS 0x400c0fa1
#define DCMD_IOM_SET_VIDEO_PROPERTIES 0x80340fa2
#define DCMD_IOM_GET_VIDEO_INFO 0x40440fa3
#define DCMD_IOM_SET_INPUT_DEVICE 0x80040fc0

#define IOM_EVENT_INPUT_EOF 1
#define IOM_EVENT_TIME 2
#define IOM_EVENT_TRACK 3
#define IOM_EVENT_STATUS 4
#define IOM_EVENT_FINISHED 5
#define IOM_EVENT_ERROR 8
#define IOM_EVENT_TRACK_INFO 14

#define IOM_TRACK_NPARTS 16
#define IOM_TRACK_NSTRINGS 6

typedef struct {
    uint32_t iom_errno;
    uint32_t value_type;
    uint64_t value;
} iom_error_info_t;

typedef struct {
    uint64_t trkid;
    int64_t cur;
    uint64_t total;
    uint32_t prefetch_cur;
    uint32_t prefetch_total;
} iom_time_t;

typedef struct {
    uint64_t trkid;
    uint32_t state;
    int32_t speed;
    uint64_t spare;
} iom_status_t;

typedef struct {
    int32_t width;
    int32_t height;
    uint16_t aspect_x;
    uint16_t aspect_y;
} iom_video_status_event_t;

typedef struct {
    uint64_t trkid;
    uint64_t spare;
    int32_t title;
    int32_t chapter;
} iom_dvd_status_event_t;

typedef struct {
    int32_t warning;
    uint32_t flags;
} iom_warning_event_t;

typedef struct {
    uint32_t size;
    uint32_t type;
    union {
        uint64_t trkid;
        iom_time_t time;
        iom_status_t status;
        iom_video_status_event_t video;
        iom_dvd_status_event_t dvd;
        iom_warning_event_t warning;
    } u;
} iom_event_t;

typedef struct {
    uint64_t start;
    uint64_t end;
} iom_time_shifting_extents_t;

typedef struct {
    uint64_t trkid;
    uint64_t length;
} iom_title_info_t;

typedef struct {
    uint64_t trkid;
    uint64_t start;
    uint64_t length;
} iom_chapter_info_t;

typedef struct {
    uint32_t title;
    uint32_t chapter;
    uint64_t length;
    uint64_t start;
} iom_chapter_pos_t;

typedef struct {
    iom_time_t time;
    iom_chapter_pos_t chapter;
} iom_chapter_time_t;

typedef struct {
    const char *strings[16];
    uint16_t year;
    uint8_t track;
    uint8_t disc;
    uint16_t bitrate;
    uint16_t duration;
    uint32_t spare[4];
} iom_metadata_t;

typedef struct {
    const char *strings[16];
    uint16_t year;
    uint8_t month;
    uint8_t day;
} iom_track_metadata_t;

typedef struct {
    char codec[32];
    uint32_t bitrate;
    uint32_t rate;
    uint32_t spare[2];
    uint8_t channels;
} iom_track_format_t;

typedef struct {
    uint32_t width;
    uint32_t height;
    uint32_t spare;
    char codec[32];
    uint32_t rate;
} iom_track_video_t;

typedef struct {
    uint64_t trkid;
    iom_track_metadata_t *metadata;
    iom_track_format_t *format;
    iom_track_video_t *video;
    void *spare;
    char *buf;
    uint32_t bufsize;
} iom_track_info_t;

static __inline__ size_t iom_event_size(const iom_event_t *event)
{
    return (event->size + 7) & ~7;
}

int iom_open_ctrlpnt(const char *name, unsigned flags);
int iom_create_graph(const char *type, const char *name, unsigned flags);
int iom_destroy_graph(int gfd);
int iom_close_ctrlpnt(int fd);
int iom_get_error_info(int gfd, iom_error_info_t *info);
int iom_attach_output_to_graph(int gfd, const char *output);
int iom_detach_output_from_graph(int gfd, int outid);
int iom_attach_input(int gfd, const char *url, int64_t userdata);
int iom_detach_input(int gfd);
int iom_set_output_file(int gfd, const char *path, const char *options);
int iom_set_metadata(int gfd, const iom_metadata_t *md);
int iom_play(int gfd);
int iom_stop(int gfd);
int iom_send_command(int gfd, int command);
int iom_set_play_speed(int gfd, int speed);
int iom_jump_frames(int gfd, int frames);
int iom_set_volume(int gfd, int outid, const void *volume);
int iom_get_volume(int gfd, int outid, void *volume);
int iom_get_time(int gfd, iom_time_t *time);
int iom_seek_time(int gfd, int64_t offset, uint64_t trkid);
int iom_seek_title(int gfd, unsigned title, uint64_t trkid);
int iom_seek_chapter(int gfd, unsigned title, unsigned chapter, uint64_t trkid);
int iom_get_chapter_time(int gfd, iom_time_t *time, iom_chapter_pos_t *chapter);
int iom_get_status(int gfd, iom_status_t *status);
int iom_get_device_info(int gfd, void *info);
int iom_get_title_info(int gfd, unsigned title, iom_title_info_t *info);
int iom_get_chapter_info(int gfd, unsigned title, unsigned chapter, iom_chapter_info_t *info);
int iom_set_transition(int gfd, const void *transition);
int iom_get_transition(int gfd, void *transition);
int iom_set_time_notification(int gfd, unsigned interval);
int iom_get_time_notification(int gfd, unsigned *interval);
int iom_set_input_device(int gfd, const char *device);
int iom_set_device(int gfd, const char *device);
int iom_set_resource(int gfd, const char *name, const void *data, size_t size);
int iom_get_resource(int gfd, const char *name, void *data, size_t size);
int iom_get_angle_info(int gfd, void *info);
int iom_get_audio_info(int gfd, int index, void *info);
int iom_get_dvd_status(int gfd, void *status);
int iom_get_subtitle_info(int gfd, int index, void *info);
int iom_get_video_status(int gfd, void *status);
int iom_set_angle(int gfd, int angle, int flags);
int iom_set_audio(int gfd, int audio, int flags);
int iom_set_subtitle(int gfd, int subtitle, int flags);
int iom_set_video_properties(int gfd, const void *properties);
int iom_get_video_info(int gfd, void *info);
int iom_save_state(int gfd, void *state, size_t size);
int iom_restore_state(int gfd, const void *state, size_t size);
int iom_ctrlmsg(int gfd, const void *smsg, size_t ssize, void *rmsg, size_t rsize);
void iom_free_track_info(iom_track_info_t *info);
iom_track_info_t *iom_get_track_info(int gfd, const char *url, iom_track_info_t *reuse);
int iom_get_time_shifting_extents(int gfd, uint64_t *start, uint64_t *end);
int iom_get_buffering_status(int gfd, unsigned *status);
int iom_graph_capabilities(int gfd, unsigned set, unsigned clear);
int iom_read_events(int gfd, void *buf, size_t size, const struct sigevent *event);

#endif

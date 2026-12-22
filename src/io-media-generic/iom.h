#ifndef IOM_H
#define IOM_H

#include <stdint.h>

#define LOG_ERROR 2
#define LOG_DEBUG1 6
#define LOG_DEBUG2 7

#define IOM_EVENT_TIME 2
#define IOM_EVENT_STATUS 4
#define IOM_EVENT_TRACK_INFO 14

#define IOM_STOPPED 1
#define IOM_PAUSED 2
#define IOM_PLAYING 4

#define IOM_ENOTSUP 48

struct iom;
struct dll;
struct options;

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
    uint8_t volume;
    uint8_t balance;
    uint8_t fade;
    uint8_t mute;
} iom_volume_t;

typedef struct {
    uint8_t fourcc[4];
    char pad[60];
} iom_audio_info_t;

typedef struct {
    uint64_t trkid;
    const void *metadata;
    const iom_audio_info_t *audio;
} iom_trackinfo_t;

struct settings {
    const struct options *defaults;
    const struct options *options;
};

struct module {
    int reserved[2];
    const struct settings *settings;
};

struct graph_funcs {
    void *(*create)();
    void (*destroy)();
    int (*attach_input)();
    int (*detach_input)();
    int (*set_resource)();
    int (*get_resource)();
    int (*ctrlmsg)();
    int (*play)();
    int (*stop)();
    int (*get_time)();
    int (*get_status)();
    int (*set_play_speed)();
    int (*send_command)();
    int (*set_time_notification)();
    int (*get_time_notification)();
    int (*seek_time)();
    int (*set_transition)();
    int (*get_transition)();
    void *(*get_track_info)();
    int (*get_time_shifting_extents)();
    int (*get_buffering_status)();
    int (*get_capabilities)();
};

struct output_funcs {
    int (*attach_output)();
    int (*detach_output)();
    int (*set_volume)();
    int (*get_volume)();
};

struct device_funcs {
    int (*set_device)();
    int (*get_device_info)();
    int (*get_title_info)();
    int (*get_chapter_info)();
    int (*seek_title)();
    int (*seek_chapter)();
    int (*get_chapter_time)();
    int (*save_state)();
    int (*restore_state)();
};

struct graph_class {
    const char *name;
    int version;
    void *(*init)();
    void (*cleanup)();
    const struct graph_funcs *graph;
    const struct output_funcs *output;
    const void *file;
    const struct device_funcs *device;
    const void *dvd;
    const void *video;
    const void *input;
};

struct module_funcs {
    int (*init)();
    void (*cleanup)();
};

const char *option_get(const struct options *o, const char *name) __asm__("FUN_08053060");
const struct options *module_options(const char *module) __asm__("FUN_08056c00");
int graph_register(struct dll *dll, const struct graph_class *gc, void *opts) __asm__("FUN_080539a0");
int iom_event_send(struct iom *iom, int type, const void *data, unsigned size) __asm__("FUN_08056420");
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_080572c0");
void mmf_audio_info(void *mm, iom_audio_info_t *info) __asm__("FUN_0805f240");

#endif

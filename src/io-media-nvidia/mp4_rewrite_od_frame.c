/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
typedef unsigned u32;
typedef unsigned long long u64;

typedef struct gs_Stream {
    u32 available;
    u32 debugging;
} gs_Stream;

typedef struct gs_Desc {
    u32 tag;
    u32 size;
    const char *name;
    u32 bytes_read;
    u32 bytes_written;
    void *create_from;
    int (*serialize)(struct gs_Desc *s, char *buffer);
    int (*calc_size)(struct gs_Desc *s);
    void (*destroy)(struct gs_Desc *s);
    int (*add_descriptor)(struct gs_Desc *s, struct gs_Desc *desc);
} gs_Desc;

typedef struct gs_OdUpdate {
    char head[40];
    void *object_descriptors;
} gs_OdUpdate;

typedef struct gs_Od {
    u32 tag;
    char pad[32];
    int (*add_descriptor)(struct gs_Desc *s, struct gs_Desc *desc);
    char pad40[16];
    void *es_id_refs;
} gs_Od;

typedef struct gs_EsUpdate {
    char pad[36];
    int (*add_descriptor)(struct gs_Desc *s, struct gs_Desc *desc);
    char pad40[4];
    void *es_id_refs;
} gs_EsUpdate;

typedef struct gs_EsIdRef {
    char pad[36];
    u32 ref_index;
} gs_EsIdRef;

typedef struct gs_Mpod {
    char pad[72];
    u32 track_id_count;
    u32 *track_ids;
} gs_Mpod;

void *memcpy(void *d, const void *s, unsigned n);
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_create(void **out) __asm__("FUN_08133900");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");
int mp4_set_handle_size(char **h, u32 size) __asm__("FUN_08134760");
int mp4_get_handle_size(char **h, u32 *size) __asm__("FUN_081348a0");
int mp4_mem_stream(char *base, u32 size, gs_Stream **out) __asm__("FUN_08131020");
int mp4_get_track_movie(void *track, void **movie) __asm__("FUN_0812d200");
int mp4_make_esd(void *movie, u32 track_number, u64 cts, void *slconfig, gs_Desc **out) __asm__("FUN_0812f840");
int mp4_parse_command(gs_Stream *is, gs_Desc **out) __asm__("FUN_08224e80");

int mp4_rewrite_od_frame(void *track, char **sampleH, u64 cts, gs_Mpod *mpod, void *slconfig) __asm__("FUN_082230c0");
int mp4_rewrite_od_frame(void *track, char **sampleH, u64 cts, gs_Mpod *mpod, void *slconfig)
{
    int err;
    u32 unit_size;
    gs_Stream *is;
    void *the_movie;
    void *desc_list;
    u32 command_size;
    u32 num_cmds;
    char *encoded_cmds;
    char *buffer;
    u32 i;
    u32 j;
    err = 0;
    err = mp4_get_handle_size(sampleH, &unit_size);
    if (err)
        goto bail;
    err = mp4_get_track_movie(track, &the_movie);
    if (err)
        goto bail;
    err = mp4_mem_stream(*sampleH, unit_size, &is);
    if (err)
        goto bail;
    err = mp4_list_create(&desc_list);
    if (err)
        goto bail;
    is->debugging = 0;
    command_size = 0;
    num_cmds = 0;
    while (is->available > 0) {
        gs_Desc *desc;
        gs_OdUpdate *od_update;
        gs_EsUpdate *es_update;
        u32 od_count;
        u32 es_count;
        err = mp4_parse_command(is, &desc);
        if (err)
            goto bail;
        num_cmds += 1;
        switch (desc->tag) {
        case 1:
            od_update = (gs_OdUpdate *)desc;
            err = mp4_list_count(od_update->object_descriptors, &od_count);
            if (err)
                goto bail;
            for (i = 0; i < od_count; i++) {
                gs_Od *od;
                err = mp4_list_entry(od_update->object_descriptors, i, (void **)&od);
                if (err)
                    goto bail;
                err = mp4_list_count(od->es_id_refs, &es_count);
                if (err)
                    goto bail;
                for (j = 0; j < es_count; j++) {
                    gs_EsIdRef *ref;
                    gs_Desc *esd;
                    int track_number;
                    err = mp4_list_entry(od->es_id_refs, j, (void **)&ref);
                    if (err)
                        goto bail;
                    if (ref->ref_index > mpod->track_id_count) {
                        err = -8;
                        goto bail;
                    }
                    track_number = mpod->track_ids[ref->ref_index - 1];
                    err = mp4_make_esd(the_movie, track_number, cts, slconfig, &esd);
                    if (err)
                        goto bail;
                    err = od->add_descriptor((gs_Desc *)od, esd);
                    if (err)
                        goto bail;
                }
            }
            break;
        case 3:
            es_update = (gs_EsUpdate *)desc;
            err = mp4_list_count(es_update->es_id_refs, &es_count);
            if (err)
                goto bail;
            for (j = 0; j < es_count; j++) {
                gs_EsIdRef *ref;
                gs_Desc *esd;
                int track_number;
                err = mp4_list_entry(es_update->es_id_refs, j, (void **)&ref);
                if (err)
                    goto bail;
                if (ref->ref_index > mpod->track_id_count) {
                    err = -8;
                    goto bail;
                }
                track_number = mpod->track_ids[ref->ref_index - 1];
                err = mp4_make_esd(the_movie, track_number, cts, slconfig, &esd);
                if (err)
                    goto bail;
                err = es_update->add_descriptor((gs_Desc *)es_update, esd);
                if (err)
                    goto bail;
            }
            break;
        default:
            break;
        }
        err = mp4_list_add(desc, desc_list);
        if (err)
            goto bail;
        err = desc->calc_size(desc);
        if (err)
            goto bail;
        command_size += desc->size;
    }
    encoded_cmds = (char *)mp4_calloc(command_size);
    buffer = encoded_cmds;
    if (encoded_cmds == 0) {
        err = -3;
        goto bail;
    }
    for (i = 0; i < num_cmds; i++) {
        gs_Desc *desc;
        err = mp4_list_entry(desc_list, i, (void **)&desc);
        if (err)
            goto bail;
        err = desc->serialize(desc, buffer);
        if (err)
            goto bail;
        buffer += desc->size;
    }
    err = mp4_set_handle_size(sampleH, command_size);
    if (err)
        goto bail;
    memcpy(*sampleH, encoded_cmds, command_size);
    mp4_free(encoded_cmds);
    mp4_list_destroy(desc_list);
bail:
    return err;
}

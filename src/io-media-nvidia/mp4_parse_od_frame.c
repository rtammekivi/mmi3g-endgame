/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
typedef unsigned u32;

typedef struct gs_Stream {
    u32 available;
    char pad[16];
    void (*destroy)(struct gs_Stream *is);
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
    char pad40[20];
    void *es_descriptors;
} gs_Od;

typedef struct gs_EsUpdate {
    char pad[36];
    int (*add_descriptor)(struct gs_Desc *s, struct gs_Desc *desc);
    char pad40[8];
    void *es_descriptors;
} gs_EsUpdate;

typedef struct gs_Esd {
    char pad[40];
    u32 esid;
} gs_Esd;

typedef struct gs_EsIdRef {
    char pad[36];
    u32 ref_index;
} gs_EsIdRef;

typedef struct gs_Mpod {
    char pad[68];
    int (*add_track_id)(struct gs_Mpod *self, u32 id);
    u32 track_id_count;
} gs_Mpod;

typedef struct gs_Tref {
    char pad[68];
    int (*add_atom)(struct gs_Tref *self, void *atom);
    int (*find_atom_of_type)(struct gs_Tref *self, u32 type, gs_Mpod **out);
} gs_Tref;

typedef struct gs_Trak {
    char pad[72];
    int (*add_atom)(struct gs_Trak *self, void *atom);
    char pad76[84];
    gs_Tref *track_references;
} gs_Trak;

typedef struct gs_Mdia {
    char pad[88];
    gs_Trak *media_track;
} gs_Mdia;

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
int mp4_create_tref_atom(gs_Tref **out) __asm__("FUN_08218bc0");
int mp4_create_tref_type_atom(u32 type, gs_Mpod **out) __asm__("FUN_08218800");
int mp4_parse_command(gs_Stream *is, gs_Desc **out) __asm__("FUN_08224e80");
int mp4_create_es_id_ref(u32 tag, u32 size, u32 bytes_read, gs_EsIdRef **out) __asm__("FUN_08224c40");

#define DESTROY_LIST_V(list) \
    if (list) { \
        int err; \
        u32 list_size; \
        u32 i; \
        err = mp4_list_count(list, &list_size); \
        if (err) \
            goto bail; \
        for (i = 0; i < list_size; i++) { \
            gs_Desc *a; \
            err = mp4_list_entry(list, i, (void **)&a); \
            if (err) \
                goto bail; \
            if (a) \
                a->destroy(a); \
        } \
        err = mp4_list_destroy(list); \
        if (err) \
            goto bail; \
    }

int mp4_parse_od_frame(gs_Mdia *self, char **sampleH, char **sizesH) __asm__("FUN_08222020");
int mp4_parse_od_frame(gs_Mdia *self, char **sampleH, char **sizesH)
{
    int err = 0;
    u32 command_size = 0;
    u32 num_cmds = 0;
    char *encoded_cmds = 0;
    char *buffer;
    u32 i;
    u32 j;
    u32 frame_size;
    gs_Stream *is = 0;
    void *desc_list = 0;
    gs_Tref *tref;
    gs_Trak *trak;
    gs_Mpod *mpod;
    err = mp4_get_handle_size(sampleH, &frame_size);
    if (err)
        goto bail;
    err = mp4_mem_stream(*sampleH, frame_size, &is);
    if (err)
        goto bail;
    err = mp4_list_create(&desc_list);
    if (err)
        goto bail;
    trak = self->media_track;
    tref = trak->track_references;
    if (tref == 0) {
        err = mp4_create_tref_atom(&tref);
        if (err)
            goto bail;
        err = trak->add_atom(trak, tref);
        if (err)
            goto bail;
    }
    err = tref->find_atom_of_type(tref, 0x6d706f64, &mpod);
    if (err)
        goto bail;
    if (mpod == 0) {
        err = mp4_create_tref_type_atom(0x6d706f64, &mpod);
        tref->add_atom(tref, mpod);
    }
    while (is->available > 0) {
        gs_Desc *desc;
        gs_OdUpdate *od_update;
        gs_EsUpdate *es_update;
        u32 od_count;
        u32 es_count;
        err = mp4_parse_command(is, &desc);
        if (!desc)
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
                err = mp4_list_count(od->es_descriptors, &es_count);
                if (err)
                    goto bail;
                od->tag = 17;
                for (j = 0; j < es_count; j++) {
                    gs_EsIdRef *ref;
                    gs_Esd *esd;
                    err = mp4_list_entry(od->es_descriptors, j, (void **)&esd);
                    if (err)
                        goto bail;
                    err = mpod->add_track_id(mpod, esd->esid);
                    if (err)
                        goto bail;
                    err = mp4_create_es_id_ref(15, 0, 0, &ref);
                    if (err)
                        goto bail;
                    ref->ref_index = mpod->track_id_count;
                    err = od->add_descriptor((gs_Desc *)od, (gs_Desc *)ref);
                    if (err)
                        goto bail;
                }
                if (od->es_descriptors) {
                    DESTROY_LIST_V(od->es_descriptors)
                    od->es_descriptors = 0;
                }
            }
            break;
        case 3:
            es_update = (gs_EsUpdate *)desc;
            err = mp4_list_count(es_update->es_descriptors, &es_count);
            if (err)
                goto bail;
            for (j = 0; j < es_count; j++) {
                gs_EsIdRef *ref;
                gs_Esd *esd;
                err = mp4_list_entry(es_update->es_descriptors, j, (void **)&esd);
                if (err)
                    goto bail;
                err = mpod->add_track_id(mpod, esd->esid);
                if (err)
                    goto bail;
                err = mp4_create_es_id_ref(15, 0, 0, &ref);
                if (err)
                    goto bail;
                ref->ref_index = mpod->track_id_count;
                err = es_update->add_descriptor((gs_Desc *)es_update, (gs_Desc *)ref);
                if (err)
                    goto bail;
            }
            if (es_update->es_descriptors) {
                DESTROY_LIST_V(es_update->es_descriptors)
                es_update->es_descriptors = 0;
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
    *(u32 *)*sizesH = command_size;
bail:
    if (is)
        is->destroy(is);
    if (desc_list) {
        DESTROY_LIST_V(desc_list)
    }
    return err;
}

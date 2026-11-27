/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm_idEntry {
    int id;
    const char *name;
};

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

extern const struct MediaRm_idEntry MediaRm_bssAvrcpMediaAttrs[] __asm__("d_0839c040");
extern const struct MediaRm_idEntry MediaRm_codings[] __asm__("d_0839c080");
extern const struct MediaRm_idEntry MediaRm_bssAvrcpResults[] __asm__("d_0839c098");
extern const struct MediaRm_idEntry MediaRm_connectionStates[] __asm__("d_0839c0b0");
extern const struct MediaRm_idEntry MediaRm_mediaPlayerCommands[] __asm__("d_0839c0c8");
extern const struct MediaRm_idEntry MediaRm_mediaPlayerStates[] __asm__("d_0839c130");
extern const struct MediaRm_idEntry MediaRm_mediaPlayerResults[] __asm__("d_0839c168");

int MediaRm_NameToID(const char *s, int *out, const struct MediaRm_idEntry *table) __asm__("FUN_08230ff0");
int MediaRm_IDToName(int id, const char **out, const struct MediaRm_idEntry *table) __asm__("FUN_08231050");
int MediaRm_MediaPlayerResultID(const char *s, int *out) __asm__("FUN_08231088");
int MediaRm_MediaPlayerStateID(const char *s, int *out) __asm__("FUN_082310a4");
int MediaRm_MediaPlayerCommandID(const char *s, int *out) __asm__("FUN_082310c0");
int MediaRm_MediaPlayerCommandString(int cmd, const char **out) __asm__("FUN_082310dc");
int MediaRm_ConnectionStateID(const char *s, int *out) __asm__("FUN_082310f8");
int MediaRm_GetBssAvrcpResultID(const char *s, int *out) __asm__("FUN_08231114");
int MediaRm_CodingID(const char *s, int *out) __asm__("FUN_08231130");
int MediaRm_GetBssAvrcpMediaAttrID(const char *s, int *out) __asm__("FUN_0823114c");

int MediaRm_NameToID(const char *s, int *out, const struct MediaRm_idEntry *table)
{
    int ret = 1;
    int i;

    if (s != 0) {
        if (out != 0) {
            if (table != 0) {
        i = 0;
        while (table[i].name != 0 && ret == 1) {
            if (StarRec_PAL_strcmp(s, table[i].name) == 0) {
                *out = table[i].id;
                ret = 0;
            } else
                i++;
        }
            }
        }
    }
    return ret;
}

int MediaRm_IDToName(int id, const char **out, const struct MediaRm_idEntry *table) __asm__("FUN_08231050");
int MediaRm_MediaPlayerResultID(const char *s, int *out) __asm__("FUN_08231088");
int MediaRm_MediaPlayerStateID(const char *s, int *out) __asm__("FUN_082310a4");
int MediaRm_MediaPlayerCommandID(const char *s, int *out) __asm__("FUN_082310c0");
int MediaRm_MediaPlayerCommandString(int cmd, const char **out) __asm__("FUN_082310dc");
int MediaRm_ConnectionStateID(const char *s, int *out) __asm__("FUN_082310f8");
int MediaRm_GetBssAvrcpResultID(const char *s, int *out) __asm__("FUN_08231114");
int MediaRm_CodingID(const char *s, int *out) __asm__("FUN_08231130");
int MediaRm_GetBssAvrcpMediaAttrID(const char *s, int *out) __asm__("FUN_0823114c");

int MediaRm_IDToName(int id, const char **out, const struct MediaRm_idEntry *table)
{
    int ret = 1;
    int i;

    if (out != 0) {
        if (table != 0) {
            i = 0;
            while (table[i].name != 0 && ret == 1) {
                if (id == table[i].id) {
                    *out = table[i].name;
                    ret = 0;
                } else
                    i++;
            }
        }
    }
    return ret;
}

int MediaRm_MediaPlayerResultID(const char *s, int *out)
{
    return MediaRm_NameToID(s, out, MediaRm_mediaPlayerResults);
}

int MediaRm_MediaPlayerStateID(const char *s, int *out)
{
    return MediaRm_NameToID(s, out, MediaRm_mediaPlayerStates);
}

int MediaRm_MediaPlayerCommandID(const char *s, int *out)
{
    return MediaRm_NameToID(s, out, MediaRm_mediaPlayerCommands);
}

int MediaRm_MediaPlayerCommandString(int cmd, const char **out)
{
    return MediaRm_IDToName(cmd, out, MediaRm_mediaPlayerCommands);
}

int MediaRm_ConnectionStateID(const char *s, int *out)
{
    return MediaRm_NameToID(s, out, MediaRm_connectionStates);
}

int MediaRm_GetBssAvrcpResultID(const char *s, int *out)
{
    return MediaRm_NameToID(s, out, MediaRm_bssAvrcpResults);
}

int MediaRm_CodingID(const char *s, int *out)
{
    return MediaRm_NameToID(s, out, MediaRm_codings);
}

int MediaRm_GetBssAvrcpMediaAttrID(const char *s, int *out)
{
    return MediaRm_NameToID(s, out, MediaRm_bssAvrcpMediaAttrs);
}

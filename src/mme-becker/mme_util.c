#include "mmeint.h"

struct ext_map {
    const char *ext;
    int ftype;
};

extern struct ext_map mme_allowed_decode_extensions[];
extern const char *mme_allowed_playlist_extensions[];
extern struct ext_map library_ext_table[200] __asm__("d_08232908");
extern char *playlist_ext_table[200] __asm__("d_08232f48");

void *xml_get_child(void *node);
void *xml_get_next_sibling(void *node);
int xml_get_node_attr_value_string(void *node, const char *attr, char *buf, int *len);
int xml_get_node_attr_value_int(void *node, const char *attr, int *value);
const char *ixmlNode_getNodeName(void *node);
int mmpl_get_ftype(const char *name);
char *strlwr(char *s);

struct ext_map *library_exts = mme_allowed_decode_extensions;
const char **playlist_exts = mme_allowed_playlist_extensions;

static int mme_util_init_extensions_playlists(void);
static int mme_util_init_extensions_library(void);

int mme_util_init_extensions(void)
{
    mme_util_init_extensions_playlists();
    mme_util_init_extensions_library();
    return 0;
}

static int mme_util_init_extensions_playlists(void)
{
    void *node;
    const char *name;
    int len;
    char *ext;
    int n;

    node = conf_get_element("Database/Synchronization/extensions/playlists");
    if (node == NULL) {
        MME_VLOG(0, 3, "mme_util_init_extensions_playlists", 81, 1, "No configuration element found for extensions/playlists.");
        return 0;
    }
    playlist_exts = (const char **)playlist_ext_table;
    n = 0;
    node = xml_get_child(node);
    while (node != NULL && n < 200) {
        name = ixmlNode_getNodeName(node);
        if (name == NULL || strcmp(name, "extension") != 0) {
            MME_VLOG(0, 3, "mme_util_init_extensions_playlists", 105, 1, "Invalid configuration element found for extensions/playlists: %s", name ? name : "NULL");
            node = xml_get_next_sibling(node);
            continue;
        }
        len = 0;
        if (xml_get_node_attr_value_string(node, "value", NULL, &len) != 0 || len > 30) {
            MME_VLOG(0, 3, "mme_util_init_extensions_playlists", 117, 1, "Invalid extensions/playlists length of %d.", len);
            node = xml_get_next_sibling(node);
            continue;
        }
        len++;
        ext = calloc(1, len + 1);
        if (ext == NULL) {
            MME_VLOG(0, 3, "mme_util_init_extensions_playlists", 128, 1, "Error allocating memory %s", strerror(errno));
            node = xml_get_next_sibling(node);
            continue;
        }
        if (xml_get_node_attr_value_string(node, "value", ext, &len) != 0) {
            MME_VLOG(0, 3, "mme_util_init_extensions_playlists", 135, 1, "Invalid extensions configuration element");
            free(ext);
            node = xml_get_next_sibling(node);
            continue;
        }
        playlist_ext_table[n] = ext;
        MME_VLOG(0, 5, "mme_util_init_extensions_playlists", 142, 1, "playlist extension %d is .%s", n, ext);
        n++;
        node = xml_get_next_sibling(node);
    }
    return 0;
}

static int mme_util_init_extensions_library(void)
{
    void *node;
    const char *name;
    char value[100];
    int len;
    int ftype;
    int n;
    char *ext;

    node = conf_get_element("Database/Synchronization/extensions/library");
    if (node == NULL) {
        MME_VLOG(0, 3, "mme_util_init_extensions_library", 169, 1, "No configuration element found for extensions/library.");
        return 0;
    }
    library_exts = library_ext_table;
    n = 0;
    node = xml_get_child(node);
    while (node != NULL && n < 200) {
        name = ixmlNode_getNodeName(node);
        if (name == NULL || strcmp(name, "extension") != 0) {
            MME_VLOG(0, 3, "mme_util_init_extensions_library", 193, 1, "Invalid configuration element found for extensions/library: %s", name ? name : "NULL");
            node = xml_get_next_sibling(node);
            continue;
        }
        len = 99;
        memset(value, 0, 100);
        if (xml_get_node_attr_value_string(node, "ftype", value, &len) != 0) {
            MME_VLOG(0, 3, "mme_util_init_extensions_library", 207, 1, "Invalid configuration element found, error extracting ftype");
            node = xml_get_next_sibling(node);
            continue;
        }
        len = 0;
        if (xml_get_node_attr_value_string(node, "value", NULL, &len) != 0 || len > 30) {
            MME_VLOG(0, 3, "mme_util_init_extensions_library", 221, 1, "Invalid extensions/library length of %d for ftype %s.", len, value);
            node = xml_get_next_sibling(node);
            continue;
        }
        len++;
        ext = calloc(1, len + 1);
        if (ext == NULL) {
            MME_VLOG(0, 3, "mme_util_init_extensions_library", 232, 1, "Error allocating memory %s", strerror(errno));
            node = xml_get_next_sibling(node);
            continue;
        }
        if (xml_get_node_attr_value_string(node, "value", ext, &len) != 0) {
            MME_VLOG(0, 3, "mme_util_init_extensions_library", 239, 1, "Invalid extensions configuration element");
            free(ext);
            node = xml_get_next_sibling(node);
            continue;
        }
        ftype = mmpl_get_ftype(value);
        if (ftype == 0) {
            if (xml_get_node_attr_value_int(node, "ftype", &ftype) != 0 || ftype == 0) {
                MME_VLOG(0, 3, "mme_util_init_extensions_library", 253, 1, "Invalid ftype (%s) in configuration element", value);
                free(ext);
                node = xml_get_next_sibling(node);
            continue;
            }
        }
        library_ext_table[n].ext = ext;
        library_ext_table[n].ftype = ftype;
        MME_VLOG(0, 5, "mme_util_init_extensions_library", 265, 1, "library extension %d is .%s of ftype %d (%s)", n, ext, library_ext_table[n].ftype, value);
        n++;
        node = xml_get_next_sibling(node);
    }
    return 0;
}

char *mme_util_getextension(const char *path)
{
    char *p;

    p = strrchr(path, '.');
    if (p == NULL)
        return NULL;
    return p + 1;
}

int mme_util_getLowerCaseExtension(char *buf, const char *path, int size)
{
    char *ext;

    ext = mme_util_getextension(path);
    if (ext == NULL) {
        buf[0] = '\0';
        return 0;
    }
    strncpy(buf, ext, size);
    buf[size - 1] = '\0';
    strlwr(buf);
    return 1;
}

int mme_util_decodeextension(const char *ext)
{
    char buf[30];
    int i;

    strncpy(buf, ext, 30);
    buf[29] = '\0';
    strlwr(buf);
    for (i = 0;; i++) {
        if (library_exts[i].ext == NULL)
            return 0;
        if (strcmp(library_exts[i].ext, buf) == 0)
            return library_exts[i].ftype;
    }
}

int mme_util_playlistextension(const char *ext)
{
    char buf[30];
    int i;

    strncpy(buf, ext, 30);
    buf[29] = '\0';
    strlwr(buf);
    for (i = 0;; i++) {
        if (playlist_exts[i] == NULL)
            return 0;
        if (strcmp(playlist_exts[i], buf) == 0)
            return 1;
    }
}

int convertU16LEtoASCII(const unsigned char *in, unsigned inlen, char *out, unsigned outlen)
{
    unsigned n = 0;
    unsigned cnt;

    if (inlen > 1 && in[0] == 0xff && in[1] == 0xfe) {
        in += 2;
        inlen -= 2;
    }
    cnt = inlen >> 1;
    if (cnt > outlen)
        cnt = outlen;
    while (cnt-- != 0) {
        if (in[1] != 0)
            return -1;
        *out++ = in[0];
        in += 2;
        n++;
    }
    if (n < outlen) {
        *out = '\0';
        n++;
    }
    return n;
}

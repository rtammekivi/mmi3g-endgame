#include "mmeint.h"
#include <errno.h>

#define classical_genre_count (*(int *)0x082282e4)
#define classical_genres (*(char ***)0x0822d8bc)

void *xml_find_child_by_name(void *node, const char *name);
void *xml_get_child(void *node);
void *xml_get_next_sibling(void *node);
void *xml_get_attr(void *node);
char *xml_get_node_name(void *node);
char *xml_get_node_value(void *node);

int gracenote_load_classical_config(void *elem)
{
    char enabled;
    void *e;
    void *a;
    char *name;
    char *value;
    char **old;

    e = xml_find_child_by_name(elem, "classical");
    if (e == 0) {
        if (verbose > 0)
            mme_log(3, "gracenote_load_classical_config", 92, 1, "No configuration element found for MDS 'gracenote'.");
        return 0;
    }
    conf_get_bool_from_element_attr(e, "", "enabled", &enabled, 0);
    if (!enabled) {
        if (verbose > 0)
            mme_log(5, "gracenote_load_classical_config", 99, 1, "Gracenote classical not initialized because it is disabled");
        return 0;
    }
    for (e = xml_get_child(e); e; e = xml_get_next_sibling(e)) {
        name = xml_get_node_name(e);
        if (name == 0 || strncmp(name, "genrekey", 9) != 0) {
            MME_VLOG(2, 5, "gracenote_load_classical_config", 109, 3, "Found %s, looking for genrekey, skipping", name ? name : "[NULL]");
            continue;
        }
        a = xml_get_attr(e);
        if (a == 0)
            continue;
        name = xml_get_node_name(a);
        if (name == 0 || strncmp(name, "genre", 6) != 0) {
            MME_VLOG(2, 5, "gracenote_load_classical_config", 121, 3, "Found %s, looking for genre, skipping", name ? name : "[NULL]");
            continue;
        }
        value = xml_get_node_value(a);
        if (value == 0)
            continue;
        classical_genre_count++;
        old = classical_genres;
        classical_genres = realloc(old, classical_genre_count * sizeof(char *));
        if (classical_genre_count == 0) {
            MME_LOG(1, "gracenote_load_classical_config", 136, 0, "Could not allocate memory! %s", strerror(errno));
            free(old);
            return -1;
        }
        MME_VLOG(2, 5, "gracenote_load_classical_config", 142, 3, "Added %s at index %d", value, classical_genre_count - 1);
        classical_genres[classical_genre_count - 1] = value;
    }
    return 0;
}

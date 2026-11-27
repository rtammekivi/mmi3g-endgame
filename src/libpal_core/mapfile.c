#include "pal.h"

typedef struct {
    int fd;
    unsigned int size;
} MapHandle;

static int mapFlags[] = { MAP_NOSYNCFILE | MAP_PRIVATE, MAP_SHARED, MAP_NOSYNCFILE | MAP_PRIVATE };
static int mapProt[] = { PROT_READ, PROT_READ | PROT_WRITE, PROT_READ | PROT_WRITE };
static int mapOpen[] = { O_RDONLY, O_RDWR, O_RDWR };

int StarRec_PAL_MapFile(MapHandle **handle, const char *name, unsigned int mode, void *start, void **addr,
                        unsigned int *size)
{
    MapHandle *h;
    struct stat st;
    void *p;
    int ret = 0;

    if (handle == NULL)
        ret = 2;
    else if (name == NULL)
        ret = 2;
    else if (addr == NULL)
        ret = 2;
    else if (size == NULL)
        ret = 2;
    else {
        *handle = NULL;
        *addr = NULL;
        *size = 0;
        if (StarRec_PAL_strlen(name) > 256 || StarRec_PAL_strlen(name) == 0)
            ret = 2;
        else if (mode > 2)
            ret = 2;
        else if ((h = internStarRec_PAL_calloc(1, sizeof(MapHandle))) == NULL)
            ret = 7;
        else if ((h->fd = open(name, mapOpen[mode])) == -1) {
            internStarRec_PAL_free(h);
            ret = 3;
        } else if (fstat(h->fd, &st) != 0) {
            close(h->fd);
            internStarRec_PAL_free(h);
            ret = 4;
        } else {
            h->size = st.st_size;
            p = mmap(start, h->size, mapProt[mode], mapFlags[mode], h->fd, 0);
            if (p == MAP_FAILED) {
                close(h->fd);
                internStarRec_PAL_free(h);
                ret = 5;
            } else {
                *addr = p;
                *handle = h;
                *size = st.st_size;
                ret = 0;
            }
        }
    }
    return ret;
}

int StarRec_PAL_UnmapFile(MapHandle **handle, void **addr)
{
    int ret = 0;

    if (handle == NULL || *handle == NULL)
        ret = 1;
    else if (addr == NULL)
        ret = 2;
    else if (*addr == NULL)
        ret = 2;
    else if (munmap(*addr, (*handle)->size) != 0 || close((*handle)->fd) != 0)
        ret = 6;
    else {
        internStarRec_PAL_free(*handle);
        *handle = NULL;
        *addr = NULL;
    }
    return ret;
}

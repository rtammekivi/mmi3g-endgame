#ifndef SLOTS_H
#define SLOTS_H

typedef struct {
    int len;
    char *name;
    int f8;
    int kind;
    int f10;
    int f14;
    int dim[3];
} SlotInfo;

typedef struct {
    int magic;
    int len;
    char *name;
    int fc;
    int kind;
    int f14;
    int f18;
    int dim[3];
    int bytes;
    int sum;
} SlotHeader;

extern SlotHeader *g_slots[] __attribute__((visibility("hidden")));

int slot_check(int id, int used);
int mask_b(int kind);
void internStarRec_PAL_free(void *p);
void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void *internStarRec_PAL_malloc(unsigned int size);
unsigned int StarRec_PAL_strlen(const char *s);
int read_i4(int id, void *p);
int read_ni4(int id, void *p, int n);
int read_ni1(int id, void *p, int n);
int write_ni4(int id, const void *p, int n);
int write_ni1(int id, const void *p, int n);

#endif

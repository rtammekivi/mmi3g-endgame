/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navSignPosts.h"

inline short countOf(const short &count)
{
    return count;
}

struct SVector {
    int m_id;
    int m_direction;
};

struct CVectorList {
    int m_methods;
    SVector m_items[32];
    unsigned int m_count;
};

struct CLevelVectorList : CVectorList {
    short m_level;
};

typedef int (*AcceptVector)(const SVector *vector);

int isVectorValid(int vector) __asm__("FUN_08282790");
int vectorDirection(int vector, unsigned char *direction) __asm__("FUN_0829b92c");
int readVectors(int key, short level, CVectorList *vectors) __asm__("FUN_0829ba28");
void initVectorList(CVectorList *list) __asm__("FUN_082c26ac");
void destroyVectorList(CVectorList *list) __asm__("FUN_082c24c0");
unsigned int vectorCount(CVectorList *list) __asm__("FUN_082c250c");
void clearVectors(CVectorList *list) __asm__("FUN_082c2520");
SVector *vectorAt(CVectorList *list, unsigned int index) __asm__("FUN_082c2536");
void addVector(CVectorList *list, const SVector *vector) __asm__("FUN_082c254e");
void initVector(SVector *vector) __asm__("FUN_082c236c");
int readTree(int tree, int node, int size, short *count, int *vectors, int *directions) __asm__("FUN_08274558");
void clearTree(void *tree) __asm__("FUN_082c2b8c");
void addToTree(void *tree, const SVector *vector) __asm__("FUN_082c2ba2");
unsigned int readRegions(int key, int *regions, int size, int *count) __asm__("FUN_08f4a9a8");
void clearRegions(void *list) __asm__("FUN_082c2d68");
void addRegion(void *list, const int *region) __asm__("FUN_082c2d7c");

SVector vectorOrNone(CVectorList *const list, const unsigned int index) __asm__("FUN_082c23b4");
int directionOf(CVectorList *list, unsigned int index, unsigned char *direction) __asm__("FUN_082c23ec");
int collectVectors(CLevelVectorList *list, int key, AcceptVector accept) __asm__("FUN_082c26d0");
int readVectorTree(void *self, int tree, int node, void *result) __asm__("FUN_082c2bd0");
int readRegionIds(void *self, int key, void *result) __asm__("FUN_082c2da4");

SVector vectorOrNone(CVectorList *const list, const unsigned int index)
{
    if (index < list->m_count)
        return list->m_items[index];
    SVector none;
    initVector(&none);
    return none;
}

int directionOf(CVectorList *list, unsigned int index, unsigned char *direction)
{
    int vector = vectorOrNone(list, index).m_id;
    if (isVectorValid(vector)) {
        if (vectorDirection(vector, direction))
            return 1;
        *direction = 0;
    }
    return 0;
}

int collectVectors(CLevelVectorList *list, int key, AcceptVector accept)
{
    if (!accept)
        return 0;
    CVectorList vectors;
    initVectorList(&vectors);
    int error = readVectors(key, list->m_level, &vectors);
    if (error == 0 && vectorCount(&vectors)) {
        clearVectors(list);
        for (unsigned int i = 0; i < vectorCount(&vectors); i++) {
            if (isVectorValid(vectorAt(&vectors, i)->m_id)) {
                SVector vector;
                initVector(&vector);
                vector.m_id = vectorAt(&vectors, i)->m_id;
                vector.m_direction = vectorAt(&vectors, i)->m_direction;
                if (accept(&vector))
                    addVector(list, &vector);
            }
        }
    }
    int isRead = error == 0;
    destroyVectorList(&vectors);
    return isRead;
}

int readVectorTree(void *self, int tree, int node, void *result)
{
    short count;
    int vectors[32];
    int directions[32];
    if (readTree(tree, node, 32, &count, vectors, directions))
        return 0;
    clearTree(result);
    for (short i = 0; i < countOf(count); i++) {
        if (isVectorValid(vectors[i])) {
            SVector vector;
            vector.m_id = vectors[i];
            vector.m_direction = directions[i];
            addToTree(result, &vector);
        }
    }
    return 1;
}

int readRegionIds(void *self, int key, void *result)
{
    int regions[16];
    int count;
    unsigned int error = readRegions(key, regions, 16, &count);
    if (error == 0 && count > 0) {
        clearRegions(result);
        for (unsigned int i = 0; i < (unsigned int)count; i++) {
            int region = regions[i];
            addRegion(result, &region);
        }
    }
    return error == 0;
}

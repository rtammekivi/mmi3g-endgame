/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-builtin-strncmp */
/* asmtree-syms: strncmp=0x0804b0cc strncpy=0x0804b1ac */
#include "dbmCorridor.h"
#include "dbmLayers.h"

enum { NOT_VISITED = -1, NO_FE = -1, DATE_LENGTH = 16 };

extern const char s_distance[] __asm__("s_0989d384");
extern char s_cachedDate[] __asm__("d_09d295ec");
extern short s_cachedFe __asm__("d_09a5beec");
extern short s_cachedTarget __asm__("d_09a5beee");
extern char s_cachedSteps __asm__("d_09a5bef0");
extern char s_cachedLimit __asm__("d_09a5bef1");

extern "C" int strncmp(const char *text, const char *other, unsigned size);
extern "C" char *strncpy(char *to, const char *from, unsigned size);

int cachedFeSteps(int fe, int targetFe, int limit)
{
    int count = s_dbmHeader->m_feCount;
    SMemoryBlock *block = &s_dbmData->m_walkBlock;
    if (targetFe == fe)
        return 0;
    if (strncmp(s_cachedDate, s_dbmData->m_header.m_date, DATE_LENGTH)) {
        s_cachedFe = NO_FE;
        s_cachedTarget = NO_FE;
        s_cachedLimit = 0;
        s_cachedSteps = 0;
        strncpy(s_cachedDate, s_dbmData->m_header.m_date, DATE_LENGTH);
    } else if (s_cachedLimit == limit
               && ((s_cachedFe == fe && s_cachedTarget == targetFe) || (s_cachedFe == targetFe && s_cachedTarget == fe))) {
        return s_cachedSteps;
    }
    int error = prepareWalkBlock(block, s_distance, count);
    if (error == WALK_IS_SCOUT)
        return 0;
    if (error == WALK_NO_MEMORY)
        return (char)(limit + 1);
    char step;
    short i;
    char *distances = block->m_data;
    for (i = 0; i < count; i++)
        distances[i] = NOT_VISITED;
    distances[fe] = 0;
    for (step = 1; step <= limit; step++) {
        for (i = 0; i < count; i++) {
            if (step != distances[i] + 1)
                continue;
            SNeighbourIterator iterator;
            for (int next = firstNeighbour(i, &iterator); next != NO_FE; next = nextNeighbour(&iterator)) {
                if (targetFe == next) {
                    s_cachedFe = fe;
                    s_cachedTarget = targetFe;
                    s_cachedSteps = step;
                    s_cachedLimit = limit;
                    discardBlock(block);
                    return s_cachedSteps;
                }
                if (distances[next] == NOT_VISITED)
                    distances[next] = step;
            }
        }
    }
    s_cachedFe = fe;
    s_cachedTarget = targetFe;
    s_cachedLimit = limit;
    s_cachedSteps = limit + 1;
    discardBlock(block);
    return s_cachedSteps;
}

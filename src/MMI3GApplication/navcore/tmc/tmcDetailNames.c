/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Iout/t -Iout/t */
/* asmtree-syms: memcpy=0x08049910 */
#include "tmcData.h"
#include "tmcLocations.h"

void *memcpy(void *to, const void *from, unsigned size);

enum { TMC_NAMES_FIRST_LINE, TMC_NAMES_SECOND_LINE, TMC_NAMES_JUNCTION, TMC_NAMES_SHORT, TMC_NAMES_LOCAL, TMC_NAMES_DIRECTION };

typedef struct TmcNavConfig {
    int m_reserved0[2];
    int m_region;
} TmcNavConfig;

extern const TmcNavConfig *const s_navConfig __asm__("d_09874968");

int tmcReadLocationName(unsigned country, unsigned table, unsigned location, TmcLocationName *name, int mode)
    __asm__("FUN_0824dab8");
int tmcLocationRank(const TmcLocationName *name) __asm__("FUN_0824db38");
void tmcMarkSecondName(TmcLocationName *names, unsigned count) __asm__("FUN_0824dc28");
void tmcMergeLines(TmcLocationName *left, unsigned leftCount, TmcLocationName *right, unsigned rightCount, int second)
    __asm__("FUN_0824dc70");
void tmcRemoveRepeatedNames(TmcLocationName *names, unsigned count, unsigned options) __asm__("FUN_0824dd34");
int tmcReadLine(unsigned country, unsigned table, unsigned location, TmcLocationName *name, int mode)
    __asm__("FUN_0824dee8");
int tmcPointDirection(const TmcLocationName *name) __asm__("FUN_0824e02c");
int tmcIsNamedPoint(const TmcLocationName *name, int withJunctions) __asm__("FUN_0824e0ac");
unsigned tmcDetailNames(const TmcMessageData *message, TmcLocationName *names, unsigned capacity, const TmcLocationName *first,
                        TmcLocationName *second, unsigned options) __asm__("FUN_0824e11c");

static __inline__ int hasOption(unsigned options, int option)
{
    return options >> option & 1;
}

static __inline__ int lacksOption(unsigned options, int option)
{
    return !(options >> option & 1);
}

static __inline__ int hasFlag(const unsigned flags, const unsigned flag)
{
    return (flags >> flag & 1) != 0;
}

static __inline__ int isListed(const TmcLocationName *names, unsigned index, unsigned count)
{
    return (index < count) & (names != 0);
}

unsigned tmcDetailNames(const TmcMessageData *message, TmcLocationName *names, unsigned capacity, const TmcLocationName *first,
                        TmcLocationName *second, unsigned options)
{
    unsigned count = 1;
    unsigned firstCount;
    unsigned secondCount;
    TmcLocationName *firstLine;
    TmcLocationName *secondLine;
    int mode;
    unsigned location;
    unsigned i;

    memcpy(names, first, sizeof(*names));
    mode = 1;
    if (hasOption(options, TMC_NAMES_LOCAL))
        mode = 5;
    firstLine = 0;
    if (options & 3) {
        location = names->m_next;
        while (location) {
            if (count >= capacity)
                return 0;
            if (tmcReadLocationName(message->m_flags.m_country, message->m_flags.m_table, location, &names[count], mode))
                return 0;
            if (tmcLocationRank(&names[count]) > 2) {
                firstLine = &names[count];
                count++;
                if (lacksOption(options, TMC_NAMES_FIRST_LINE))
                    firstLine->m_reserved40 = 0;
                else if (hasOption(options, TMC_NAMES_DIRECTION) && tmcPointDirection(firstLine) <= 0)
                    firstLine->m_reserved40 = 0;
                break;
            }
            location = names[count].m_next;
        }
    }
    if (names->m_previous) {
        if (count >= capacity)
            return 0;
        if (tmcReadLine(message->m_flags.m_country, message->m_flags.m_table, names->m_previous, &names[count], mode))
            count++;
    }
    firstCount = count;
    tmcRemoveRepeatedNames(names, count, 12);
    secondLine = 0;
    secondCount = 0;
    if (second) {
        mode = 2;
        if (hasOption(options, TMC_NAMES_LOCAL))
            mode = 6;
        if (second->m_reserved40) {
            TmcLocationName *target;
            if (count >= capacity)
                return 0;
            target = &names[count];
            memcpy(target, second, sizeof(*target));
            second = target;
            count++;
            if (options & 3) {
                location = target->m_next;
                while (location) {
                    TmcLocationName *next;
                    if (count >= capacity)
                        return 0;
                    if (tmcReadLocationName(message->m_flags.m_country, message->m_flags.m_table, location, &names[count], mode))
                        return 0;
                    next = &names[count];
                    if (tmcLocationRank(&names[count]) > 2) {
                        secondLine = &names[count];
                        count++;
                        if (lacksOption(options, TMC_NAMES_SECOND_LINE))
                            next->m_reserved40 = 0;
                        else if (hasOption(options, TMC_NAMES_DIRECTION) && tmcPointDirection(next) <= 0)
                            next->m_reserved40 = 0;
                        break;
                    }
                    location = names[count].m_next;
                }
            }
            if (target->m_previous) {
                if (count >= capacity)
                    return 0;
                if (tmcReadLine(message->m_flags.m_country, message->m_flags.m_table, target->m_previous, &names[count],
                                mode))
                    count++;
            }
            secondCount = count - firstCount;
            tmcRemoveRepeatedNames(target, secondCount, 12);
        }
        tmcMergeLines(names, firstCount, second, secondCount, message->m_flags.m_direction);
    }
    if (hasFlag(options, TMC_NAMES_SHORT) && s_navConfig->m_region == 2) {
        for (i = 0; isListed(names, i, count); i++) {
            if (hasOption(names[i].m_flags, 2))
                names[i].m_flags &= ~3;
        }
    }
    tmcRemoveRepeatedNames(names, count, hasOption(options, TMC_NAMES_SHORT) ? 3 : 0);
    if (firstLine && firstLine->m_reserved40 && tmcIsNamedPoint(names, options & 4) && firstLine->m_name
        && firstLine->m_name == names->m_name)
        firstLine->m_reserved40 = 0;
    if (secondLine && secondLine->m_reserved40 && tmcIsNamedPoint(second, options & 4) && secondLine->m_name
        && secondLine->m_name == second->m_name)
        secondLine->m_reserved40 = 0;
    tmcMarkSecondName(names, firstCount);
    if (second)
        tmcMarkSecondName(second, secondCount);
    __asm__ ("" : : "r" (count));
    return count;
}

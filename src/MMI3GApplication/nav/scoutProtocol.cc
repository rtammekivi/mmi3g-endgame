/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
extern "C" void *memset(void *data, int value, unsigned int size);

extern const char s_listHeader[] __asm__("s_09426658");
extern const char s_listEntry[] __asm__("s_0942666c");
extern const char s_listEnd[] __asm__("s_09426674");
extern const char s_listFailed[] __asm__("s_09426678");
extern const char s_logEnd[] __asm__("s_09426694");
extern const char s_line[] __asm__("s_09426704");

struct CClockTime {
    char m_values[14];
};

extern unsigned short scoutUsedCount __asm__("d_09c43e38");
extern unsigned short scoutTotalCount __asm__("d_09c43e3a");
extern unsigned short scoutExtraCount __asm__("d_09c43e36");
extern unsigned short scoutForwardCount __asm__("d_09c43fa2");
extern short scoutBackwardCount __asm__("d_09c43f98");
extern short scoutLinkCount __asm__("d_09c43f9e");
extern int scoutTarget __asm__("d_09c43fc0");
extern short scoutTargetKind __asm__("d_09c43fbe");
extern int scoutFlags __asm__("d_09c41610");
extern unsigned short scoutWarningCount __asm__("d_09c4160c");
extern int scoutEndTime __asm__("d_09c415f8");
extern int scoutStartTime __asm__("d_09c41608");
extern int scoutFirstTime __asm__("d_09c415f0");
extern int scoutLoadTime __asm__("d_09c415ec");
extern int scoutLastTime __asm__("d_09c415f4");
extern int scoutReadTime __asm__("d_09c41604");
extern int scoutMode __asm__("d_09a32ac8");
extern char scoutName[] __asm__("d_09c45290");
extern unsigned short scoutErrorCount __asm__("d_09c43e6a");
extern char scoutLine[] __asm__("d_09bf004c");

int readClock(CClockTime *time) __asm__("FUN_08e84250");
void initClock(CClockTime *time) __asm__("FUN_08e84354");
int getTroubleList(int kind, const int **list, short *count) __asm__("FUN_08ed1fa8");
const char *getTroubleListName(int kind) __asm__("FUN_08ed1f7c");
void printScout(const char *format, ...) __asm__("FUN_08e830f0");
int formatScout(char *text, const char *format, ...) __asm__("FUN_08e85900");
int printScoutStatistics(int isFinished) __asm__("FUN_082389c0");

int printScoutStatistics(int isFinished)
{
    if (!isFinished) {
        CClockTime time;
        if (readClock(&time) < 0) {
            memset(&time, 0, sizeof(time));
            initClock(&time);
        }
        for (int kind = 0; kind <= 1; kind++) {
            short count;
            const int *list;
            if (getTroubleList(kind, &list, &count) >= 0) {
                if (count > 0) {
                    printScout(s_listHeader, getTroubleListName(kind), count);
                    for (short i = 0; i < count; i++)
                        printScout(s_listEntry, list[i]);
                    printScout(s_listEnd);
                }
            } else {
                printScout(s_listFailed);
            }
        }
        return 0;
    }
    formatScout(scoutLine, s_logEnd, scoutUsedCount, scoutTotalCount, scoutExtraCount, scoutForwardCount,
                scoutBackwardCount, scoutLinkCount, scoutTarget, scoutTargetKind, scoutFlags, scoutWarningCount,
                scoutEndTime - scoutStartTime, scoutFirstTime - scoutStartTime, scoutEndTime - scoutLoadTime,
                scoutLastTime - scoutReadTime, scoutMode, scoutName, scoutErrorCount);
    printScout(s_line, scoutLine);
    return 0;
}

/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: strcmp=0x0804bcd4 strtol=0x0804a400 */

#include "xacTrace.h"
#include "xacIniReader.h"

int strcmp(const char *, const char *);
long strtol(const char *, char **, int);

extern char g_buildInfoLock[] __asm__("d_09437ebc");
extern const char s_sectionBuildInfoText[] __asm__("s_09437c68");
extern const char s_sectionMultiimport[] __asm__("s_09437c78");
extern const char s_sectionCut[] __asm__("s_09437c84");
extern const char s_sectionKkn[] __asm__("s_09437c88");
extern const char s_sectionXacHeader[] __asm__("s_09437c8c");
extern const char s_sectionVektorblock[] __asm__("s_09437c98");
extern const char s_sectionZfNamen[] __asm__("s_09437ca4");
extern const char s_sectionZeNamen[] __asm__("s_09437cb0");
extern const char s_sectionZedNamen[] __asm__("s_09437cbc");
extern const char s_sectionStrNamen[] __asm__("s_09437cc8");
extern const char s_sectionOrtsnamen[] __asm__("s_09437cd4");
extern const char s_sectionPois[] __asm__("s_09437ce0");
extern const char s_sectionPlz[] __asm__("s_09437ce8");
extern const char s_sectionPhoneme[] __asm__("s_09437cec");
extern const char s_sectionXacdb[] __asm__("s_09437cf4");
extern const char s_sectionOpenProtection[] __asm__("s_09437cfc");
extern const char s_checkFEZEN[] __asm__("s_09437d0c");
extern const char s_checkZED[] __asm__("s_09437d18");
extern const char s_checkSTR[] __asm__("s_09437d24");
extern const char s_checkStrNames[] __asm__("s_09437d30");
extern const char s_checkMaxAnzGlobFEGruppen[] __asm__("s_09437d40");
extern const char s_checkMaxAnzGlobLGruppen[] __asm__("s_09437d5c");
extern const char s_checkMaxAnzGlobL3Gruppen[] __asm__("s_09437d74");
extern const char s_checkKlotoiden[] __asm__("s_09437d90");
extern const char s_checkMoreSpecials[] __asm__("s_09437da0");
extern const char s_checkVignette[] __asm__("s_09437db4");
extern const char s_checkScenic[] __asm__("s_09437dc4");
extern const char s_checkNIDFEBits[] __asm__("s_09437dd0");
extern const char s_check16BitVBlocknr[] __asm__("s_09437de4");
extern const char s_checkSpurinfos[] __asm__("s_09437df8");
extern const char s_checkSpurinfoConnections[] __asm__("s_09437e08");
extern const char s_checkCharacterSet[] __asm__("s_09437e24");
extern const char s_checkVBIndexVersion[] __asm__("s_09437e4c");
extern const char s_latin1[] __asm__("s_09437e38");
extern const char s_utf8[] __asm__("s_09437e44");
extern const char s_doNotOpen[] __asm__("s_09437e60");

int xacFirstIniEntry(SXacIniReader *reader, SXacIniEntry *entry) __asm__("FUN_08282170");
int xacReadIniEntry(SXacIniReader *reader, SXacIniEntry *entry) __asm__("FUN_08281fdc");

int xacCheckBuildInfos(int force) __asm__("FUN_0828223c");

static inline short xacBuildInfosFit(void)
{
    SXacIniReader reader;
    SXacIniEntry entry;
    int number;
    int result = 0;

    for (result = xacFirstIniEntry(&reader, &entry); !result; result = xacReadIniEntry(&reader, &entry)) {
        number = strtol(entry.m_value, 0, 10);
        if (!strcmp(entry.m_section, s_sectionBuildInfoText)
            || !strcmp(entry.m_section, s_sectionMultiimport)
            || !strcmp(entry.m_section, s_sectionCut)
            || !strcmp(entry.m_section, s_sectionKkn)
            || !strcmp(entry.m_section, s_sectionXacHeader)
            || !strcmp(entry.m_section, s_sectionVektorblock)
            || !strcmp(entry.m_section, s_sectionZfNamen)
            || !strcmp(entry.m_section, s_sectionZeNamen)
            || !strcmp(entry.m_section, s_sectionZedNamen)
            || !strcmp(entry.m_section, s_sectionStrNamen)
            || !strcmp(entry.m_section, s_sectionOrtsnamen)
            || !strcmp(entry.m_section, s_sectionPois)
            || !strcmp(entry.m_section, s_sectionPlz)
            || !strcmp(entry.m_section, s_sectionPhoneme)
            || !strcmp(entry.m_section, s_sectionXacdb)
            || strcmp(entry.m_section, s_sectionOpenProtection))
            continue;
        if (!strcmp(entry.m_key, s_checkFEZEN) && number <= 1)
            continue;
        if (!strcmp(entry.m_key, s_checkZED) && number <= 0)
            continue;
        if ((!strcmp(entry.m_key, s_checkSTR) || !strcmp(entry.m_key, s_checkStrNames)) && number <= 0)
            continue;
        if (!strcmp(entry.m_key, s_checkMaxAnzGlobFEGruppen) && number <= 128)
            continue;
        if (!strcmp(entry.m_key, s_checkMaxAnzGlobLGruppen) && number <= 128)
            continue;
        if (!strcmp(entry.m_key, s_checkMaxAnzGlobL3Gruppen) && number <= 128)
            continue;
        if (!strcmp(entry.m_key, s_checkKlotoiden) && number <= 0)
            continue;
        if (!strcmp(entry.m_key, s_checkMoreSpecials) && number <= 1)
            continue;
        if (!strcmp(entry.m_key, s_checkVignette) && number <= 1)
            continue;
        if (!strcmp(entry.m_key, s_checkScenic) && number <= 1)
            continue;
        if (!strcmp(entry.m_key, s_checkNIDFEBits) && (number == 10 || number == 12))
            continue;
        if (!strcmp(entry.m_key, s_check16BitVBlocknr))
            continue;
        if (!strcmp(entry.m_key, s_checkSpurinfos) && number <= 1)
            continue;
        if (!strcmp(entry.m_key, s_checkSpurinfoConnections) && number <= 1)
            continue;
        if (!strcmp(entry.m_key, s_checkCharacterSet)
            && (!strcmp(entry.m_value, s_latin1) || !strcmp(entry.m_value, s_utf8)))
            continue;
        if (!strcmp(entry.m_key, s_checkVBIndexVersion) && number <= 1)
            continue;
        if (!entry.m_key[0])
            continue;
        xacTrace(s_doNotOpen, entry.m_section, entry.m_key, entry.m_value);
        return -1;
    }
    return 0;
}

int xacCheckBuildInfos(int force)
{
    int mark;
    short result;

    xacLock(g_buildInfoLock);
    mark = xacCheckMark();
    do {
        if (!force)
            if (mark < 0)
                break;
        result = xacBuildInfosFit();
        if (mark == xacCheckMark()) {
            xacUnlock(g_buildInfoLock, 875);
            return result;
        }
    } while (0);
    xacUnlock(g_buildInfoLock, 880);
    return -1;
}

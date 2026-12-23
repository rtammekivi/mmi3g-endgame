/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "roadShields.h"

#define countOf(table) (sizeof(table) / sizeof(table)[0])

extern const SShieldPattern s_shields1[6] __asm__("s_098a2fb4");
extern const SShieldPattern s_shields2[6] __asm__("s_098a2ffc");
extern const SShieldPattern s_shields3[6] __asm__("s_098a3044");
extern const SShieldPattern s_shields5[5] __asm__("s_098a308c");
extern const SShieldPattern s_shields6[7] __asm__("s_098a30c8");
extern const SShieldPattern s_shields7[5] __asm__("s_098a311c");
extern const SShieldPattern s_shields8[5] __asm__("s_098a3158");
extern const SShieldPattern s_shields9[7] __asm__("s_098a3194");
extern const SShieldPattern s_shields10[4] __asm__("s_098a31e8");
extern const SShieldPattern s_shields11[5] __asm__("s_098a3218");
extern const SShieldPattern s_shields12[5] __asm__("s_098a3254");
extern const SShieldPattern s_shields13[6] __asm__("s_098a3290");
extern const SShieldPattern s_shields75[5] __asm__("s_098a32d8");
extern const SShieldPattern s_shields21[2] __asm__("s_098a3314");
extern const SShieldPattern s_shields17[3] __asm__("s_098a332c");
extern const SShieldPattern s_shields77[4] __asm__("s_098a3350");
extern const SShieldPattern s_shields76[3] __asm__("s_098a3380");
extern const SShieldPattern s_shields86[4] __asm__("s_098a33a4");
extern const SShieldPattern s_shields103[5] __asm__("s_098a33d4");
extern const SShieldPattern s_shields111[3] __asm__("s_098a3410");
extern const SShieldPattern s_shields95[3] __asm__("s_098a3434");
extern const SShieldPattern s_shields108[3] __asm__("s_098a3458");
extern const SShieldPattern s_shields94[4] __asm__("d_098a347c");
extern const SShieldPattern s_shields99[3] __asm__("s_098a34ac");
extern const SShieldPattern s_shields98[4] __asm__("s_098a34d0");
extern const SShieldPattern s_shields22[57] __asm__("s_098a3500");
extern const SShieldPattern s_shields78[7] __asm__("s_098a37ac");
extern const SShieldPattern s_shields79[13] __asm__("s_098a3800");
extern const SShieldPattern s_shields74[4] __asm__("s_098a389c");
extern const SShieldPattern s_shields127[4] __asm__("s_098a38cc");
extern const SShieldPattern s_shields105[9] __asm__("s_098a38fc");
extern const SShieldPattern s_shields93[3] __asm__("s_098a3968");
extern const SShieldPattern s_shields104[3] __asm__("s_098a398c");
extern const SShieldPattern s_shields97[3] __asm__("s_098a39b0");
extern const SShieldPattern s_shields92[4] __asm__("s_098a39d4");
extern const SShieldPattern s_shields91[3] __asm__("s_098a3a04");
extern const SShieldPattern s_shields101[2] __asm__("s_098a3a28");
extern const SShieldPattern s_shields106[4] __asm__("d_098a3a40");
extern const SShieldPattern s_shields132[28] __asm__("s_098a3a70");
extern const SShieldPattern s_shields131[1] __asm__("s_098a3bc0");
extern const SShieldPattern s_shields82[2] __asm__("s_098a3bcc");
extern const SShieldPattern s_shields81[1] __asm__("d_098a3be4");
extern const SShieldPattern s_shields80[3] __asm__("d_098a3bf0");
extern const SShieldPattern s_shields130[1] __asm__("s_098a3c14");
extern const SShieldPattern s_shields85[1] __asm__("d_098a3c20");
extern const SShieldPattern s_shields83[3] __asm__("d_098a3c2c");
extern const SShieldPattern s_shields84[1] __asm__("s_098a3c50");

void clearSelection(SShieldList *list, unsigned level) __asm__("FUN_08edb860");
int readNames(unsigned way, int country, const char *text, SWayNames **names, int count, int isMajor)
    __asm__("FUN_08edc5e0");

int readNames(unsigned way, int country, const char *text, SWayNames **names, int count, int isMajor)
{
    if (!count)
        return -1;
    SShieldSource source;
    SShieldList list;
    list.m_names = names;
    list.m_capacity = count;
    list.m_count = 0;
    source.m_way = way;
    source.m_text = text;
    source.m_flags = isMajor != 0;
    int result = -1;
    switch (country) {
    case 1:
        result = readShieldNames(&list, &source, s_shields1, countOf(s_shields1));
        break;
    case 2:
        result = readShieldNames(&list, &source, s_shields2, countOf(s_shields2));
        break;
    case 3:
    case 4:
        result = readShieldNames(&list, &source, s_shields3, countOf(s_shields3));
        break;
    case 5:
    case 18:
    case 19:
        result = readShieldNames(&list, &source, s_shields5, countOf(s_shields5));
        break;
    case 6:
    case 20:
        result = readShieldNames(&list, &source, s_shields6, countOf(s_shields6));
        break;
    case 7:
        result = readShieldNames(&list, &source, s_shields7, countOf(s_shields7));
        break;
    case 8:
        result = readShieldNames(&list, &source, s_shields8, countOf(s_shields8));
        break;
    case 9:
        result = readShieldNames(&list, &source, s_shields9, countOf(s_shields9));
        break;
    case 10:
        result = readShieldNames(&list, &source, s_shields10, countOf(s_shields10));
        break;
    case 11:
        result = readShieldNames(&list, &source, s_shields11, countOf(s_shields11));
        if (result > 0)
            clearSelection(&list, 1000);
        break;
    case 12:
        result = readShieldNames(&list, &source, s_shields12, countOf(s_shields12));
        break;
    case 13:
    case 14:
    case 15:
    case 16:
        result = readShieldNames(&list, &source, s_shields13, countOf(s_shields13));
        break;
    case 75:
        result = readShieldNames(&list, &source, s_shields75, countOf(s_shields75));
        break;
    case 21:
        result = readShieldNames(&list, &source, s_shields21, countOf(s_shields21));
        break;
    case 17:
        result = readShieldNames(&list, &source, s_shields17, countOf(s_shields17));
        break;
    case 77:
        result = readShieldNames(&list, &source, s_shields77, countOf(s_shields77));
        if (result > 0)
            clearSelection(&list, 1000);
        break;
    case 76:
        result = readShieldNames(&list, &source, s_shields76, countOf(s_shields76));
        break;
    case 86:
    case 107:
        result = readShieldNames(&list, &source, s_shields86, countOf(s_shields86));
        break;
    case 103:
        result = readShieldNames(&list, &source, s_shields103, countOf(s_shields103));
        break;
    case 111:
        result = readShieldNames(&list, &source, s_shields111, countOf(s_shields111));
        break;
    case 95:
        result = readShieldNames(&list, &source, s_shields95, countOf(s_shields95));
        break;
    case 108:
        result = readShieldNames(&list, &source, s_shields108, countOf(s_shields108));
        break;
    case 94:
        result = readShieldNames(&list, &source, s_shields94, countOf(s_shields94));
        break;
    case 99:
        result = readShieldNames(&list, &source, s_shields99, countOf(s_shields99));
        break;
    case 98:
        result = readShieldNames(&list, &source, s_shields98, countOf(s_shields98));
        break;
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
        source.m_flags |= 1 << SHIELD_HAS_HEADING;
        result = readShieldNames(&list, &source, s_shields22, countOf(s_shields22));
        break;
    case 78:
    case 114:
    case 115:
    case 116:
    case 117:
    case 118:
    case 119:
    case 120:
    case 121:
    case 122:
    case 123:
    case 124:
    case 125:
    case 126:
        source.m_flags |= 1 << SHIELD_HAS_HEADING;
        result = readShieldNames(&list, &source, s_shields78, countOf(s_shields78));
        break;
    case 79:
        result = readShieldNames(&list, &source, s_shields79, countOf(s_shields79));
        break;
    case 74:
        result = readShieldNames(&list, &source, s_shields74, countOf(s_shields74));
        break;
    case 127:
        source.m_flags |= 1 << SHIELD_HAS_HEADING;
        result = readShieldNames(&list, &source, s_shields127, countOf(s_shields127));
        break;
    case 105:
        result = readShieldNames(&list, &source, s_shields105, countOf(s_shields105));
        break;
    case 93:
        result = readShieldNames(&list, &source, s_shields93, countOf(s_shields93));
        break;
    case 104:
        result = readShieldNames(&list, &source, s_shields104, countOf(s_shields104));
        break;
    case 97:
        result = readShieldNames(&list, &source, s_shields97, countOf(s_shields97));
        break;
    case 92:
        result = readShieldNames(&list, &source, s_shields92, countOf(s_shields92));
        break;
    case 91:
        result = readShieldNames(&list, &source, s_shields91, countOf(s_shields91));
        break;
    case 101:
        result = readShieldNames(&list, &source, s_shields101, countOf(s_shields101));
        break;
    case 106:
        result = readShieldNames(&list, &source, s_shields106, countOf(s_shields106));
        break;
    case 132:
        result = readShieldNames(&list, &source, s_shields132, countOf(s_shields132));
        break;
    case 131:
        result = readShieldNames(&list, &source, s_shields131, countOf(s_shields131));
        break;
    case 82:
        result = readShieldNames(&list, &source, s_shields82, countOf(s_shields82));
        break;
    case 81:
        result = readShieldNames(&list, &source, s_shields81, countOf(s_shields81));
        break;
    case 80:
        result = readShieldNames(&list, &source, s_shields80, countOf(s_shields80));
        break;
    case 130:
        result = readShieldNames(&list, &source, s_shields130, countOf(s_shields130));
        break;
    case 85:
        result = readShieldNames(&list, &source, s_shields85, countOf(s_shields85));
        break;
    case 83:
        result = readShieldNames(&list, &source, s_shields83, countOf(s_shields83));
        break;
    case 84:
        result = readShieldNames(&list, &source, s_shields84, countOf(s_shields84));
        break;
    }
    return result;
}

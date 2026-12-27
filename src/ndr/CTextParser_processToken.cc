/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops */
#pragma interface
#include <stdio.h>
#include <string.h>
#include "CTextParser.h"
#include "CTrace.h"

struct CBinCreate {
    int id;
    int hash;
    unsigned short flags;
    unsigned short prio;
    unsigned short sched;
    unsigned short port;
    int timeout;
    unsigned short nameLen;
    unsigned short dataLen;
};

struct CBinMonitor {
    int id;
    int source;
    int mode;
    unsigned short onLen;
    unsigned short offLen;
};

struct CBinListener {
    unsigned short len;
    unsigned short type;
    int id;
    int target;
};

struct CBinAlias {
    unsigned short len;
    unsigned short type;
    int id;
    int alias;
};

struct CBinWait {
    unsigned short len;
    unsigned short type;
    int id;
    int timeout;
};

struct CBinRecord {
    union {
        struct {
            unsigned short len;
            unsigned short type;
            union {
                int values[8];
                char text[32];
                short level;
                CBinCreate create;
                CBinMonitor monitor;
            };
        };
        CBinListener listener;
        CBinAlias alias;
        CBinWait wait;
    };
};

int CTextParser::processToken(int *t, char *s)
{
    CBinRecord rec;
    int major;
    int minor;
    int pad;
    int n;

    if ((mOut == 0 || s == 0) != 0)
        return 0;
    rec.type = 0;
    if (strlen(s) <= 0x3fff) {
        switch (t[0]) {
        case 0x10:
            rec.type = 0x10;
        case 0x11:
            if (rec.type == 0)
                rec.type = 0x11;
        case 0x1d: {
            sscanf(s, "%d.%d", &major, &minor);
            unsigned char ver = major;
            rec.len = 6;
            if (rec.type == 0)
                rec.type = 0x1d;
            rec.values[0] = ver << 24 | minor & 0xffffff;
            fwrite(&rec, rec.len + 2, 1, mOut);
            break;
        }
        case 0x16: {
            memset(rec.text, 0, 32);
            if (strlen((char *)&t[1]) > 30)
                n = 31;
            else
                n = strlen((char *)&t[1]);
            strncpy(rec.text, (char *)&t[1], n);
            rec.type = 0x16;
            int len = n + 3;
            int fill = -(n + 5 & 3) & 3;
            rec.len = fill + len;
            fwrite(&rec, rec.len - fill + 2, 1, mOut);
            fwrite("UUU", fill, 1, mOut);
            break;
        }
        case 0x1c: {
            memset(rec.text, 0, 32);
            if (strlen((char *)&t[1]) > 30)
                n = 31;
            else
                n = strlen((char *)&t[1]);
            strncpy(rec.text, (char *)&t[1], n);
            rec.type = 0x1c;
            int len = n + 3;
            int fill = -(n + 5 & 3) & 3;
            rec.len = fill + len;
            fwrite(&rec, rec.len - fill + 2, 1, mOut);
            fwrite("UUU", fill, 1, mOut);
            break;
        }
        case 0x17: {
            memset(rec.text, 0, 32);
            if (strlen((char *)&t[1]) > 30)
                n = 31;
            else
                n = strlen((char *)&t[1]);
            strncpy(rec.text, (char *)&t[1], n);
            rec.type = 0x17;
            int len = n + 3;
            int fill = -(n + 5 & 3) & 3;
            rec.len = fill + len;
            fwrite(&rec, rec.len - fill + 2, 1, mOut);
            fwrite("UUU", fill, 1, mOut);
            break;
        }
        case 0x53: {
            rec.len = 4;
            rec.type = 0x53;
            rec.level = t[1];
            fwrite(&rec, 6, 1, mOut);
            break;
        }
        case 0x30: {
            rec.type = 0x30;
            rec.create.id = t[1];
            rec.create.hash = t[2];
            rec.create.flags = ((short *)t)[8];
            rec.create.prio = ((short *)t)[9];
            rec.create.sched = ((short *)t)[10];
            rec.create.port = ((short *)t)[11];
            rec.create.timeout = t[3];
            rec.create.nameLen = 0;
            if ((char *)&t[7] != 0)
                rec.create.nameLen = strlen((char *)&t[7]);
            rec.create.dataLen = ((short *)t)[13];
            unsigned short len = rec.create.nameLen + rec.create.dataLen + 26;
            pad = -((unsigned short)(rec.create.nameLen + rec.create.dataLen) & 3) & 3;
            rec.len = len + pad;
            fwrite(&rec, 28, 1, mOut);
            if (rec.create.nameLen != 0)
                fwrite((char *)&t[7], rec.create.nameLen, 1, mOut);
            fwrite(&t[71], ((short *)t)[13], 1, mOut);
            fwrite("UUU", pad, 1, mOut);
            break;
        }
        case 0x32: {
            rec.values[0] = t[1];
            rec.values[1] = t[2];
            rec.values[2] = t[3];
            rec.type = 0x32;
            rec.len = rec.values[1] * 4 + 14;
            fwrite(&rec, 16, 1, mOut);
            fwrite(&t[4], rec.values[1], 4, mOut);
            break;
        }
        case 0x31:
            rec.listener.len = 10;
            rec.listener.type = 0x31;
            rec.listener.id = t[1];
            rec.listener.target = t[2];
            fwrite(&rec, 12, 1, mOut);
            break;
        case 0x33:
            rec.alias.len = 10;
            rec.alias.type = 0x33;
            rec.alias.id = t[1];
            rec.alias.alias = t[2];
            fwrite(&rec, 12, 1, mOut);
            break;
        case 0x50: {
            rec.values[0] = t[1];
            rec.type = 0x50;
            rec.len = 6;
            fwrite(&rec, 8, 1, mOut);
            break;
        }
        case 0x52:
            rec.wait.len = 10;
            rec.wait.type = 0x52;
            rec.wait.id = t[1];
            rec.wait.timeout = t[2];
            fwrite(&rec, 12, 1, mOut);
            break;
        case 0x37: {
            rec.len = 30;
            rec.type = 0x37;
            rec.values[0] = t[1];
            rec.values[2] = t[3];
            rec.values[1] = t[2];
            rec.values[4] = t[5];
            rec.values[3] = t[4];
            rec.values[5] = t[6];
            rec.values[6] = t[7];
            fwrite(&rec, 32, 1, mOut);
            break;
        }
        case 0x34: {
            rec.type = 0x34;
            rec.monitor.id = t[1];
            rec.monitor.source = t[2];
            rec.monitor.mode = t[133];
            n = t[3];
            rec.monitor.onLen = n;
            rec.monitor.offLen = t[68];
            unsigned short len = t[3] + t[68] + 18;
            pad = -((unsigned short)(t[3] + t[68]) & 3) & 3;
            rec.len = len + pad;
            fwrite(&rec, 20, 1, mOut);
            fwrite(&t[4], rec.monitor.onLen, 1, mOut);
            fwrite(&t[69], rec.monitor.offLen, 1, mOut);
            fwrite("UUU", pad, 1, mOut);
            break;
        }
        case 0x35: {
            rec.type = 0x35;
            rec.values[0] = t[1];
            rec.values[1] = t[2];
            rec.values[2] = t[3];
            rec.len = rec.values[2] * 4 + 14;
            fwrite(&rec, 16, 1, mOut);
            fwrite(&t[4], rec.values[2], 4, mOut);
            break;
        }
        default:
            break;
        }
    } else
        debugErr("CTextParser::processToken: parameter size exceeds max. size of %d bytes\n", 0x100);
    return 1;
}

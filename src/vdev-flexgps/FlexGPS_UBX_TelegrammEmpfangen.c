#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "flexgps.h"

struct UbxFrame {
    unsigned short time;
    unsigned char cls;
    unsigned char id;
    unsigned short len;
    unsigned char ckA;
    unsigned char ckB;
    unsigned char payload[256];
};

extern unsigned int FlexGPS_UbxErrFlags __asm__("d_08092a74");
extern unsigned int FlexGPS_UbxErrCnt __asm__("d_08092a8c");
extern const char s_0807fcf0[];

int FlexGPS_TelegrammQueueElement_setDataValid(struct FlexGPS_RxElem *e) __asm__("FUN_08049780");
int FlexGPS_TelegQueue_Aeltestes_read(void *buf, int max) __asm__("FUN_08049e00");
void FlexGPS_TelegrammQueueElement_ShowAll(int fd, int a) __asm__("FUN_080499e0");
int FlexGPS_TelegQueue_Flush(void) __asm__("FUN_08049d80");
int FlexGPS_Telegramm_Show(void *t, int fd) __asm__("FUN_0804a020");

static short getCoreVersion_local(void)
{
    short v = -1;

    pthread_mutex_lock(&FlexGPS_VersionMutex);
    if (g_FlexGPS.verValid)
        v = g_FlexGPS.verMinor + g_FlexGPS.verMajor * 100;
    pthread_mutex_unlock(&FlexGPS_VersionMutex);
    return v;
}

void FlexGPS_UBX_TelegrammEmpfangen(const struct UbxFrame *tel)
{
    struct FlexGPS_RxElem *e;
    int brutto;
    int tmp;

    if (tel == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_UBX_TelegrammEmpfangen $ERR NULL-Ptr call\n");
        return;
    }
    g_FlexGPS.ubxCnt++;
    if (tel->len > 256) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                  "FlexGPS_UBX_TelegrammEmpfangen -> $ERR NavLibs liefern inkonsistentes Telegramm mLength = %d > Arraysize = %d.\n",
                  tel->len, 256);
        tmp = DbgLvlOut(DbgFd, DbgLvlInfo + 3, " Telegram refused:\n");
        if (tmp != 0)
            FlexGPS_HexDump((int)tel, 4, 0, "UBX", DbgFd);
        return;
    }
    brutto = tel->len + 8;
    e = FlexGPS_TelegrammQueueElement_getLeer(brutto);
    if (e == NULL) {
        if (g_FlexGPS.noRxElemCnt <= 4)
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "UBXTelEmpf-> $ERR kein RxEl bek\n");
        tmp = 0;
        tmp = FlexGPS_TelegQueue_Aeltestes_read(&tmp, 4);
        if (tmp == -1)
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "UBXTelEmpf-> $ERR AeltestRead\n");
        if (g_FlexGPS.noRxElemCnt <= 6)
            g_FlexGPS.noRxElemCnt++;
        e = FlexGPS_TelegrammQueueElement_getLeer(brutto);
        if (e == NULL) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "UBXTelEmpf-> $ERR 2.Versuch kein RxEl bek\n");
            FlexGPS_TelegrammQueueElement_ShowAll(DbgFd, 0);
            tmp = FlexGPS_TelegQueue_Flush();
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "UBXTelEmpf-> $ERR Queue Flush = %d\n", tmp);
            return;
        }
    }
    e->ts = tel->time;
    e->type = 2;
    e->x1a = 0;
    e->ts2 = tel->time;
    e->x1c = 0;
    memcpy(e->data, tel, brutto);
    e->len = brutto;
    tmp = FlexGPS_TelegrammQueueElement_setDataValid(e);
    if (tmp != 0)
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "UBXTelEmpf-> $ERR setDataValid ret = %d\n", tmp);

    switch (tel->cls) {
    case 10:
        switch (tel->id) {
        case 4:
            tmp = DbgLvlOut(DbgFd, DbgLvlInfo, "---> Antworttelegramm zur Monitorversion:\n");
            if (g_FlexGPS.x7c != -3)
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR: Rx unexpected Version-Telegram from Atmel/Antaris\n");
            if (tmp != 0)
                FlexGPS_Telegramm_Show(&e->len, DbgFd);
            strncpy(g_FlexGPS.swVersion, (const char *)tel->payload, 30);
            strncpy(g_FlexGPS.hwVersion, (const char *)tel->payload + 30, 10);
            if (tel->len > 69)
                strncpy(g_FlexGPS.romVersion, (const char *)tel->payload + 40, 30);
            else
                g_FlexGPS.romVersion[0] = '\0';
            if (tel->len > 99)
                strncpy(g_FlexGPS.extVersion, (const char *)tel->payload + 40, 30);
            else
                g_FlexGPS.extVersion[0] = '\0';
            if (tel->len > 129)
                DbgLvlOut(DbgFd, DbgLvlInfo + 2,
                          "FlexGPS $W: Warn Rx UBX: MON_VER More extension Info than expected; Len = %d.", tel->len);
            g_FlexGPS.x7c = atoi(g_FlexGPS.hwVersion);
            g_FlexGPS.cfgVersion = 0;
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS Rx UBX: MON_VER IS_HW_Vers = %ld\n", g_FlexGPS.x7c);
            break;
        case 9: {
            short v;
            int expLen;

            tmp = DbgLvlOut(DbgFd, DbgLvlInfo, "---> Antworttelegramm zur Monitor-HW-Statusabfrage:\n");
            v = getCoreVersion_local();
            if (v == -1)
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "  FlexGPS $ERR HW-Status: Fehler bei GPS_FwVersion %d\n",
                          g_FlexGPS.drvState);
            switch (v) {
            case 500:
                if (g_FlexGPS.model == 5)
                    expLen = 72;
                else
                    expLen = 64;
                break;
            case 304:
                expLen = 64;
                break;
            case 300:
                expLen = 60;
                g_FlexGPS.hw.w[15] = 0;
                break;
            default:
                expLen = 72;
                DbgLvlOut(DbgFd, DbgLvlInfo + 1,
                          "FlexGPS $ERR (Nur Warnung): Mon-HW Fehler unbekannte GPS_FwVersion %d\n", v);
                break;
            }
            if (tel->len != expLen) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                          "FlexGPS $ERR: Monitor-HW-Statusabfrage Laengenfehler %dAnzBk %dmLength\n", expLen,
                          tel->len);
                FlexGPS_HexDump((int)tel, tel->len, 0, "UBX", DbgFd);
            } else {
                tmp = DbgLvlOut(DbgFd, DbgLvlInfo, "FlexGPS #### Monitor-HW-Statusabfrage Laengenfehler OK!\n\n");
                if (tmp != 0)
                    FlexGPS_HexDump((int)tel, tel->len, 0, "UBX", DbgFd);
            }
            memcpy(&g_FlexGPS.hw, tel->payload, expLen);
            g_FlexGPS.hwStatusValid = 1;
            break;
        }
        }
        break;
    case 5:
        if (tel->id == 0) {
            tmp = DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                            "FlexGPS UBX-Rx -> $ERR Antwort NAK f\xfcr Class 0x%X MsgId 0x%X:\n", tel->payload[0],
                            tel->payload[1]);
        }
        break;
    }

    if (brutto > 230) {
        struct timespec ts;
        ts.tv_sec = 0;
        ts.tv_nsec = 25000000;
        nanosleep(&ts, NULL);
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS $ERR UBX_empf:AnzBytesBrutto = %d (%d + %d - %d)\n", brutto, 264,
                  tel->len, 256);
        nanosleep(&ts, NULL);
        tmp = DbgLvlOut(DbgFd, DbgLvlInfo + 1, "-> $ERR UBX_empf: Verwaltung %d\n", 40);
        nanosleep(&ts, NULL);
        if (tmp != 0)
            FlexGPS_HexDump((int)tel, 4, 0, "UBX", DbgFd);
    }

    g_FlexGPS.sioNotInTel += (g_FlexGPS.sioSinceTel - tel->len) - 8;
    g_FlexGPS.sioSinceTel = 0;

    if (FlexGPS_RxDumpFd != 0) {
        if (FlexGPS_RxSioCnt - tel->len > 49 && (FlexGPS_UbxErrFlags & 1) != 0) {
            if (FlexGPS_UbxErrCnt <= 99) {
                FlexGPS_UbxErrCnt++;
                DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                          "FlexGPS UBX-Rx $ERR Zu viele Zeichen, ohne da\xdf ein Telegramm erkannt wurde: %u - %u\n",
                          FlexGPS_RxSioCnt, tel->len);
                tmp = DbgLvlOut(DbgFd, DbgLvlInfo + 3, " Rx-> %u - %u\n", FlexGPS_UbxErrFlags, 50);
                if (tmp != 0)
                    FlexGPS_HexDump(FlexGPS_RxDumpFd, (unsigned short)FlexGPS_RxSioCnt, 0, s_0807fcf0, DbgFd);
                FlexGPS_UbxErrFlags |= 1;
            } else if (FlexGPS_UbxErrCnt == 100) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                          "FlexGPS UBX-Rx $ERR Zu viele Zeichen ohne Telegramm erkannt. **  Meldung wird abgeschaltet nach %u Mal.\n",
                          100);
                FlexGPS_UbxErrCnt++;
            }
        } else {
            FlexGPS_UbxErrFlags &= ~1;
        }
        FlexGPS_RxSioCnt = 0;
    }
}

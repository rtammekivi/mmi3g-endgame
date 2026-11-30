/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
};

struct VCParseResult {
    char pad0[0xec0 - 0x0];
    unsigned char charset_UTF_8;
    unsigned char charset_x826cf90;
    unsigned char charset_SHIFT_JIS;
    unsigned char charset_ISO2022_JP;
    unsigned char enc_7BIT;
    unsigned char enc_8BIT;
    unsigned char enc_QUOTED_PRINTABLE;
    unsigned char enc_BASE64;
    char padec8[0xecc - 0xec8];
    unsigned char adr_x826cef4;
    unsigned char adr_INTL;
    unsigned char adr_POSTAL;
    unsigned char adr_PARCEL;
    unsigned char email_x826cfd8;
    unsigned char email_AppleLink;
    unsigned char email_ATTMail;
    unsigned char email_x826cff0;
    unsigned char email_eWorld;
    unsigned char email_INTERNET;
    unsigned char email_IBMMail;
    unsigned char email_MCIMail;
    unsigned char email_POWERSHARE;
    unsigned char email_PRODIGY;
    unsigned char email_x826d02c;
    unsigned char email_X400;
    unsigned char img_x826cf10;
    unsigned char img_x826cf14;
    unsigned char img_x826cf18;
    unsigned char img_x826cf1c;
    unsigned char img_x826cf20;
    unsigned char img_x826cf24;
    unsigned char img_x826cf28;
    unsigned char img_PICT;
    unsigned char img_TIFF;
    unsigned char img_x826cf3c;
    unsigned char img_x826cf40;
    unsigned char img_JPEG;
    unsigned char img_QTIME;
    unsigned char img_MPEG;
    unsigned char img_MPEG2;
    unsigned char img_x826cf64;
    unsigned char img_WAVE;
    unsigned char img_AIFF;
    unsigned char img_x826cf78;
    unsigned char img_X509;
    unsigned char img_x826cf84;
    unsigned char tel_PREF;
    unsigned char tel_WORK;
    unsigned char tel_HOME;
    unsigned char tel_x826ce94;
    unsigned char tel_CELL;
    unsigned char tel_PAGER;
    unsigned char tel_x826cea8;
    unsigned char tel_MODEM;
    unsigned char tel_x826ceb4;
    unsigned char tel_VOICE;
    unsigned char tel_x826cec0;
    unsigned char tel_ISDN;
    unsigned char tel_VIDEO;
    unsigned char tel_x826ced4;
    unsigned char tel_MISSED;
    unsigned char tel_RECEIVED;
    unsigned char tel_DIALED;
    char padf02[0xf29 - 0xf02];
    unsigned char pref_x826ce78;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int GCFStruct_AppendStringListFV(void *list, const char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");

extern const char msg_parseResult[] __asm__("s_0826cde4");
extern const char msg_eventGcf[] __asm__("s_0826ce28");
extern const char id_param[] __asm__("s_0826ce70");
extern const char str_d826ce78[] __asm__("d_0826ce76+2");
extern const char str_PREF[] __asm__("s_0826ce7c");
extern const char str_WORK[] __asm__("s_0826ce84");
extern const char str_HOME[] __asm__("s_0826ce8c");
extern const char str_d826ce94[] __asm__("d_0826ce91+3");
extern const char str_CELL[] __asm__("s_0826ce98");
extern const char str_PAGER[] __asm__("s_0826cea0");
extern const char str_d826cea8[] __asm__("d_0826cea6+2");
extern const char str_MODEM[] __asm__("s_0826ceac");
extern const char str_d826ceb4[] __asm__("d_0826ceb2+2");
extern const char str_VOICE[] __asm__("s_0826ceb8");
extern const char str_d826cec0[] __asm__("d_0826cebe+2");
extern const char str_ISDN[] __asm__("s_0826cec4");
extern const char str_VIDEO[] __asm__("s_0826cecc");
extern const char str_d826ced4[] __asm__("d_0826ced2+2");
extern const char str_MISSED[] __asm__("s_0826ced8");
extern const char str_RECEIVED[] __asm__("s_0826cee0");
extern const char str_DIALED[] __asm__("s_0826ceec");
extern const char str_d826cef4[] __asm__("d_0826cef3+1");
extern const char str_INTL[] __asm__("s_0826cef8");
extern const char str_POSTAL[] __asm__("s_0826cf00");
extern const char str_PARCEL[] __asm__("s_0826cf08");
extern const char str_d826cf10[] __asm__("d_0826cf0f+1");
extern const char str_d826cf14[] __asm__("d_0826cf0f+5");
extern const char str_d826cf18[] __asm__("d_0826cf0f+9");
extern const char str_d826cf1c[] __asm__("d_0826cf0f+13");
extern const char str_d826cf20[] __asm__("d_0826cf0f+17");
extern const char str_d826cf24[] __asm__("d_0826cf0f+21");
extern const char str_d826cf28[] __asm__("d_0826cf0f+25");
extern const char str_PICT[] __asm__("s_0826cf2c");
extern const char str_TIFF[] __asm__("s_0826cf34");
extern const char str_d826cf3c[] __asm__("d_0826cf39+3");
extern const char str_d826cf40[] __asm__("d_0826cf39+7");
extern const char str_JPEG[] __asm__("s_0826cf44");
extern const char str_QTIME[] __asm__("s_0826cf4c");
extern const char str_MPEG[] __asm__("s_0826cf54");
extern const char str_MPEG2[] __asm__("s_0826cf5c");
extern const char str_d826cf64[] __asm__("d_0826cf62+2");
extern const char str_WAVE[] __asm__("s_0826cf68");
extern const char str_AIFF[] __asm__("s_0826cf70");
extern const char str_d826cf78[] __asm__("d_0826cf75+3");
extern const char str_X509[] __asm__("s_0826cf7c");
extern const char str_d826cf84[] __asm__("d_0826cf81+3");
extern const char str_UTF_8[] __asm__("s_0826cf88");
extern const char str_d826cf90[] __asm__("d_0826cf8e+2");
extern const char str_SHIFT_JIS[] __asm__("s_0826cf94");
extern const char str_ISO2022_JP[] __asm__("s_0826cfa0");
extern const char str_7BIT[] __asm__("s_0826cfac");
extern const char str_8BIT[] __asm__("s_0826cfb4");
extern const char str_QUOTED_PRINTABLE[] __asm__("s_0826cfbc");
extern const char str_BASE64[] __asm__("s_0826cfd0");
extern const char str_d826cfd8[] __asm__("d_0826cfd7+1");
extern const char str_AppleLink[] __asm__("s_0826cfdc");
extern const char str_ATTMail[] __asm__("s_0826cfe8");
extern const char str_d826cff0[] __asm__("d_0826cff0");
extern const char str_eWorld[] __asm__("s_0826cff4");
extern const char str_INTERNET[] __asm__("s_0826cffc");
extern const char str_IBMMail[] __asm__("s_0826d008");
extern const char str_MCIMail[] __asm__("s_0826d010");
extern const char str_POWERSHARE[] __asm__("s_0826d018");
extern const char str_PRODIGY[] __asm__("s_0826d024");
extern const char str_d826d02c[] __asm__("d_0826d02c");
extern const char str_X400[] __asm__("s_0826d030");

int DA_Append_VCProperty_ParamList(struct DataAccess *m, unsigned int type, int key, struct VCParseResult *res,
                                   void *gcf) __asm__("FUN_08067eb8");

int DA_Append_VCProperty_ParamList(struct DataAccess *m, unsigned int type, int key, struct VCParseResult *res,
                                   void *gcf)
{
    int ret = 0;
    void *list = 0;
    int tel = 0;
    int enc = 0;
    int img = 0;
    int email = 0;
    int adr = 0;
    int charset = 0;

    if (m == 0)
        ;
    else if (m->owner == 0)
        ret = 1;
    else if (res == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_parseResult);
    } else if (gcf == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_eventGcf);
    } else if (GCFStruct_InitListFV(&list, id_param) != 0)
        ret = 1;
    else {
        switch (key) {
        case 10:
            adr = 1;
            break;
        case 11:
            adr = 1;
            break;
        case 8:
            tel = 1;
            email = 1;
            break;
        case 6:
            img = 1;
            enc = 1;
            break;
        case 15:
            img = 1;
            enc = 1;
            break;
        case 19:
            img = 1;
            enc = 1;
            break;
        case 24:
            img = 1;
            enc = 1;
            break;
        case 5:
        case 9:
        case 37:
            tel = 1;
            break;
        default:
            if (res->pref_x826ce78 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826ce78) != 0)
                    ret = 1;
            }
            break;
        }
        if (tel == 1) {
            if (res->tel_PREF == 1) {
                if (GCFStruct_AppendStringListFV(list, str_PREF) != 0)
                    ret = 1;
            }
            if (res->tel_WORK == 1) {
                if (GCFStruct_AppendStringListFV(list, str_WORK) != 0)
                    ret = 1;
            }
            if (res->tel_HOME == 1) {
                if (GCFStruct_AppendStringListFV(list, str_HOME) != 0)
                    ret = 1;
            }
            if (res->tel_x826ce94 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826ce94) != 0)
                    ret = 1;
            }
            if (res->tel_CELL == 1) {
                if (GCFStruct_AppendStringListFV(list, str_CELL) != 0)
                    ret = 1;
            }
            if (res->tel_PAGER == 1) {
                if (GCFStruct_AppendStringListFV(list, str_PAGER) != 0)
                    ret = 1;
            }
            if (res->tel_x826cea8 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cea8) != 0)
                    ret = 1;
            }
            if (res->tel_MODEM == 1) {
                if (GCFStruct_AppendStringListFV(list, str_MODEM) != 0)
                    ret = 1;
            }
            if (res->tel_x826ceb4 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826ceb4) != 0)
                    ret = 1;
            }
            if (res->tel_VOICE == 1) {
                if (GCFStruct_AppendStringListFV(list, str_VOICE) != 0)
                    ret = 1;
            }
            if (res->tel_x826cec0 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cec0) != 0)
                    ret = 1;
            }
            if (res->tel_ISDN == 1) {
                if (GCFStruct_AppendStringListFV(list, str_ISDN) != 0)
                    ret = 1;
            }
            if (res->tel_VIDEO == 1) {
                if (GCFStruct_AppendStringListFV(list, str_VIDEO) != 0)
                    ret = 1;
            }
            if (res->tel_x826ced4 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826ced4) != 0)
                    ret = 1;
            }
            if (res->tel_MISSED == 1) {
                if (GCFStruct_AppendStringListFV(list, str_MISSED) != 0)
                    ret = 1;
            }
            if (res->tel_RECEIVED == 1) {
                if (GCFStruct_AppendStringListFV(list, str_RECEIVED) != 0)
                    ret = 1;
            }
            if (res->tel_DIALED == 1) {
                if (GCFStruct_AppendStringListFV(list, str_DIALED) != 0)
                    ret = 1;
            }
        }
        if (adr == 1) {
            if (res->adr_x826cef4 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cef4) != 0)
                    ret = 1;
            }
            if (res->adr_INTL == 1) {
                if (GCFStruct_AppendStringListFV(list, str_INTL) != 0)
                    ret = 1;
            }
            if (res->adr_POSTAL == 1) {
                if (GCFStruct_AppendStringListFV(list, str_POSTAL) != 0)
                    ret = 1;
            }
            if (res->adr_PARCEL == 1) {
                if (GCFStruct_AppendStringListFV(list, str_PARCEL) != 0)
                    ret = 1;
            }
            if (res->tel_HOME == 1) {
                if (GCFStruct_AppendStringListFV(list, str_HOME) != 0)
                    ret = 1;
            }
            if (res->tel_WORK == 1) {
                if (GCFStruct_AppendStringListFV(list, str_WORK) != 0)
                    ret = 1;
            }
        }
        if (img == 1) {
            if (res->img_x826cf10 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cf10) != 0)
                    ret = 1;
            }
            if (res->img_x826cf14 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cf14) != 0)
                    ret = 1;
            }
            if (res->img_x826cf18 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cf18) != 0)
                    ret = 1;
            }
            if (res->img_x826cf1c == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cf1c) != 0)
                    ret = 1;
            }
            if (res->img_x826cf20 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cf20) != 0)
                    ret = 1;
            }
            if (res->img_x826cf24 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cf24) != 0)
                    ret = 1;
            }
            if (res->img_x826cf28 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cf28) != 0)
                    ret = 1;
            }
            if (res->img_PICT == 1) {
                if (GCFStruct_AppendStringListFV(list, str_PICT) != 0)
                    ret = 1;
            }
            if (res->img_TIFF == 1) {
                if (GCFStruct_AppendStringListFV(list, str_TIFF) != 0)
                    ret = 1;
            }
            if (res->img_x826cf3c == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cf3c) != 0)
                    ret = 1;
            }
            if (res->img_x826cf40 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cf40) != 0)
                    ret = 1;
            }
            if (res->img_JPEG == 1) {
                if (GCFStruct_AppendStringListFV(list, str_JPEG) != 0)
                    ret = 1;
            }
            if (res->img_QTIME == 1) {
                if (GCFStruct_AppendStringListFV(list, str_QTIME) != 0)
                    ret = 1;
            }
            if (res->img_MPEG == 1) {
                if (GCFStruct_AppendStringListFV(list, str_MPEG) != 0)
                    ret = 1;
            }
            if (res->img_MPEG2 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_MPEG2) != 0)
                    ret = 1;
            }
            if (res->img_x826cf64 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cf64) != 0)
                    ret = 1;
            }
            if (res->img_WAVE == 1) {
                if (GCFStruct_AppendStringListFV(list, str_WAVE) != 0)
                    ret = 1;
            }
            if (res->img_AIFF == 1) {
                if (GCFStruct_AppendStringListFV(list, str_AIFF) != 0)
                    ret = 1;
            }
            if (res->img_x826cf78 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cf78) != 0)
                    ret = 1;
            }
            if (res->img_X509 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_X509) != 0)
                    ret = 1;
            }
            if (res->img_x826cf84 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cf84) != 0)
                    ret = 1;
            }
        }
        if (charset == 1) {
            if (res->charset_UTF_8 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_UTF_8) != 0)
                    ret = 1;
            }
            if (res->charset_x826cf90 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cf90) != 0)
                    ret = 1;
            }
            if (res->charset_SHIFT_JIS == 1) {
                if (GCFStruct_AppendStringListFV(list, str_SHIFT_JIS) != 0)
                    ret = 1;
            }
            if (res->charset_ISO2022_JP == 1) {
                if (GCFStruct_AppendStringListFV(list, str_ISO2022_JP) != 0)
                    ret = 1;
            }
        }
        if (enc == 1) {
            if (res->enc_7BIT == 1) {
                if (GCFStruct_AppendStringListFV(list, str_7BIT) != 0)
                    ret = 1;
            }
            if (res->enc_8BIT == 1) {
                if (GCFStruct_AppendStringListFV(list, str_8BIT) != 0)
                    ret = 1;
            }
            if (res->enc_QUOTED_PRINTABLE == 1) {
                if (GCFStruct_AppendStringListFV(list, str_QUOTED_PRINTABLE) != 0)
                    ret = 1;
            }
            if (res->enc_BASE64 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_BASE64) != 0)
                    ret = 1;
            }
        }
        if (email == 1) {
            if (res->email_x826cfd8 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cfd8) != 0)
                    ret = 1;
            }
            if (res->email_AppleLink == 1) {
                if (GCFStruct_AppendStringListFV(list, str_AppleLink) != 0)
                    ret = 1;
            }
            if (res->email_ATTMail == 1) {
                if (GCFStruct_AppendStringListFV(list, str_ATTMail) != 0)
                    ret = 1;
            }
            if (res->email_x826cff0 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826cff0) != 0)
                    ret = 1;
            }
            if (res->email_eWorld == 1) {
                if (GCFStruct_AppendStringListFV(list, str_eWorld) != 0)
                    ret = 1;
            }
            if (res->email_INTERNET == 1) {
                if (GCFStruct_AppendStringListFV(list, str_INTERNET) != 0)
                    ret = 1;
            }
            if (res->email_IBMMail == 1) {
                if (GCFStruct_AppendStringListFV(list, str_IBMMail) != 0)
                    ret = 1;
            }
            if (res->email_MCIMail == 1) {
                if (GCFStruct_AppendStringListFV(list, str_MCIMail) != 0)
                    ret = 1;
            }
            if (res->email_POWERSHARE == 1) {
                if (GCFStruct_AppendStringListFV(list, str_POWERSHARE) != 0)
                    ret = 1;
            }
            if (res->email_PRODIGY == 1) {
                if (GCFStruct_AppendStringListFV(list, str_PRODIGY) != 0)
                    ret = 1;
            }
            if (res->email_x826d02c == 1) {
                if (GCFStruct_AppendStringListFV(list, str_d826d02c) != 0)
                    ret = 1;
            }
            if (res->email_X400 == 1) {
                if (GCFStruct_AppendStringListFV(list, str_X400) != 0)
                    ret = 1;
            }
        }
        if (GCFStruct_AppendFV(gcf, list) != 0) {
            GCFStruct_FreeFV(list);
            ret = 1;
        }
    }
    return ret;
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN24CSPHAddressbookSARequestC1Ev=0x0908e434 _ZN24CSPHAddressbookSARequestD1Ev=0x0908e508 _ZN11SAIndexListC1Ei=0x08069378 _ZN11SAIndexListD1Ev=0x0804d504 _ZN8SAIdListC1Ei=0x0887d62c _ZN8SAIdListD1Ev=0x08788060 _ZN12SAStringListC1Ei=0x0806c468 _ZN12SAStringListD1Ev=0x0804d4b0 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7e5ec");
extern const char sourceFile[] __asm__("s_0998f4a8");
extern const char unknownRequest[] __asm__("s_09991424");

struct SAAddressEntry {
    int m_0[84];
};

struct SAIndexList {
    SAIndexList(int count);
    ~SAIndexList();
    SAIndexList &operator=(const SAIndexList &other) __asm__("FUN_080d6bd4");
    void append(const int &item) __asm__("FUN_0806bec8");

    int m_0[4];
};

struct SAIdList {
    SAIdList(int count);
    ~SAIdList();
    SAIdList &operator=(const SAIdList &other) __asm__("FUN_0887d848");
    void append(const unsigned long long &item) __asm__("FUN_08789b58");

    int m_0[5];
};

struct SAStringList {
    SAStringList(int count);
    ~SAStringList();
    SAStringList &operator=(const SAStringList &other) __asm__("FUN_080b1208");
    void append(const CHBString &item) __asm__("FUN_08064d54");

    int m_0[4];
};

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readAddressEntry(SAAddressEntry &value) __asm__("FUN_0908e8a0");
    void readLong(long long &value) __asm__("FUN_09052ae4");
    void readFloat(int &value) __asm__("FUN_09052b3c");
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readString(CHBString &value) __asm__("FUN_08703df4");
};

struct CSPHAddressbookSARequest {
    CSPHAddressbookSARequest();
    ~CSPHAddressbookSARequest();
    void send() __asm__("FUN_0908efb8");

    short m_0;
    short m_2;
    char m_pad4[4];
    SAAddressEntry m_8;
    long long m_344;
    SAAddressEntry m_352;
    int m_688;
    long long m_692;
    char m_pad700[4];
    int m_704;
    int m_708;
    long long m_712;
    int m_720;
    int m_724;
    int m_728;
    CHBString m_732;
    char m_pad736[4];
    SAIndexList m_740;
    int m_756;
    SAIdList m_760;
    SAStringList m_780;
    int m_796;
    int m_800;
    long long m_804;
    int m_812;
    int m_816;
    int m_820;
    CHBString m_824;
    char m_pad828[4];
    int m_832;
    CHBString m_836;
    CHBString m_840;
    CHBString m_844;
    int m_848;
    SAIdList m_852;
    char m_tail[4];
};

class CSPHAddressbookSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_0908efd8");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHAddressbookSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(2133, sourceFile);
    short type = stream->m_type;
    CSPHAddressbookSARequest request;
    CSPHAddressbookSARequest *message = &request;
    message->m_0 = id();
    message->m_2 = type;
    if (type == 1000) {
        stream->readAddressEntry(request.m_8);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1001) {
        stream->readLong(request.m_344);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1002) {
        stream->readAddressEntry(request.m_352);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readFloat(request.m_688);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1003) {
        stream->readLong(request.m_692);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1004) {
    } else if (type == 1005) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_704 = value;
        long long value1;
        stream->readLong(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_708 = value1;
    } else if (type == 1006) {
        stream->readLong(request.m_712);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_720 = value;
    } else if (type == 1007) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_724 = value;
        long long value1;
        stream->readLong(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_728 = value1;
    } else if (type == 1008) {
        stream->readString(request.m_732);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1009) {
    } else if (type == 1010) {
    } else if (type == 1011) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value;
        SAIndexList list(count);
        for (int i = 0; i < count; ++i) {
            long long item;
            stream->readLong(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(static_cast<int>(item));
        }
        request.m_740 = list;
    } else if (type == 1012) {
        stream->readFloat(request.m_756);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1013) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value;
        SAIdList list(count);
        for (int i = 0; i < count; ++i) {
            long long item;
            stream->readLong(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(static_cast<unsigned long long>(item));
        }
        request.m_760 = list;
    } else if (type == 1014) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value;
        SAStringList list(count);
        for (int i = 0; i < count; ++i) {
            CHBString item;
            stream->readString(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(static_cast<CHBString>(item));
        }
        request.m_780 = list;
    } else if (type == 1015) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_796 = value;
        long long value1;
        stream->readLong(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_800 = value1;
    } else if (type == 1016) {
        stream->readLong(request.m_804);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_812 = value;
    } else if (type == 1017) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_816 = value;
        long long value1;
        stream->readLong(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_820 = value1;
    } else if (type == 1018) {
        stream->readString(request.m_824);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1019) {
    } else if (type == 1020) {
    } else if (type == 1021) {
    } else if (type == 1022) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_832 = value;
    } else if (type == 1023) {
        stream->readString(request.m_836);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1024) {
        stream->readString(request.m_840);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1025) {
        stream->readString(request.m_844);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1026) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_848 = value;
    } else if (type == 1027) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value;
        SAIdList list(count);
        for (int i = 0; i < count; ++i) {
            long long item;
            stream->readLong(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(static_cast<unsigned long long>(item));
        }
        request.m_852 = list;
    } else if (type == 1028) {
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}

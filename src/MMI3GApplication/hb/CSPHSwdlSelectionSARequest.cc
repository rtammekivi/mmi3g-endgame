/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN26CSPHSwdlSelectionSARequestC1Ev=0x0910a350 _ZN26CSPHSwdlSelectionSARequestD1Ev=0x0910a3e0 _ZN15EncryptFileListC1Ei=0x08386b84 _ZN15EncryptFileListD1Ev=0x0835cd58 _ZN18CheckSignatureListC1Ei=0x081b5dbc _ZN18CheckSignatureListD1Ev=0x0808588c */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7fd0c");
extern const char sourceFile[] __asm__("s_099c68f8");
extern const char unknownRequest[] __asm__("s_099c8ae4");

struct EncryptFileList {
    EncryptFileList(int count);
    ~EncryptFileList();
    EncryptFileList &operator=(const EncryptFileList &other) __asm__("FUN_08444368");
    void append(const char &item) __asm__("FUN_0832bf24");

    int m_0[4];
};

struct CheckSignatureList {
    CheckSignatureList(int count);
    ~CheckSignatureList();
    CheckSignatureList &operator=(const CheckSignatureList &other) __asm__("FUN_08086194");
    void append(const unsigned char &item) __asm__("FUN_08066ae0");

    int m_0[4];
};

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readShort(short &value) __asm__("FUN_086fcf04");
    void readBool(int &value) __asm__("FUN_09052b3c");
    void readLong(long long &value) __asm__("FUN_09052ae4");
    void readString(CHBString &value) __asm__("FUN_08703df4");
    void readChar(signed char &value) __asm__("FUN_090c11e0");
};

struct CSPHSwdlSelectionSARequest {
    CSPHSwdlSelectionSARequest();
    ~CSPHSwdlSelectionSARequest();
    void send() __asm__("FUN_0910b9d4");

    short m_client;
    short m_type;
    char m_4[4];
    int m_setUserSwdlValue;
    int m_setGotFocusValue;
    char m_16[4];
    CHBString m_storeNfsIpAddressValue;
    CHBString m_storeNfsPathValue;
    int m_setMediumValue;
    int m_setReleaseValue;
    char m_36[4];
    int m_setInstallationTypeValue;
    char m_setTargetLanguageValue;
    char m_45[7];
    CHBString m_storeCifsServerValue;
    CHBString m_storeCifsPathValue;
    CHBString m_storeCifsUserValue;
    CHBString m_storeCifsPasswordValue;
    CHBString m_storeFsPathValue;
    char m_72[4];
    CHBString m_encryptFileValue;
    CHBString m_encryptFileValue2;
    EncryptFileList m_encryptFileValue3;
    CHBString m_checkSignatureValue;
    CheckSignatureList m_checkSignatureValue2;
    int m_checkSignatureValue3;
    int m_checkSignatureValue4;
    char m_128[4];
    int m_checkSingleFscValue;
    CHBString m_decryptFileValue;
    CHBString m_decryptFileValue2;
    EncryptFileList m_decryptFileValue3;
    char m_160[4];
    int m_setFinalizeTargetValue;
};

class CSPHSwdlSelectionSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_0910b9f4");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHSwdlSelectionSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(1309, sourceFile);
    short type = stream->m_type;
    CSPHSwdlSelectionSARequest request;
    CSPHSwdlSelectionSARequest *message = &request;
    message->m_client = id();
    message->m_type = type;
    if (type == 1000) {
        stream->readBool(request.m_setUserSwdlValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1001) {
        stream->readBool(request.m_setGotFocusValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1002) {
    } else if (type == 1003) {
        stream->readString(request.m_storeNfsIpAddressValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1004) {
        stream->readString(request.m_storeNfsPathValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1005) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setMediumValue = value;
    } else if (type == 1006) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setReleaseValue = value;
    } else if (type == 1007) {
    } else if (type == 1008) {
        stream->readBool(request.m_setInstallationTypeValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1009) {
        short value;
        stream->readShort(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setTargetLanguageValue = value;
    } else if (type == 1010) {
    } else if (type == 1011) {
    } else if (type == 1012) {
    } else if (type == 1013) {
    } else if (type == 1014) {
    } else if (type == 1015) {
    } else if (type == 1016) {
        stream->readString(request.m_storeCifsServerValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1017) {
        stream->readString(request.m_storeCifsPathValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1018) {
        stream->readString(request.m_storeCifsUserValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1019) {
        stream->readString(request.m_storeCifsPasswordValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1021) {
        stream->readString(request.m_storeFsPathValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1020) {
    } else if (type == 1022) {
        stream->readString(request.m_encryptFileValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readString(request.m_encryptFileValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value;
        EncryptFileList list(count);
        for (int i = 0; i < count; ++i) {
            signed char item;
            stream->readChar(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(static_cast<char>(item));
        }
        request.m_encryptFileValue3 = list;
    } else if (type == 1023) {
        stream->readString(request.m_checkSignatureValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        {
            int count = value;
            CheckSignatureList list(count);
            for (int i = 0; i < count; ++i) {
                short item;
                stream->readShort(item);
                if (lockStatus(&saLock) != -1)
                    return 0;
                list.append(static_cast<unsigned char>(item));
            }
            request.m_checkSignatureValue2 = list;
        }
        stream->readInt(request.m_checkSignatureValue3);
        if (lockStatus(&saLock) != -1)
            return 0;
        long long value2;
        stream->readLong(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_checkSignatureValue4 = value2;
    } else if (type == 1024) {
    } else if (type == 1025) {
        stream->readInt(request.m_checkSingleFscValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1027) {
        stream->readString(request.m_decryptFileValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readString(request.m_decryptFileValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value;
        EncryptFileList list(count);
        for (int i = 0; i < count; ++i) {
            signed char item;
            stream->readChar(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(static_cast<char>(item));
        }
        request.m_decryptFileValue3 = list;
    } else if (type == 1026) {
    } else if (type == 1028) {
    } else if (type == 1029) {
    } else if (type == 1030) {
    } else if (type == 1031) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setFinalizeTargetValue = value;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}

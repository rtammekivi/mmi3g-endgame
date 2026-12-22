/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CSwdlKeyDataC1Ev=0x086de010 _ZN12CSwdlKeyDataD1Ev=0x086de0a0 _ZN16CSwdlNameHistoryC1Eii=0x0860f394 _ZN16CSwdlNameHistoryD1Ev=0x0860caa4 */
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_imageTrace __asm__("d_09ce5534");
extern const CHBTraceInfo s_persistentTrace __asm__("d_09ce5704");
extern char s_imageNames[] __asm__("d_09ce54fc");
extern const char s_label[] __asm__("s_095c9ee8");
extern const char s_name[] __asm__("s_095c9ef0");
extern const char s_versionsFile[] __asm__("s_095c9e0c");
extern const char s_imageAdded[] __asm__("s_095ca194");
extern const char s_imageIgnored[] __asm__("s_095ca1b0");
extern const char s_updateData[] __asm__("s_095cc3ac");
extern const char s_infoFile[] __asm__("s_095cc090");
extern const char s_separator[] __asm__("d_095cc05c");
extern const char s_kindOne[] __asm__("d_095cc060");
extern const char s_kindZero[] __asm__("d_095cc064");

int numberOf(const CASWDLString &text) __asm__("FUN_08609d1c");
int findName(const CASWDLString &text, const CASWDLString &part, int from) __asm__("FUN_086e3724");
int findText(const CASWDLString &text, const CASWDLString &part, int from) __asm__("FUN_086e37c4");
CASWDLString part(const CASWDLString &text, int from, int size) __asm__("FUN_08609bb0");
CASWDLString join(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");
CASWDLString &appendText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609df0");
CASWDLString &appendNumber(CASWDLString &to, int number) __asm__("FUN_086e3a00");
int containsAt(const CASWDLString &text, const CASWDLString &part, int mode) __asm__("FUN_086e36d8");
int indexOfName(void *names, int number) __asm__("FUN_080af8b8");

int parseVersion(const CASWDLString &text, int) __asm__("FUN_086d1e54");
int versionOf(int, const char *text) __asm__("FUN_086d1ef0");
int versionOf(int, const char *text)
{
    if (!text)
        hbAssertFailed(288, s_versionsFile);
    while (*text) {
        CASWDLString line(text);
        if (findName(line, CASWDLString(s_label), 0) == 0)
            return parseVersion(line.mid(line.length() - 6), 0);
        text += strlen(text);
        text++;
    }
    return 0;
}

struct CSwdlKeyData {
    CSwdlKeyData();
    ~CSwdlKeyData();
    int read(int size, const void *source, int limit, char *text) __asm__("FUN_086ded08");
    int m_0[6];
};

const void *findKey(const char *source, const CASWDLString &name, const CASWDLString &label) __asm__("FUN_086d1ce4");
int readVersion(int, const char *source) __asm__("FUN_086d1fbc");
int readVersion(int id, const char *source)
{
    const void *key = findKey(source, CASWDLString(s_name), CASWDLString(s_label));
    if (!key)
        return 0;
    CSwdlKeyData data;
    char text[260];
    if (data.read(10, key, 256, text))
        return 0;
    return versionOf(id, text);
}

struct CSwdlImage {
    CASWDLString m_name;
    int m_size;
    int m_10;
    int m_position;
};

void appendImage(void *images, const CSwdlImage &image) __asm__("FUN_086d33dc");
void addImage(const CSwdlImage &image, void *images, int isForced) __asm__("FUN_086d33f4");
void addImage(const CSwdlImage &image, void *images, int isForced)
{
    CHBTrace trace(&s_imageTrace);
    if (indexOfName(s_imageNames, numberOf(image.m_name)) == -1 || isForced) {
        appendImage(images, image);
        if (trace.isEnabled(64))
            trace.debug(s_imageAdded, image.m_name.c_str(), image.m_size, image.m_position);
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_imageIgnored, image.m_name.c_str(), image.m_size, image.m_position);
    }
}

struct CSwdlDeviceInfo {
    CASWDLString name() const __asm__("FUN_08609eac");
    CASWDLString text() const __asm__("FUN_08609e88");
    int m_0[5];
    int m_first;
    int m_second;
};

struct CSwdlParts {
    CSwdlDeviceInfo *at(int index) __asm__("FUN_08610208");
    int count() __asm__("FUN_0860eae8");
};

struct CSwdlDevice {
    CASWDLString name() const __asm__("FUN_08609eac");
    int m_0[19];
    CSwdlParts m_parts;
};

CASWDLString deviceName(const CSwdlDevice *device) __asm__("FUN_08659c30");

struct CSwdlNames {
    CASWDLString &operator[](int index) __asm__("FUN_0860f880");
    int count() __asm__("FUN_0860cfc8");
    void clear() __asm__("FUN_08622adc");
    int m_0[7];
};

struct CSwdlNameHistory : CSwdlNames {
    CSwdlNameHistory(int, int);
    ~CSwdlNameHistory();
};

struct CSwdlDeviceTable {
    int count() __asm__("FUN_0860ead8");
    CSwdlDevice *at(int index) __asm__("FUN_08610820");
};

struct CSwdlDatabase {
    CSwdlDeviceTable *devices() __asm__("FUN_08676c88");
};

struct CSwdlSelection {
    void update(int isComplete) __asm__("FUN_086da44c");
    CASWDLString key(const CASWDLString &name, int kind, const CSwdlDeviceInfo *part) __asm__("FUN_086d8af8");
    int isKnown(const CASWDLString &device, const CASWDLString &part) __asm__("FUN_086d92a8");
    int isCurrent(CSwdlDevice *device, int key, int limit) __asm__("FUN_086d9ec8");
    int isAccepted(CSwdlDevice *device) __asm__("FUN_086d8fa0");
    int isPartCurrent(const CASWDLString &device, const CASWDLString &name, CSwdlDeviceInfo *part, int key, int limit)
        __asm__("FUN_086d94e4");
    int isUsed(CSwdlDevice *device, int) __asm__("FUN_086d9da0");
    void addUnused(CSwdlNames *names, CSwdlDevice *device) __asm__("FUN_086da3ec");
    void addDevices(CSwdlNames *names, CSwdlDevice *device) __asm__("FUN_086da338");
    void merge(CSwdlNames *from, CSwdlNames *to) __asm__("FUN_086da264");
    void store(CSwdlNames *names) __asm__("FUN_086d93ac");
    int m_0[9];
    CSwdlNames m_names;
    int m_40[4];
    CSwdlDatabase *m_database;
    int m_54[2];
    int m_isOpen;
};

void CSwdlSelection::update(int isComplete)
{
    CHBTrace trace(&s_persistentTrace);
    trace.info(s_updateData, isComplete);
    if (isComplete)
        m_names.clear();
    CSwdlNameHistory names(1, 1);
    CSwdlDeviceTable *devices = m_database->devices();
    int count = devices->count();
    for (int i = 0; i < count; i++) {
        CSwdlDevice *device = devices->at(i);
        if (!isUsed(device, 0))
            addUnused(&names, device);
        else
            addDevices(&names, device);
    }
    if (names.count() > 0) {
        merge(&names, &m_names);
        store(&m_names);
    }
}

int CSwdlSelection::isKnown(const CASWDLString &device, const CASWDLString &partName)
{
    CASWDLString wanted = join(join(device, CASWDLString(s_separator)), partName);
    for (short i = 0; i < m_names.count(); i++) {
        CASWDLString &name = m_names[i];
        int from = findText(name, CASWDLString(s_separator), 0);
        int at = findText(name, CASWDLString(s_separator), from + 1);
        if (!containsAt(wanted, part(name, 0, at), 1))
            return 1;
    }
    return 0;
}


int CSwdlSelection::isCurrent(CSwdlDevice *device, int key, int limit)
{
    if (!m_isOpen)
        hbAssertFailed(299, s_infoFile);
    if (isAccepted(device))
        return 1;
    CSwdlParts &parts = device->m_parts;
    unsigned short missing = 0;
    for (short i = 0; i < parts.count(); i++) {
        int isMissing = isPartCurrent(device->name(), deviceName(device), parts.at(i), key, limit) ^ 1;
        if (isMissing)
            missing++;
    }
    return missing == 0;
}


CASWDLString CSwdlSelection::key(const CASWDLString &name, int kind, const CSwdlDeviceInfo *info)
{
    CASWDLString result;
    int number;
    if (kind)
        number = info->m_second;
    else
        number = info->m_first;
    appendNumber(
        appendText(appendText(appendText(appendText(appendText(appendText(result, name), CASWDLString(s_separator)),
                                                    info->text()),
                                         CASWDLString(s_separator)),
                              CASWDLString(kind ? s_kindOne : s_kindZero)),
                   CASWDLString(s_separator)),
        number);
    return result;
}

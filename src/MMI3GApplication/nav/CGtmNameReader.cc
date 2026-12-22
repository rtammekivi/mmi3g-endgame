/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CGtmTextC1Ev=0x0821116c strncpy=0x0804b1ac */
extern "C" char *strncpy(char *to, const char *from, unsigned int size);

struct CGtmName {
    char m_name[128];
    int m_values[2];
};

class CGtmText {
public:
    CGtmText();
    const char *getText() __asm__("FUN_08e9d294");

private:
    int m_values[66];
};

class CGtmNameItem;

class CGtmNameList {
public:
    int getCount() __asm__("FUN_08206160");
    CGtmNameItem *getItem(int index) __asm__("FUN_082317cc");

private:
    int m_values[3];
};

int readNameId(CGtmNameItem *item, int *id) __asm__("FUN_08e9f1c4");
int readNameText(CGtmNameItem *item, CGtmText *text) __asm__("FUN_08e9fd60");

class CGtmNameReader {
public:
    void readValidNames(CGtmName *names) __asm__("FUN_082317e4");
    void readNames(CGtmName *names) __asm__("FUN_08231b1c");

private:
    int m_values[35];
    CGtmNameList m_names;
};

void CGtmNameReader::readValidNames(CGtmName *names)
{
    CGtmText text;
    for (int i = 0; i < m_names.getCount() && i <= 7; i++) {
        if (readNameId(m_names.getItem(i), &names[i].m_values[0]) && readNameText(m_names.getItem(i), &text)) {
            strncpy(names[i].m_name, text.getText(), sizeof(names[i].m_name));
            reinterpret_cast<int *>(&names[i])[33] = 0;
        }
    }
}

void CGtmNameReader::readNames(CGtmName *names)
{
    CGtmText text;
    for (int i = 0; i < m_names.getCount() && i <= 7; i++) {
        readNameId(m_names.getItem(i), &names[i].m_values[0]);
        readNameText(m_names.getItem(i), &text);
        strncpy(names[i].m_name, text.getText(), sizeof(names[i].m_name));
        reinterpret_cast<int *>(&names[i])[33] = 0;
    }
}

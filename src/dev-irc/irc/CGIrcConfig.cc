/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN11CGIrcConfigC1Ev=0x08067008 _ZN17CGIrcConfigValuesC1Ev=0x08066fbc _ZN17CGIrcConfigValues4hashEi=0x08067564 _ZN17CGIrcConfigValues8keyEqualEii=0x080675cc _ZTV17CGIrcConfigValues=0x08072660 _ZN19CHBStringDictionaryC2ERK9CHBStringj=0x08066dd4 _ZN9CHBStringC1EPKc=0x08068150 _ZN9CHBStringC1ERKS_=0x08068430 _ZN9CHBStringD1Ev=0x08067e04 _ZN13CGIrcTextFileC1EPKc=0x08046020 _ZN13CGIrcTextFileD1Ev=0x0804615c _Znwj=0x0806a470 _ZdlPv=0x0806a364 */
#include <new>
#include <stdio.h>
#include <string.h>

extern const char ircSourceFile[] __asm__("s_080726cc");

#include "CGIrcConfig.h"
#include "GIrcTypes.h"
#include "irc.h"

extern CHBString emptySection __asm__("d_080761fc");
int ircParseInt(const char *text) __asm__("FUN_08067a14");

void CGIrcConfig::section(const char *name)
{
    if (strlen(name) != 0)
        m_section.format("%s.", name);
    else
        m_section = emptySection;
}

void CGIrcConfig::dump()
{
    if (m_values) {
        CHBString name;
        CHBString value;
        for (HBHashNode *node = m_values->first(); node; node = m_values->next(node))
            printf("%s\t=\t%s\n", m_values->keyAt(node).c_str(), m_values->valueAt(node).c_str());
    }
}

CGIrcConfigValues::CGIrcConfigValues() : CHBStringDictionary(CHBString(""), 128) {}

CGIrcConfig::CGIrcConfig() : m_values(new CGIrcConfigValues)
{
    if (!m_values)
        hbAssertFailed(40, "CGIrcConfig.cpp");
}

int hbStringItemCopy(const CHBString &s)
{
    int item = 0;
    new (&item) CHBString(s);
    return item;
}

bool CHBStringDictionary::contains(const CHBString &key)
{
    return find(hbStringItem(key)) != 0;
}

CHBString &CHBStringDictionary::operator[](const CHBString &key)
{
    HBHashNode *node = find(hbStringItem(key));
    if (!node) {
        int value = hbStringItem(m_default);
        node = insert(hbStringItem(key), value);
    }
    return hbStringValue(0, valueOf(node));
}

int CHBStringDictionary::set(const CHBString &key, const CHBString &value)
{
    bool found = contains(key);
    (*this)[key] = value;
    return found ^ 1;
}

void CGIrcConfig::set(const char *name, const CHBString &value)
{
    CHBString key;
    key.format("%s%s", m_section.c_str(), name);
    (*m_values)[key] = value;
}

void CGIrcConfig::set(const char *name, int value)
{
    CHBString text;
    text.format("%d", value);
    set(name, text);
}

CHBString &CGIrcConfig::lookup(const char *name)
{
    CHBString key;
    key.format("%s%s", m_section.c_str(), name);
    return (*m_values)[key];
}

void CGIrcConfig::missing(const char *name)
{
    CHBString value(lookup(name));
    if (value.isEmpty()) {
        if (ircTraceLevel > 0)
            ircError("missing parameter %s%s\n", m_section.c_str(), name);
    } else if (ircTraceLevel > 0)
        ircError("wrong parameter %s%s = %s\n", m_section.c_str(), name, value.c_str());
}

int CGIrcConfig::value(const char *name, int fallback)
{
    const CHBString &text = lookup(name);
    if (text.length() != 0)
        return ircParseInt(text.c_str());
    return fallback;
}

void CGIrcConfig::load(const char *fileName)
{
    if (fileName) {
        CGIrcTextFile *file = new CGIrcTextFile(fileName);
        if (file) {
            if (!file->data())
                delete file;
            else {
                char key[256];
                char value[256];
                CHBString name;
                CHBString unused;
                key[0] = 0;
                value[0] = 0;
                while (file->nextEntry(key, value) == 0) {
                    if (key[0]) {
                        name = CHBString(key).trimmed();
                        if ((char)name.at(0) != '#')
                            m_values->set(name, CHBString(value).trimmed());
                    }
                }
                if (traceLevel() > 3)
                    dump();
                delete file;
            }
        }
    }
}

const CHBString &CGIrcConfig::value(const char *name, const CHBString &fallback)
{
    const CHBString &text = lookup(name);
    if (text.length() == 0)
        return fallback;
    return text;
}

unsigned int CGIrcConfigValues::hash(int key)
{
    const char *p = hbStringKey(0, key).c_str();
    int value = 0;
    while (*p)
        value = (value << 2) + value + *p++;
    return value;
}

int CGIrcConfigValues::keyEqual(int a, int b)
{
    return hbStringKey(0, a) == hbStringKey(0, b);
}

#ifndef CGIRCCONFIG_H
#define CGIRCCONFIG_H

#pragma interface

#include "CHBString.h"

struct HBHashNode;

class HBHashTable {
public:
    virtual unsigned int hash(int key);
    virtual int keyKind();
    virtual int keyEqual(int a, int b);
    virtual void releaseKey(int *key);
    virtual void releaseValue(int *value);
    virtual void retainKey(int *key);
    virtual void retainValue(int *value);
    virtual ~HBHashTable();
    HBHashNode *insert(int key, int value) __asm__("FUN_0806ba90");
    HBHashNode *find(int key) __asm__("FUN_0806bb04");
    HBHashNode *next(HBHashNode *node) __asm__("FUN_0806bb8c");
    HBHashNode *first() __asm__("FUN_0806bbe8");
    int &valueOf(HBHashNode *node) __asm__("FUN_0806bc24");

private:
    int m_4[10];
};

int hbStringItemCopy(const CHBString &s) __asm__("FUN_080670a4");
int hbStringItem(const CHBString &s) __asm__("FUN_080670c8");
CHBString &hbStringValue(CHBString *, int &item) __asm__("FUN_08066e10");
CHBString &hbStringKey(CHBString *, int &item) __asm__("FUN_08066e40");

class CHBStringDictionary : public HBHashTable {
public:
    CHBStringDictionary(const CHBString &fallback, unsigned int size) __asm__("FUN_08066dd4");
    CHBString &valueAt(HBHashNode *node) __asm__("FUN_08066e20");
    CHBString &keyAt(HBHashNode *node) __asm__("FUN_08066e50");
    bool contains(const CHBString &key) __asm__("FUN_080670d8");
    CHBString &operator[](const CHBString &key) __asm__("FUN_08067108");
    int set(const CHBString &key, const CHBString &value) __asm__("FUN_08067178");

protected:
    CHBString m_default;
};

class CGIrcConfigValues : public CHBStringDictionary {
public:
    CGIrcConfigValues();
    virtual unsigned int hash(int key);
    virtual int keyEqual(int a, int b);
    virtual ~CGIrcConfigValues();
};

class CGIrcConfig {
public:
    CGIrcConfig();
    void section(const char *name) __asm__("FUN_08066d80");
    void dump() __asm__("FUN_08066e70");
    void set(const char *name, const CHBString &value) __asm__("FUN_080671c4");
    void set(const char *name, int value) __asm__("FUN_08067224");
    CHBString &lookup(const char *name) __asm__("FUN_08067274");
    void missing(const char *name) __asm__("FUN_080672c4");
    int value(const char *name, int fallback) __asm__("FUN_08067348");
    int traceLevel() __asm__("FUN_08067384");
    void load(const char *fileName) __asm__("FUN_080673a0");
    int priority() __asm__("FUN_080674ec");
    const CHBString &value(const char *name, const CHBString &fallback) __asm__("FUN_08067520");
    int value(const CHBString &name, int fallback) __asm__("FUN_08067508");
    const CHBString &value(const CHBString &name, const CHBString &fallback) __asm__("FUN_0806754c");

private:
    CGIrcConfigValues *m_values;
    CHBString m_section;
};

#endif

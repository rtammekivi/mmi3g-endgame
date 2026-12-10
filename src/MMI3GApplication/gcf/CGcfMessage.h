#ifndef CGCFMESSAGE_H
#define CGCFMESSAGE_H

#pragma interface

#include "CHBString.h"
#include "CHBList.h"

struct GCFAddr {
    char *name;
    GCFAddr *sub;
};

struct GCFFV {
    GCFFV *next;
    char *name;
    int attribType;
    void *attrib;
    int valueType;
    char *value;
    void *typeDef;
};

struct GCFStruct {
    int type;
    int ctrl;
    int id;
    GCFAddr *dest;
    GCFAddr *src;
    char *name;
    GCFFV *params;
};

extern "C" {
int GCFStruct_Init(void **gcf) __asm__("FUN_080498bc");
int GCFStruct_FreeGCFStruct(GCFStruct *gcf) __asm__("FUN_0804ad68");
int GCFStruct_FreeGCFAddr(GCFAddr *addr) __asm__("FUN_0804c78c");
int GCFStruct_FreeFV(GCFFV *fv) __asm__("FUN_0804bc80");
int GCFStruct_AddGCFAddr(GCFAddr **addr, const char *name) __asm__("FUN_0804ca9c");
int GCFStruct_GetInteger(GCFStruct *gcf, const char *name, int **value) __asm__("FUN_0804cd3c");
int GCFStruct_GetString(GCFStruct *gcf, const char *name, char **value) __asm__("FUN_0804b874");
int GCFStruct_GetIdentifier(GCFStruct *gcf, const char *name, char **value) __asm__("FUN_0804beb0");
int GCFStruct_GetNextFV4Name(GCFFV *fv, const char *name, GCFFV **found) __asm__("FUN_0804a3c8");
int GCFStruct_InitListFV(GCFFV **fv, const char *name) __asm__("FUN_0804c08c");
int GCFStruct_AppendFV(GCFStruct *gcf, GCFFV *fv) __asm__("FUN_08049b78");
int GCFStruct_AppendIdentFV(GCFStruct *gcf, const char *name, const char *value) __asm__("FUN_0804ac34");
int GCFStruct_AppendStringFV(GCFStruct *gcf, const char *name, const char *value) __asm__("FUN_08048c60");
int GCFStruct_AppendIntFV(GCFStruct *gcf, const char *name, int value) __asm__("FUN_08049964");
int GCFStruct_AppendIdentListFV(GCFFV *list, const char *value) __asm__("FUN_08049f84");
int GCFStruct_AppendStringListFV(GCFFV *list, const char *value) __asm__("FUN_08049034");
int GCFStruct_AppendIntListFV(GCFFV *list, int value) __asm__("FUN_0804c9bc");
}

class CGcfEnum {
public:
    virtual ~CGcfEnum();
    virtual int fromString(const CHBString &s);
    virtual CHBString toString() const;
};

class CGcfStringList {
public:
    virtual ~CGcfStringList();
    virtual CHBString at(int i) const;
    virtual void append(const CHBString &s);
    virtual int count() const;
    virtual void clear();
};

template <> const int &CHBList<int>::operator[](int i) const;
template <> void CHBList<int>::append(const int &value);
template <> void CHBList<int>::resize(int n, const int &fill);
template <> CHBList<CHBString>::CHBList();
template <> CHBList<CHBString>::~CHBList();
template <> const CHBString &CHBList<CHBString>::operator[](int i) const;
template <> void CHBList<CHBString>::append(const CHBString &value);
template <> void CHBList<CHBString>::clear();
template <> void CHBList<CHBList<CHBString> >::append(const CHBList<CHBString> &value);
template <> void CHBList<CHBList<CHBString> >::clear();

class CGcfMessage {
public:
    CGcfMessage();
    CGcfMessage(GCFStruct *gcf);
    virtual ~CGcfMessage();
    void *operator new(unsigned size) throw();
    int getInt(const char *name, int *value) __asm__("FUN_08f71190");
    int getString(const char *name, CHBString *value) __asm__("FUN_08f711dc");
    int getEnum(const char *name, CGcfEnum *value) __asm__("FUN_08f71230");
    int fillIdentList(GCFFV *fv, CGcfStringList *list) __asm__("FUN_08f712a0");
    int getIdentList(const char *name, CGcfStringList *list) __asm__("FUN_08f71310");
    int getId(int *ok) __asm__("FUN_08f7136c");
    CHBString getName(int *ok) __asm__("FUN_08f71390");
    CHBString getSource(int *ok) __asm__("FUN_08f713d0");
    int getType(int *ok) __asm__("FUN_08f71418");
    int create() __asm__("FUN_08f7143c");
    bool isValid() const __asm__("FUN_08f71710");
    GCFStruct *gcf() const __asm__("FUN_08f71726");
    int setAddr(const CHBString &name, GCFAddr **addr) __asm__("FUN_08f7147c");
    int setDest(const CHBString &name) __asm__("FUN_08f714d8");
    int setSource(const CHBString &name) __asm__("FUN_08f714f0");
    int setType(const int &type) __asm__("FUN_08f71508");
    int setId(int id) __asm__("FUN_08f71538");
    int setIdentList(const char *name, CGcfStringList *list) __asm__("FUN_08f71568");
    int setEnum(const char *name, const CGcfEnum *value) __asm__("FUN_08f7161c");
    int setString(const char *name, const CHBString &value) __asm__("FUN_08f71680");
    int setInt(const char *name, const int &value) __asm__("FUN_08f716c8");
    int makeIntList(GCFFV **fv, const char *name, const CHBList<int> &list) __asm__("FUN_08f71738");
    int setIntList(const char *name, const CHBList<int> &list) __asm__("FUN_08f717a8");
    int makeStringList(GCFFV **fv, const char *name, const CHBList<CHBString> &list) __asm__("FUN_08f71814");
    int setStringList(const char *name, const CHBList<CHBString> &list) __asm__("FUN_08f71888");
    int fillStringList(GCFFV *fv, CHBList<CHBString> *list) __asm__("FUN_08f718f4");
    int getStringList(const char *name, CHBList<CHBString> *list) __asm__("FUN_08f71964");
    int fillIntList(GCFFV *fv, CHBList<int> *list) __asm__("FUN_08f719c0");
    int getIntList(const char *name, CHBList<int> *list) __asm__("FUN_08f71a28");
    int getStringLists(const char *name, CHBList<CHBList<CHBString> > *lists) __asm__("FUN_08f71a84");

    GCFStruct *m_gcf;
    int m_borrowed;
};

#endif

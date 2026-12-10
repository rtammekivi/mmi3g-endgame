/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV11CGcfMessage=0x09931fb8 _ZN11CGcfMessageD1Ev=0x08f71128 _ZN11CGcfMessageD0Ev=0x08f71154 _ZdlPv=0x0807e414 _ZNK7CHBListIiEixEi=0x080a0610 _ZN7CHBListIiE6appendERKi=0x0806dfe8 _ZN7CHBListIiE6resizeEiRKi=0x0806de7c _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListIS_I9CHBStringEE6appendERKS1_=0x0858cbb8 _ZN7CHBListIS_I9CHBStringEE5clearEv=0x08646378 */
#include "CHBString.h"
#include "CGcfMessage.h"

CGcfMessage::~CGcfMessage()
{
    if (m_borrowed == 0 && m_gcf != 0)
        GCFStruct_FreeGCFStruct(m_gcf);
}

int CGcfMessage::getInt(const char *name, int *value)
{
    int *p = 0;
    int a = m_gcf == 0;
    int b = name == 0;
    if (a | b)
        goto bad;
    if (value == 0) {
bad:
        return 0;
    }
    if (GCFStruct_GetInteger(m_gcf, name, &p) != 0)
        return 0;
    *value = *p;
    return 1;
}

int CGcfMessage::getString(const char *name, CHBString *value)
{
    char *p = 0;
    int a = m_gcf == 0;
    int b = name == 0;
    if (a | b)
        goto bad;
    if (value == 0) {
bad:
        return 0;
    }
    if (GCFStruct_GetString(m_gcf, name, &p) != 0)
        return 0;
    *value = p;
    return 1;
}

int CGcfMessage::getEnum(const char *name, CGcfEnum *value)
{
    char *p = 0;
    int a = m_gcf == 0;
    int b = name == 0;
    if (a | b)
        goto bad;
    if (value == 0) {
bad:
        return 0;
    }
    if (GCFStruct_GetIdentifier(m_gcf, name, &p) != 0)
        return 0;
    return value->fromString(CHBString(p));
}

int CGcfMessage::fillIdentList(GCFFV *fv, CGcfStringList *list)
{
    if (fv == 0 || fv->valueType != 5)
        return 0;
    for (GCFFV *e = (GCFFV *)fv->value; e != 0; e = e->next) {
        if (e->valueType != 1) {
            list->clear();
            return 0;
        }
        list->append(CHBString(e->value));
    }
    return 1;
}

int CGcfMessage::getIdentList(const char *name, CGcfStringList *list)
{
    int ok = (m_gcf != 0) & (name != 0);
    if (ok) {
        if (list != 0) {
            GCFFV *fv = 0;
            if (GCFStruct_GetNextFV4Name(m_gcf->params, name, &fv) == 0)
                return fillIdentList(fv, list);
        }
    }
    return 0;
}

int CGcfMessage::getId(int *ok)
{
    int found = 0;
    int id = 0;
    if (m_gcf != 0) {
        id = m_gcf->id;
        found = 1;
    }
    if (ok != 0)
        *ok = found;
    return id;
}

CHBString CGcfMessage::getName(int *ok)
{
    int found = 0;
    CHBString name;
    if (m_gcf != 0) {
        name = m_gcf->name;
        found = 1;
    }
    if (ok != 0)
        *ok = found;
    return name;
}

CHBString CGcfMessage::getSource(int *ok)
{
    int found = 0;
    CHBString name;
    if (m_gcf != 0 && m_gcf->src != 0) {
        name = m_gcf->src->name;
        found = 1;
    }
    if (ok != 0)
        *ok = found;
    return name;
}

int CGcfMessage::getType(int *ok)
{
    int found = 0;
    int type = 0;
    if (m_gcf != 0) {
        type = m_gcf->type;
        found = 1;
    }
    if (ok != 0)
        *ok = found;
    return type;
}

int CGcfMessage::create()
{
    if (m_borrowed == 1)
        return 0;
    if (m_gcf != 0)
        return 1;
    int rc = GCFStruct_Init((void **)&m_gcf);
    if (rc != 0)
        return 0;
    m_gcf->id = rc;
    m_gcf->type = rc;
    return 1;
}

int CGcfMessage::setAddr(const CHBString &name, GCFAddr **addr)
{
    if (create() == 1 && addr != 0) {
        if (*addr != 0 && GCFStruct_FreeGCFAddr(*addr) != 0)
            return 0;
        if (GCFStruct_AddGCFAddr(addr, name.c_str()) == 0)
            return 1;
        *addr = 0;
    }
    return 0;
}

int CGcfMessage::setType(const int &type)
{
    if (create() != 1)
        return 0;
    m_gcf->type = type;
    return 1;
}

int CGcfMessage::setId(int id)
{
    if (create() != 1)
        return 0;
    m_gcf->id = id;
    return 1;
}

int CGcfMessage::setIdentList(const char *name, CGcfStringList *list)
{
    if (create() == 1 && name != 0) {
        GCFFV *fv = 0;
        if (GCFStruct_InitListFV(&fv, name) == 0) {
            int i = 0;
            while (i < list->count()) {
                int rc = GCFStruct_AppendIdentListFV(fv, list->at(i).c_str());
                if (rc != 0)
                    goto fail;
                i++;
            }
            if (GCFStruct_AppendFV(m_gcf, fv) == 0)
                return 1;
        }
fail:
        if (fv != 0)
            GCFStruct_FreeFV(fv);
    }
    return 0;
}

int CGcfMessage::setEnum(const char *name, const CGcfEnum *value)
{
    if (create() == 1 && name != 0) {
        int rc = GCFStruct_AppendIdentFV(m_gcf, name, value->toString().c_str());
        if (rc == 0)
            return 1;
    }
    return 0;
}

int CGcfMessage::setString(const char *name, const CHBString &value)
{
    if (create() == 1 && name != 0 && GCFStruct_AppendStringFV(m_gcf, name, value.c_str()) == 0)
        return 1;
    return 0;
}

int CGcfMessage::setInt(const char *name, const int &value)
{
    if (create() == 1 && name != 0 && GCFStruct_AppendIntFV(m_gcf, name, value) == 0)
        return 1;
    return 0;
}

int CGcfMessage::makeIntList(GCFFV **fv, const char *name, const CHBList<int> &list)
{
    if (GCFStruct_InitListFV(fv, name) != 0)
        return 0;
    for (int i = 0; i < list.count(); i++) {
        if (GCFStruct_AppendIntListFV(*fv, list[i]) != 0)
            goto fail;
    }
    return 1;
fail:
    GCFStruct_FreeFV(*fv);
    return 0;
}

int CGcfMessage::setIntList(const char *name, const CHBList<int> &list)
{
    if (create() == 1 && name != 0) {
        GCFFV *fv = 0;
        if (makeIntList(&fv, name, list) == 1) {
            if (GCFStruct_AppendFV(m_gcf, fv) == 0)
                return 1;
            GCFStruct_FreeFV(fv);
        }
    }
    return 0;
}

int CGcfMessage::makeStringList(GCFFV **fv, const char *name, const CHBList<CHBString> &list)
{
    if (GCFStruct_InitListFV(fv, name) != 0)
        return 0;
    for (int i = 0; i < list.count(); i++) {
        if (GCFStruct_AppendStringListFV(*fv, list[i].c_str()) != 0)
            goto fail;
    }
    return 1;
fail:
    GCFStruct_FreeFV(*fv);
    return 0;
}

int CGcfMessage::setStringList(const char *name, const CHBList<CHBString> &list)
{
    if (create() == 1 && name != 0) {
        GCFFV *fv = 0;
        if (makeStringList(&fv, name, list) == 1) {
            if (GCFStruct_AppendFV(m_gcf, fv) == 0)
                return 1;
            GCFStruct_FreeFV(fv);
        }
    }
    return 0;
}

int CGcfMessage::fillStringList(GCFFV *fv, CHBList<CHBString> *list)
{
    if (fv == 0 || fv->valueType != 5)
        return 0;
    for (GCFFV *e = (GCFFV *)fv->value; e != 0; e = e->next) {
        if (e->valueType != 2) {
            list->clear();
            return 0;
        }
        list->append(CHBString(e->value));
    }
    return 1;
}

int CGcfMessage::getStringList(const char *name, CHBList<CHBString> *list)
{
    int ok = (m_gcf != 0) & (name != 0);
    if (ok) {
        if (list != 0) {
            GCFFV *fv = 0;
            if (GCFStruct_GetNextFV4Name(m_gcf->params, name, &fv) == 0)
                return fillStringList(fv, list);
        }
    }
    return 0;
}

int CGcfMessage::fillIntList(GCFFV *fv, CHBList<int> *list)
{
    if (fv == 0 || fv->valueType != 5)
        return 0;
    for (GCFFV *e = (GCFFV *)fv->value; e != 0; e = e->next) {
        if (e->valueType != 3) {
            list->resize(0, 0);
            return 0;
        }
        list->append((int)e->value);
    }
    return 1;
}

int CGcfMessage::getIntList(const char *name, CHBList<int> *list)
{
    int ok = (m_gcf != 0) & (name != 0);
    if (ok) {
        if (list != 0) {
            GCFFV *fv = 0;
            if (GCFStruct_GetNextFV4Name(m_gcf->params, name, &fv) == 0)
                return fillIntList(fv, list);
        }
    }
    return 0;
}

int CGcfMessage::getStringLists(const char *name, CHBList<CHBList<CHBString> > *lists)
{
    int ok = (m_gcf != 0) & (name != 0);
    if (ok) {
        if (lists != 0) {
            GCFFV *fv = 0;
            if (GCFStruct_GetNextFV4Name(m_gcf->params, name, &fv) != 0)
                return 0;
            if (fv->valueType != 5)
                return 0;
            for (GCFFV *e = (GCFFV *)fv->value; e != 0; e = e->next) {
                CHBList<CHBString> list;
                if (fillStringList(e, &list) != 1) {
                    lists->clear();
                    return 0;
                }
                lists->append(list);
            }
            return 1;
        }
    }
    return 0;
}

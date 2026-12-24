/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/isdb */
#pragma interface

#include "CLwtLitAccess.h"

struct SLwtFoundName {
    char m_name[120];
    char m_phoneme[240];
    char m_location[16];
    int m_isUnlocated;
};

struct SLwtFoundRow {
    enum { PositionlessShift = 31 };

    int isPositionless() const { return m_state >> PositionlessShift; }

    int m_0[511];
    unsigned m_state;
    int m_2048[7];
    int m_identifier;
    int m_2080;
    unsigned short m_alternativeIdentifier;
};

class CLwtDetailReply {
public:
    void add(const void *part, unsigned size) __asm__("FUN_0938b4f8");
};

const char *getRowName(const SLwtFoundRow *row) __asm__("FUN_0822c3dc");
const char *getRowPhone(const SLwtFoundRow *row) __asm__("FUN_08ccaf60");
int copyLitText(char *target, const char *source, int size) __asm__("FUN_08cd01ec");

extern const int g_navConfiguration[] __asm__("d_098749ac");

enum { IdentifierMode = 7, NameSize = 120 };

static inline const SLwtFoundRow *getFoundRow()
{
    return (const SLwtFoundRow *)getLwtLitAccess()->getIterator();
}

static inline int openFoundName(const SLwtFoundName &name)
{
    return getLwtLitAccess()->position((const CISLitLocation *)name.m_location, 0, 0);
}

class CLwtDetailPart {
protected:
    int m_0;
    int m_size;
    int m_head;
};

class CLwtIdentifierDetail : private CLwtDetailPart {
public:
    int write(const SLwtFoundName &name, CLwtDetailReply *reply) __asm__("FUN_0938a040");

private:
    int m_identifier;
};

class CLwtConfiguredIdentifierDetail : private CLwtDetailPart {
public:
    int write(const SLwtFoundName &name, CLwtDetailReply *reply) __asm__("FUN_0938a16c");

private:
    enum { Alternative = 1, Regular = 2 };

    int m_identifier;
};

class CLwtNameDetail : private CLwtDetailPart {
public:
    int write(const SLwtFoundName &name, CLwtDetailReply *reply) __asm__("FUN_0938a2d4");

private:
    char m_name[NameSize];
};

class CLwtPhoneDetail : private CLwtDetailPart {
public:
    int write(const SLwtFoundName &name, CLwtDetailReply *reply) __asm__("FUN_0938a4fc");

private:
    void addPhone(CLwtDetailReply *reply, const char *phone) __asm__("FUN_0938a474");
};

class CLwtPositionFlagDetail : private CLwtDetailPart {
public:
    int write(const SLwtFoundName &name, CLwtDetailReply *reply) __asm__("FUN_0938a66c");
};

class CLwtRowDetail : private CLwtDetailPart {
public:
    int write(const SLwtFoundName &name, CLwtDetailReply *reply) __asm__("FUN_0938a778");

private:
    int m_identifier;
};

int CLwtIdentifierDetail::write(const SLwtFoundName &name, CLwtDetailReply *reply)
{
    int isWritten = 0;
    if (!name.m_isUnlocated) {
        if (openFoundName(name)) {
            m_identifier = getFoundRow()->m_identifier;
            reply->add(&m_head, m_size);
            isWritten = 1;
        }
    }
    return isWritten;
}

int CLwtConfiguredIdentifierDetail::write(const SLwtFoundName &name, CLwtDetailReply *reply)
{
    int isWritten = 0;
    if (!name.m_isUnlocated) {
        if (openFoundName(name)) {
            int mode = g_navConfiguration[IdentifierMode];
            if (mode == Alternative)
                m_identifier = getFoundRow()->m_alternativeIdentifier;
            else if (mode == Regular)
                m_identifier = getFoundRow()->m_identifier;
            else
                m_identifier = 0;
            reply->add(&m_head, m_size);
            isWritten = 1;
        }
    }
    return isWritten;
}

int CLwtNameDetail::write(const SLwtFoundName &name, CLwtDetailReply *reply)
{
    int isWritten = 0;
    if (!name.m_isUnlocated) {
        if (openFoundName(name)) {
            copyLitText(m_name, getRowName(getFoundRow()), NameSize);
            reply->add(&m_head, m_size);
            isWritten = 1;
        }
    }
    return isWritten;
}

int CLwtPhoneDetail::write(const SLwtFoundName &name, CLwtDetailReply *reply)
{
    int isWritten = 0;
    if (!name.m_isUnlocated) {
        if (openFoundName(name)) {
            addPhone(reply, getRowPhone(getFoundRow()));
            isWritten = 1;
        }
    }
    return isWritten;
}

int CLwtPositionFlagDetail::write(const SLwtFoundName &name, CLwtDetailReply *reply)
{
    int isWritten = 0;
    if (!name.m_isUnlocated) {
        if (openFoundName(name)) {
            if (getFoundRow()->isPositionless() != 1) {
                reply->add(&m_head, m_size);
                isWritten = 1;
            }
        }
    }
    return isWritten;
}

int CLwtRowDetail::write(const SLwtFoundName &name, CLwtDetailReply *reply)
{
    int isWritten = 0;
    if (!name.m_isUnlocated) {
        if (openFoundName(name)) {
            m_identifier = getFoundRow()->m_identifier;
            reply->add(&m_head, m_size);
            isWritten = 1;
        }
    }
    return isWritten;
}

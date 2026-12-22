/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CNavLocationList {
};

class CNavMessageStream {
public:
    void read(CNavLocationList *list, int flags) __asm__("FUN_08df07d4");
};

class CNavLocationListMessage {
public:
    int readFromStream(CNavMessageStream &stream) __asm__("FUN_08e3a504");

private:
    char m_message[68];
    CNavLocationList m_list;
};

int CNavLocationListMessage::readFromStream(CNavMessageStream &stream)
{
    stream.read(&m_list, 0);
    return 1;
}

class CNavContainerReader {
public:
    void read() __asm__("FUN_08e3efec");
    void readContainer() __asm__("FUN_08e3f09c");
};

void CNavContainerReader::readContainer()
{
    read();
}

void navStreamPrepare() __asm__("FUN_08e5a0a6");

void navStreamPrepare()
{
}

class CGMOSTSubSystemNotification {
public:
    void enable(int mode) __asm__("FUN_08dde64c");
};

class CGMOSTSubSystemClient {
public:
    void enableNotification() __asm__("FUN_08dd4b48");

private:
    char m_client[1332];
    CGMOSTSubSystemNotification m_notification;
};

void CGMOSTSubSystemClient::enableNotification()
{
    m_notification.enable(0);
}

class CNavGeoList {
public:
    void clear() __asm__("FUN_08e94860");
};

class CNavGeoSearch {
public:
    void clearList() __asm__("FUN_08e91f78");

private:
    char m_search[568];
    CNavGeoList m_list;
};

void CNavGeoSearch::clearList()
{
    m_list.clear();
}

int isAltitudeValid(int, const int &altitude) __asm__("FUN_08e24210");

int isAltitudeValid(int, const int &altitude)
{
    return altitude != 32767;
}

class CRGManeuverPhase {
public:
    void setNext(CRGManeuverPhase *next) __asm__("FUN_08f33fa4");

private:
    char m_phase[32];
    CRGManeuverPhase *m_next;
};

void CRGManeuverPhase::setNext(CRGManeuverPhase *next)
{
    m_next = next;
}

extern int navDebugFlags __asm__("d_09c90bc0");

int enableNavDebugFlags(int flags) __asm__("FUN_082621d4");

int enableNavDebugFlags(int flags)
{
    navDebugFlags |= flags;
    return 1;
}

struct SRGLinkAttributes {
    int isFirstDirectionOnly() const __asm__("FUN_08287078");
    int isSecondDirectionOnly() const __asm__("FUN_0828709c");

    unsigned m_flags;
};

int SRGLinkAttributes::isFirstDirectionOnly() const
{
    return (m_flags & 0xc0000) == 0x40000;
}

int SRGLinkAttributes::isSecondDirectionOnly() const
{
    return (m_flags & 0xc0000) == 0x80000;
}

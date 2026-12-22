/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CEngineJobQueue {
public:
    void cancel() __asm__("FUN_08227b98");
};

class CEngineTimer {
public:
    void stop() __asm__("FUN_08ebbbac");
};

class CWhereAmIEngineJobs {
public:
    void cancel() __asm__("FUN_0820dd64");

private:
    char m_requests[6620];
    CEngineJobQueue m_queue;
};

class CWhereAmIEngineControl : public CWhereAmIEngineJobs {
public:
    void cancel() __asm__("FUN_0820dd80");

private:
    char m_state[63];
    CEngineTimer m_timer;
};

void CWhereAmIEngineJobs::cancel()
{
    m_queue.cancel();
}

void CWhereAmIEngineControl::cancel()
{
    m_timer.stop();
    CWhereAmIEngineJobs::cancel();
}

class CReorderTripDefinitionEngineJobs {
public:
    void cancel() __asm__("FUN_0821a2e4");

private:
    char m_requests[3116];
    CEngineJobQueue m_queue;
};

class CReorderTripDefinitionEngineControl : public CReorderTripDefinitionEngineJobs {
public:
    void cancel() __asm__("FUN_0821a300");

private:
    char m_state[63];
    CEngineTimer m_timer;
};

void CReorderTripDefinitionEngineJobs::cancel()
{
    m_queue.cancel();
}

void CReorderTripDefinitionEngineControl::cancel()
{
    m_timer.stop();
    CReorderTripDefinitionEngineJobs::cancel();
}

class CPoiOnRouteEngineJobs {
public:
    void cancel() __asm__("FUN_0821bc28");

private:
    char m_requests[47276];
    CEngineJobQueue m_queue;
};

class CPoiOnRouteEngineControl : public CPoiOnRouteEngineJobs {
public:
    void cancel() __asm__("FUN_0821bc44");

private:
    char m_state[63];
    CEngineTimer m_timer;
};

void CPoiOnRouteEngineJobs::cancel()
{
    m_queue.cancel();
}

void CPoiOnRouteEngineControl::cancel()
{
    m_timer.stop();
    CPoiOnRouteEngineJobs::cancel();
}

class CDestinationOnRouteEngineJobs {
public:
    void cancel() __asm__("FUN_0821cd78");

private:
    char m_requests[9988];
    CEngineJobQueue m_queue;
};

class CDestinationOnRouteEngineControl : public CDestinationOnRouteEngineJobs {
public:
    void cancel() __asm__("FUN_0821cd94");

private:
    char m_state[63];
    CEngineTimer m_timer;
};

void CDestinationOnRouteEngineJobs::cancel()
{
    m_queue.cancel();
}

void CDestinationOnRouteEngineControl::cancel()
{
    m_timer.stop();
    CDestinationOnRouteEngineJobs::cancel();
}

class CManeuverListEngineJobs {
public:
    void cancel() __asm__("FUN_0821f180");

private:
    char m_requests[100180];
    CEngineJobQueue m_queue;
};

class CManeuverListEngineControl : public CManeuverListEngineJobs {
public:
    void cancel() __asm__("FUN_0821f19c");

private:
    char m_state[63];
    CEngineTimer m_timer;
};

void CManeuverListEngineJobs::cancel()
{
    m_queue.cancel();
}

void CManeuverListEngineControl::cancel()
{
    m_timer.stop();
    CManeuverListEngineJobs::cancel();
}

class CRouteListEngineJobs {
public:
    void cancel() __asm__("FUN_08223294");

private:
    char m_requests[14088];
    CEngineJobQueue m_queue;
};

class CRouteListEngineControl : public CRouteListEngineJobs {
public:
    void cancel() __asm__("FUN_082232b0");

private:
    char m_state[63];
    CEngineTimer m_timer;
};

void CRouteListEngineJobs::cancel()
{
    m_queue.cancel();
}

void CRouteListEngineControl::cancel()
{
    m_timer.stop();
    CRouteListEngineJobs::cancel();
}

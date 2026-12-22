/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN11CRouteTraceD1Ev=0x08289ae4 _ZN23CLocationDescriptorListD1Ev=0x08e9e294 _ZN17CSegmentCollectorD1Ev=0x082c16f4 _ZN15CManeuverBufferD1Ev=0x0821f614 _ZN20CManeuverCalculationD1Ev=0x082c6f4c _ZN15CManeuverResultD1Ev=0x082c4844 _ZN26CMultipleManeuverCollectorD1Ev=0x082c487c */
#pragma interface

class CRouteTrace {
public:
    ~CRouteTrace();

private:
    char m_trace[504];
};

class CLocationDescriptorList {
public:
    ~CLocationDescriptorList();

private:
    char m_descriptors[504];
};

class CSegmentCollector {
public:
    ~CSegmentCollector();

private:
    char m_segments[1048];
    CLocationDescriptorList m_descriptors;
    CRouteTrace m_trace;
};

class CManeuverBuffer {
public:
    ~CManeuverBuffer();

private:
    char m_buffer[3036];
};

class CManeuverCalculation {
public:
    ~CManeuverCalculation();

private:
    char m_calculation[3068];
};

class CManeuverResult {
public:
    ~CManeuverResult();

private:
    int m_result;
};

class CMultipleManeuverCollector {
public:
    ~CMultipleManeuverCollector();

private:
    int m_state;
    CManeuverBuffer m_buffer;
    CManeuverCalculation m_calculation;
    CManeuverResult m_result;
};

CSegmentCollector::~CSegmentCollector()
{
}

CMultipleManeuverCollector::~CMultipleManeuverCollector()
{
}

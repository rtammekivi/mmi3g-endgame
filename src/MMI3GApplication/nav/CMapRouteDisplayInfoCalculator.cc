/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-skip-blocks -fno-cse-follow-jumps */
/* asmtree-syms: _ZN16CRouteCorridorIdC1EPiPcS1_=0x0822e12c _ZN16CRouteCorridorIdD1Ev=0x0822e180 */
class CHRIWay;
class CEngineListener;

struct SMapRouteRequest {
    char m_0[4160];
    CHRIWay *m_way;
    int m_count;
    char m_4168[88];
    short m_isOverview;
    int m_isUpdate;
};

class CRouteCorridorId {
public:
    CRouteCorridorId(int *isCancelled, char *segments, char *positions);
    ~CRouteCorridorId();

    int calculate(const SMapRouteRequest *request, CEngineListener *listener) __asm__("FUN_0822e670");

private:
    int m_data[42];
};

int hasTrack(const CHRIWay *way) __asm__("FUN_08228ddc");

class CMapRouteDisplayInfoCalculator {
public:
    int calculateCorridor(const SMapRouteRequest *request, CEngineListener *listener) __asm__("FUN_0821d0dc");
    int calculateOverview(const SMapRouteRequest *request, CEngineListener *listener) __asm__("FUN_0821d138");
    int calculateUpdate(const SMapRouteRequest *request, CEngineListener *listener) __asm__("FUN_0821d190");
    int calculateTrack(const SMapRouteRequest *request, CEngineListener *listener) __asm__("FUN_0821d1e8");
    int calculateInfo(const SMapRouteRequest *request, CEngineListener *listener) __asm__("FUN_0821d240");

private:
    char m_segments[4032];
    char m_positions[5948];
    int m_isCancelled;
};

int CMapRouteDisplayInfoCalculator::calculateCorridor(const SMapRouteRequest *request, CEngineListener *listener)
{
    CRouteCorridorId corridor(&m_isCancelled, m_segments, m_positions);
    return corridor.calculate(request, listener);
}

int CMapRouteDisplayInfoCalculator::calculateInfo(const SMapRouteRequest *request, CEngineListener *listener)
{
    if (request->m_isUpdate)
        return calculateUpdate(request, listener);
    if (request->m_isOverview)
        return calculateOverview(request, listener);
    if (request->m_count > 0) {
        if (hasTrack(request->m_way))
            return calculateTrack(request, listener);
        if (request->m_count > 0)
            return calculateCorridor(request, listener);
    }
    return 0;
}

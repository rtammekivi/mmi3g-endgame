#ifndef CTVTUNERDEVCTRL_H
#define CTVTUNERDEVCTRL_H

#include "CTVTunerPresCtrl.h"
#include "CMostProperty.h"

class CTVTunerDevCtrl {
public:
    int tunedProgramState() const { return m_tunedProgramState; }
    const CTVTunedProgramData &tunedProgram() const { return m_tunedProgram; }
    int normAreaState() const { return m_normAreaState; }
    const CMostPayload &normAreas() const { return m_normAreas; }
    int epgDetailState() const { return m_epgDetailState; }
    const CTVEpgDetailData &epgDetail() const { return m_epgDetail; }
    int ewsState() const { return m_ewsState; }
    CTVEwsDataVector &ewsData() { return m_ewsData; }

private:
    char m_0[100];
    CTVTunedProgramData m_tunedProgram;
    char m_b0[48];
    CMostPayload m_normAreas;
    char m_f8[108];
    CTVEpgDetailData m_epgDetail;
    char m_1ac[40];
    CTVEwsDataVector m_ewsData;
    char m_200[20];
    int m_tunedProgramState;
    char m_218[28];
    int m_normAreaState;
    char m_238[16];
    int m_epgDetailState;
    char m_24c[16];
    int m_ewsState;
};

#endif

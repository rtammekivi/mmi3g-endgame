/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN20CSPSwdlConfigMessageC1ERKiij=0x0860909c _ZN21CSPSwdlDevCtrlMessageC1ERKiij=0x086c4148 _ZN16CSwdlDevCtrlDataC1ERKS_=0x086c4320 _ZN15CSwdlNumberListC1Ev=0x080642b0 _ZN16CSwdlVersionListC1Ev=0x08073e7c _ZN13CSwdlByteListC1Ev=0x08085636 */
/* asmtree-syms: */
#include "CSPSwdlStubs.h"

CSwdlDevCtrlData::CSwdlDevCtrlData(const CSwdlDevCtrlData &other)
{
    *this = other;
}

void CSPSwdlConfigStub::requestSetModules(const CSwdlNumberList &modules, const CSwdlVersionList &versions,
                                          const CSwdlVersionList &sizes, const CSwdlVersionList &checksums)
{
    int client = findClient(SetModules);
    if (client >= 0) {
        CSPSwdlConfigMessage *message =
            new CSPSwdlConfigMessage(m_clients.at(client).m_address, CSPSwdlConfigMessage::Request, SetModules);
        CSwdlConfigData &data = message->m_data;
        data.m_modules = modules;
        data.m_versions = versions;
        data.m_sizes = sizes;
        data.m_checksums = checksums;
        sendRequest(client, message);
    }
}

void CSPSwdlConfigStub::notify(unsigned id)
{
    switch (id) {
    case Configuration: {
        m_configurationValidity = 2;
        int client = findClient(id);
        if (client >= 0) {
            CSPSwdlConfigMessage *message = createUpdate(m_clients.at(client));
            message->m_data.m_configuration = m_configuration;
            sendUpdate(client, message);
        }
        break;
    }
    case Path: {
        m_pathValidity = 2;
        int client = findClient(id);
        if (client >= 0) {
            CSPSwdlConfigMessage *message = createUpdate(m_clients.at(client));
            message->m_data.m_path = m_path;
            sendUpdate(client, message);
        }
        break;
    }
    case Defaults: {
        m_defaultsValidity = 2;
        int client = findClient(id);
        if (client >= 0) {
            CSPSwdlConfigMessage *message = createUpdate(m_clients.at(client));
            message->m_data.m_defaults = m_defaults;
            sendUpdate(client, message);
        }
        break;
    }
    }
}

void CSPSwdlDevCtrlStub::requestSetBlockSize(const int &blockSize, const unsigned char &number,
                                             const unsigned char &isLame)
{
    int client = findClient(SetBlockSize);
    if (client >= 0) {
        CSPSwdlDevCtrlMessage *message =
            new CSPSwdlDevCtrlMessage(m_clients.at(client).m_address, CSPSwdlDevCtrlMessage::Request, SetBlockSize);
        CSwdlDevCtrlData &data = message->m_data;
        data.m_blockSize = blockSize;
        data.m_number = number;
        data.m_isLame = isLame;
        sendRequest(client, message);
    }
}

void CSPSwdlDevCtrlStub::notify(unsigned id)
{
    int client;
    switch (id) {
    case State:
        m_stateValidity = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPSwdlDevCtrlMessage *message = createUpdate(m_clients.at(client));
            CSwdlDevCtrlData &data = message->m_data;
            data.m_state = state();
            sendUpdate(client, message);
        }
        break;
    case Mode:
        m_modeValidity = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPSwdlDevCtrlMessage *message = createUpdate(m_clients.at(client));
            CSwdlDevCtrlData &data = message->m_data;
            data.m_mode = mode();
            sendUpdate(client, message);
        }
        break;
    case Source:
        m_sourceValidity = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPSwdlDevCtrlMessage *message = createUpdate(m_clients.at(client));
            CSwdlDevCtrlData &data = message->m_data;
            data.m_source = source();
            sendUpdate(client, message);
        }
        break;
    case Progress:
        m_progressValidity = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPSwdlDevCtrlMessage *message = createUpdate(m_clients.at(client));
            CSwdlDevCtrlData &data = message->m_data;
            data.m_progress = progress();
            sendUpdate(client, message);
        }
        break;
    case Devices:
        m_devicesValidity = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPSwdlDevCtrlMessage *message = createUpdate(m_clients.at(client));
            CSwdlDevCtrlData &data = message->m_data;
            data.m_devices = m_devices;
            sendUpdate(client, message);
        }
        break;
    case Modules:
        m_modulesValidity = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPSwdlDevCtrlMessage *message = createUpdate(m_clients.at(client));
            CSwdlDevCtrlData &data = message->m_data;
            data.m_modules = m_modules;
            sendUpdate(client, message);
        }
        break;
    case Step:
        m_stepValidity = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPSwdlDevCtrlMessage *message = createUpdate(m_clients.at(client));
            CSwdlDevCtrlData &data = message->m_data;
            data.m_step = step();
            sendUpdate(client, message);
        }
        break;
    case Error:
        m_errorValidity = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPSwdlDevCtrlMessage *message = createUpdate(m_clients.at(client));
            CSwdlDevCtrlData &data = message->m_data;
            data.m_error = error();
            sendUpdate(client, message);
        }
        break;
    case Media:
        m_mediaValidity = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPSwdlDevCtrlMessage *message = createUpdate(m_clients.at(client));
            CSwdlDevCtrlData &data = message->m_data;
            data.m_media = media();
            sendUpdate(client, message);
        }
        break;
    case Result:
        m_resultValidity = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPSwdlDevCtrlMessage *message = createUpdate(m_clients.at(client));
            CSwdlDevCtrlData &data = message->m_data;
            data.m_result = result();
            sendUpdate(client, message);
        }
        break;
    case Phase:
        m_phaseValidity = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPSwdlDevCtrlMessage *message = createUpdate(m_clients.at(client));
            CSwdlDevCtrlData &data = message->m_data;
            data.m_phase = phase();
            sendUpdate(client, message);
        }
        break;
    }
}

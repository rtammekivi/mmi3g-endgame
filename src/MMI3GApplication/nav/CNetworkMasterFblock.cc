/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/waveplayer */
/* asmtree-syms: _ZN18CMostControlFblockC2EhjPvS0_S0_=0x0808fc4c _ZTV20CNetworkMasterFblock=0x09858cf0 _ZN20CNetworkMasterFblockC1EhjPvS0_S0_=0x08de687c _ZN20CNetworkMasterFblockC2EhjPvS0_S0_=0x08de690c _ZN27CNetworkMasterConfigurationC1Ev=0x08de60b8 _ZN29CNetworkMasterCentralRegistryC1Ev=0x08de632c _ZN25CNetworkMasterStartMethodC1Ev=0x08de656c _ZN22CNetworkMasterPropertyC1Ev=0x08de667c _ZN17CMostNotificationC2Ev=0x08098884 _ZN16CMostStartMethodC2Ev=0x0923fc00 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN15CMostStringItemC1Ei=0x0809b8c0 _ZN15CMostStringItemC1Ev=0x0809b87c _ZTV27CNetworkMasterConfiguration=0x09858af0 _ZTV29CNetworkMasterCentralRegistry=0x09858b68 _ZTV25CNetworkMasterStartMethod=0x09858be0 */
#include "CNetworkMasterFblock.h"

CNetworkMasterConfiguration::CNetworkMasterConfiguration()
    : m_deltaFblockList(10), m_configurationControl(0, configurationControlRange)
{
    m_valid = 1;
    m_state.m_valid = 0;
    m_instance = 0;
    m_state.m_enabled = 1;
    m_enabled = 1;
    m_functionId = 0xa00;
    m_state.m_pending = 0;
    m_state.m_error = 0;
    m_opTypes = 0x9002;
    m_status.setCount(2);
    m_status.append(&m_configurationControl);
    m_status.append(&m_deltaFblockList);
    m_set.setCount(0);
    m_get.setCount(0);
    m_result.setCount(1);
    m_error.set(2, 0);
}

CNetworkMasterCentralRegistry::CNetworkMasterCentralRegistry()
    : m_address(2)
{
    m_valid = 1;
    m_state.m_valid = 0;
    m_instance = 0;
    m_state.m_enabled = 0;
    m_enabled = 1;
    m_functionId = 0xa01;
    m_state.m_pending = 0;
    m_state.m_error = 0;
    m_opTypes = 0x9002;
    m_status.setCount(1);
    m_status.append(&m_registry);
    m_set.setCount(0);
    m_get.setCount(0);
    m_result.setCount(1);
    m_result.append(&m_address);
    m_error.set(1, 0);
}

CNetworkMasterStartMethod::CNetworkMasterStartMethod()
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xa02;
    m_124 = 0;
    m_138 = 0;
    m_13c = 0;
    m_opTypes = 0x9004;
}

CNetworkMasterFblock::CNetworkMasterFblock(unsigned char id, unsigned instance, void *device, void *client, void *reserved)
    : CMostControlFblock(id, instance, device, client, reserved)
{
    registerFunctions(id, reserved);
}

void CNetworkMasterFblock::registerFunctions(unsigned char id, void *reserved)
{
    registerFunction(&m_configuration);
    registerFunction(&m_centralRegistry);
    registerFunction(&m_start);
    registerFunction(&m_property);
    setNotificationMode(1);
    setVersion(2, 3, 0);
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionC1Eii=0x08084d62 _ZN17CInterfaceVersionD1Ev=0x08084da2 _ZN21CNavPersistencyObjectC2EiRK17CInterfaceVersioniiP22CPNavAudiNG3RMRPConfig=0x085236bc _ZN15CRMRPConfigItemILi1EEC1EP22CPNavAudiNG3RMRPConfig=0x0856d734 _ZTV15CRMRPConfigItemILi1EE=0x09562cdc _ZN15CRMRPConfigItemILi2EEC1EP22CPNavAudiNG3RMRPConfig=0x0856d83c _ZTV15CRMRPConfigItemILi2EE=0x09562cec _ZN15CRMRPConfigItemILi3EEC1EP22CPNavAudiNG3RMRPConfig=0x0856d944 _ZTV15CRMRPConfigItemILi3EE=0x09562cfc _ZN15CRMRPConfigItemILi4EEC1EP22CPNavAudiNG3RMRPConfig=0x0856da4c _ZTV15CRMRPConfigItemILi4EE=0x09562d0c _ZN15CRMRPConfigItemILi5EEC1EP22CPNavAudiNG3RMRPConfig=0x0856db54 _ZTV15CRMRPConfigItemILi5EE=0x09562d1c */
#pragma interface

class CPNavAudiNG3RMRPConfig;

class CInterfaceVersion {
public:
    CInterfaceVersion(int major, int minor);
    ~CInterfaceVersion();

private:
    int m_major;
    int m_minor;
};

class CNavPersistencyObject {
public:
    CNavPersistencyObject(int id, const CInterfaceVersion &version, int flags, int priority, CPNavAudiNG3RMRPConfig *config);
    virtual ~CNavPersistencyObject();

private:
    int m_state[5];
};

template <int id> class CRMRPConfigItem : public CNavPersistencyObject {
public:
    CRMRPConfigItem(CPNavAudiNG3RMRPConfig *config);
    virtual ~CRMRPConfigItem();

private:
    short m_value;
};

template <int id> CRMRPConfigItem<id>::CRMRPConfigItem(CPNavAudiNG3RMRPConfig *config)
    : CNavPersistencyObject(id, CInterfaceVersion(1, 0), 0, 3, config)
{
    m_value = 0;
}

extern template class CRMRPConfigItem<1>;
extern template class CRMRPConfigItem<2>;
extern template class CRMRPConfigItem<3>;
extern template class CRMRPConfigItem<4>;
extern template class CRMRPConfigItem<5>;

template CRMRPConfigItem<1>::CRMRPConfigItem(CPNavAudiNG3RMRPConfig *);
template CRMRPConfigItem<2>::CRMRPConfigItem(CPNavAudiNG3RMRPConfig *);
template CRMRPConfigItem<3>::CRMRPConfigItem(CPNavAudiNG3RMRPConfig *);
template CRMRPConfigItem<4>::CRMRPConfigItem(CPNavAudiNG3RMRPConfig *);
template CRMRPConfigItem<5>::CRMRPConfigItem(CPNavAudiNG3RMRPConfig *);

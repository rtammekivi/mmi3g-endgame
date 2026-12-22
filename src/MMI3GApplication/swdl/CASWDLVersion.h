#ifndef CASWDLVERSION_H
#define CASWDLVERSION_H

class CASWDLVersion {
public:
    CASWDLVersion(int major, int minor, int patch);
    int major() const { return m_major; }
    int minor() const { return m_minor; }
    int patch() const { return m_patch; }

private:
    int m_major;
    int m_minor;
    int m_patch;
};

#endif

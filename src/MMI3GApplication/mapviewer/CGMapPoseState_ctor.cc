/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN13CGMapIntervalC1Ev=0x093c5544 _ZN14CGMapPoseStateC1ERK9SGMapPose=0x093627dc */

struct SGMapPose {
    SGMapPose(const SGMapPose &pose) : m_x(pose.x()), m_y(pose.y()), m_scale(pose.scale()) {}
    const int &x() const { return m_x; }
    const int &y() const { return m_y; }
    const float &scale() const { return m_scale; }

    int m_x;
    int m_y;
    float m_scale;
};

class CGMapInterval {
public:
    CGMapInterval();

private:
    int m_from;
    int m_to;
};

class CGMapPoseState {
public:
    CGMapPoseState(const SGMapPose &pose);

private:
    SGMapPose m_pose;
    CGMapInterval m_interval;
    float m_offset[5];
    float m_velocity[4];
};

CGMapPoseState::CGMapPoseState(const SGMapPose &pose) : m_pose(pose)
{
    m_offset[0] = 0;
    for (int i = 0; i < 4; i++)
        m_offset[i + 1] = 0;
    for (int i = 0; i < 4; i++)
        m_velocity[i] = 0;
}

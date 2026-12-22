/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
class CMmePlaybackTrack {
public:
    bool operator==(const CMmePlaybackTrack &other) const __asm__("FUN_0845fc4e");

private:
    long long m_track;
    int m_title;
    int m_chapter;
    int m_position;
    int m_duration;
    int m_speed;
    int m_state;
};

class CMmePlaybackSource {
public:
    bool operator==(const CMmePlaybackSource &other) const __asm__("FUN_0845fd0a");

private:
    long long m_medium;
    long long m_folder;
    int m_index;
    int m_count;
};

class CMmePlaybackMode {
public:
    bool operator==(const CMmePlaybackMode &other) const __asm__("FUN_0845fda4");

private:
    long long m_medium;
    int m_repeat;
    int m_random;
};

bool CMmePlaybackTrack::operator==(const CMmePlaybackTrack &other) const
{
    bool equal = true;
    if (this != &other) {
        equal = m_track == other.m_track;
        if (equal)
            equal = m_title == other.m_title;
        if (equal)
            equal = m_chapter == other.m_chapter;
        if (equal)
            equal = m_position == other.m_position;
        if (equal)
            equal = m_duration == other.m_duration;
        if (equal)
            equal = m_speed == other.m_speed;
        if (equal)
            equal = m_state == other.m_state;
    }
    return equal;
}

bool CMmePlaybackSource::operator==(const CMmePlaybackSource &other) const
{
    bool equal = true;
    if (this != &other) {
        equal = m_medium == other.m_medium;
        if (equal)
            equal = m_folder == other.m_folder;
        if (equal)
            equal = m_index == other.m_index;
        if (equal)
            equal = m_count == other.m_count;
    }
    return equal;
}

bool CMmePlaybackMode::operator==(const CMmePlaybackMode &other) const
{
    bool equal = true;
    if (this != &other) {
        equal = m_medium == other.m_medium;
        if (equal)
            equal = m_repeat == other.m_repeat;
        if (equal)
            equal = m_random == other.m_random;
    }
    return equal;
}

#ifndef CMMEPLAYBACKUPDATE_H
#define CMMEPLAYBACKUPDATE_H

struct CMmePlaybackUpdate {
    const unsigned &id() const { return m_id; }

    char m_0[28];
    unsigned m_id;
};

#endif

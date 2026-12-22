/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#pragma interface

class CNdlLoader {
public:
    virtual void init();
    virtual void start();
    virtual void stop();
    virtual void load();
    virtual void unload();
    virtual void pause();
    virtual void resume();
    virtual void setRange(int first, int second, int third, int fourth);

    void loadName(int name) __asm__("FUN_08cc42e4");
};

class CNdlTableLoader {
public:
    virtual void init();
    virtual void start();
    virtual void stop();
    virtual void load();
    virtual void unload();
    virtual void pause();
    virtual void resume();
    virtual void setRange(int first, int second, int third, int fourth);

    void loadName(int name) __asm__("FUN_08cf4de0");
};

class CNdlLoaderEvent {
public:
    bool apply(CNdlLoader *loader) __asm__("FUN_08237dc4");
    bool apply(CNdlTableLoader *loader) __asm__("FUN_08237e10");

private:
    void *m_vtable;
    int m_type;
    int m_name;
    int m_range[4];
};

bool CNdlLoaderEvent::apply(CNdlLoader *loader)
{
    if (m_type == 0)
        loader->setRange(m_range[0], m_range[1], m_range[2], m_range[3]);
    if (m_type == 1)
        loader->loadName(m_name);
    return true;
}

bool CNdlLoaderEvent::apply(CNdlTableLoader *loader)
{
    if (m_type == 0)
        loader->setRange(m_range[0], m_range[1], m_range[2], m_range[3]);
    if (m_type == 1)
        loader->loadName(m_name);
    return true;
}

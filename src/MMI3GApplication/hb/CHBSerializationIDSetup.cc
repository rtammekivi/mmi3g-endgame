/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CHBSerializationIDC1EPKvS1_=0x0807c900 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char serializationFile[] __asm__("s_093d5810");

class CHBSerializationID {
public:
    CHBSerializationID(const void *type, const void *create);

private:
    void enlist() __asm__("FUN_0807d210");

    const void *m_type;
    const void *m_create;
    int m_id;
};

CHBSerializationID::CHBSerializationID(const void *type, const void *create) : m_type(type), m_create(create), m_id(-1)
{
    if (!create)
        hbAssertFailed(39, serializationFile);
    if (!type)
        hbAssertFailed(40, serializationFile);
    enlist();
}

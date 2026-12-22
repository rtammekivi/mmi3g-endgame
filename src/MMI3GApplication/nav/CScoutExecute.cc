/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
#pragma interface

struct SScoutParameter;

class CScoutResult {
public:
    void finish(int error) __asm__("FUN_0821dd20");

    int m_number;
    int *m_way;
    int m_error;
};

class CScoutRun {
public:
    void execute(const SScoutParameter *parameter, CScoutResult *result) __asm__("FUN_0821e680");

private:
    int m_data[8];
};

class CScout {
public:
    virtual void start(const SScoutParameter *parameter, CScoutResult *result) __asm__("FUN_0821de08");

private:
    CScoutRun m_run;
};

void CScout::start(const SScoutParameter *parameter, CScoutResult *result)
{
    m_run.execute(parameter, result);
    if (result->m_error == 0)
        result->finish(0);
    else
        result->finish(-1);
}

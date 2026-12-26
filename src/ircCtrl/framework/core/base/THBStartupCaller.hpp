#ifndef THBSTARTUPCALLER_HPP
#define THBSTARTUPCALLER_HPP

template <typename F>
class THBStartupCaller
{
public:
    THBStartupCaller(F op);
    ~THBStartupCaller();

private:
    THBStartupCaller(THBStartupCaller<F> const&);
    THBStartupCaller<F>& operator=(THBStartupCaller<F> const&);
};

template <typename F>
THBStartupCaller<F>::THBStartupCaller(F op)
{
    op();
}

template <typename F>
THBStartupCaller<F>::~THBStartupCaller()
{
}

#endif

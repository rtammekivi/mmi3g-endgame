#include "framework/core/trace/CHBNullTracePersistence.hpp"

CHBNullTracePersistence CHBNullTracePersistence::sInstance;

CHBNullTracePersistence::CHBNullTracePersistence()
{
}

CHBNullTracePersistence::~CHBNullTracePersistence()
{
}

void CHBNullTracePersistence::load(char const*, CHBByteStream&)
{
}

void CHBNullTracePersistence::store(char const*, CHBByteStream&)
{
}

void CHBNullTracePersistence::kill(char const*)
{
}

bool CHBNullTracePersistence::isKillRequired() const
{
    return false;
}

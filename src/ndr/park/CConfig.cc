int CConfig::convertConfig()
{
    char token[0x411c];
    if (mParser == 0)
        return -1;
    unsigned start = getTimeMs();
    while (mParser->next(token) == 0)
        mTokens++;
    mParser = mFactory.release(mParser);
    debugErr("CConfig::convertConfig: required time %ld ms for %ld read tokens\n", getTimeMs() - start, mTokens);
    closeLog();
    return -1;
}

int CConfig::processConfig()
{
    char token[0x411c];
    int r = -1;
    if (mParser == 0)
        return -1;
    unsigned start = getTimeMs();
    while (mParser->next(token) == 0) {
        mTokens++;
        r = mCmd.process(token);
        if (r >= 0)
            m46c++;
    }
    if (mParser != 0)
        mParser = mFactory.release(mParser);
    debugErr("CConfig::processConfig: required time %ld ms for %ld detected tokens\n", getTimeMs() - start, m46c);
    closeLog();
    postProcess();
    char *f = dumpFile[0] ? dumpFile : 0;
    if (f != 0)
        dumpIds(rootObject(), f);
    return r;
}

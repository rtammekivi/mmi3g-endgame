void CInLVM::publishQueues()
{
    CIOSObject *a = rootObject()->member(0x203b5);
    CValue va(mQueue.count(), 0x400);
    for (int i = 0; i < mQueue.count(); i++)
        va.setElement((CValue *)mQueue.objAt(i), i);
    CIOSObject *b = rootObject()->member(0x203b4);
    CValue vb(mPending.count(), 0x400);
    for (int i = 0; i < mPending.count(); i++)
        vb.setElement((CValue *)mPending.objAt(i), i);
    a->value(-1) = va;
    a->changed();
    a->notifyListeners();
    b->value(-1) = vb;
    b->changed();
    b->notifyListeners();
}

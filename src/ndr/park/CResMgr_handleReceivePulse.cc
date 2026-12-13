int handleReceivePulse(message_context_t *ctp, int code, unsigned flags, void *handle) __asm__("FUN_080826b4");

int handleReceivePulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
    CDevice *d = (CDevice *)handle;
    iofunc_notify_trigger((iofunc_notify_t *)d->m88, 1, IOFUNC_NOTIFY_INPUT);
    if (d == 0)
        return 0;
    {
        d->mOcbs->lock();
        for (int i = 0; i < d->mOcbs->count(); i++) {
            DevOcb **pp = (DevOcb **)d->mOcbs->at(i);
            (*pp)->mutex.lock(-1);
            if ((*pp)->rcvid != -1) {
                d->mQueue.lock();
                int n = sendReadReply((*pp)->rcvid, d, *pp);
                d->mQueue.unlock();
                if (n > 0) {
                    (*pp)->rcvid = -1;
                    (*pp)->blocked = 0;
                } else {
                    CTrace::instance();
                    CTrace::point(0x578, 15);
                    CTrace::log(2, "CResMgr::resmgrHandleReceivePulse failed, no data");
                }
            }
            (*pp)->mutex.unlock();
        }
        d->mOcbs->unlock();
    }
    return 0;
}

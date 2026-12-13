int hfsReadFile(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb, int block) __asm__("FUN_08084dcc");

int hfsReadFile(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb, int block)
{
    CNode *node = ((HfsAttr *)ocb->attr)->mNode;
    traceOut(75, 3, "read_ID request: %d, offset: %lld ", msg->i.nbytes, ocb->offset);
    int n = msg->i.nbytes < (ocb->attr->nbytes - ocb->offset) ? msg->i.nbytes : (ocb->attr->nbytes - ocb->offset);
    traceOut(75, 3, "sending back %d", n);
    if (n <= 0) {
        MsgReply(ctp->rcvid, 0, 0, 0);
        return _RESMGR_NOREPLY;
    }
    if (block != 0 && ((HfsAttr *)ocb->attr)->m140 == 0) {
        if (((HfsAttr *)ocb->attr)->m144 == 0) {
            CIDNode *id = (CIDNode *)((HfsAttr *)ocb->attr)->mNode->v5();
            if (id != 0) {
                id->addNotify();
                ((HfsAttr *)ocb->attr)->m144 = 1;
            }
        }
        ((HfsAttr *)ocb->attr)->m136 = ctp->rcvid;
        ((HfsAttr *)ocb->attr)->m132 = n;
        ((HfsAttr *)ocb->attr)->m128 = ocb->offset;
        traceOut(75, 3, "blocking on %d", ctp->rcvid);
        return _RESMGR_NOREPLY;
    }
    char *buf = (char *)malloc(n);
    if (buf == 0) {
        traceOut(75, 1, "can not allocate buffer");
        return ENOMEM;
    }
    int r;
    if (node != 0) {
        CIDNode *id = (CIDNode *)node->v5();
        if (id == 0) {
            traceOut(75, 1, "No Name tree ID node");
            r = 302;
        } else {
            int got = id->read(ocb->offset, buf, n, (HfsAttr *)ocb->attr, 1);
            if (got >= 0) {
                if (((HfsAttr *)ocb->attr)->info.b == 0)
                    ocb->offset += got;
                else
                    ocb->offset = 0;
                traceOut(75, 3, "sending back %d to channel %d", n, ctp->rcvid);
                MsgReply(ctp->rcvid, n, buf, n);
                free(buf);
                if (msg->i.nbytes > 0)
                    ocb->attr->flags |= IOFUNC_ATTR_ATIME;
                traceOut(75, 3, "io_read_ID ok");
                return _RESMGR_NOREPLY;
            }
            traceOut(75, 1, "nameTree read error");
            r = 302;
        }
    } else {
        traceOut(75, 1, "No Name tree node");
        r = 302;
    }
    return r;
}

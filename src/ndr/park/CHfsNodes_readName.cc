int hfsReadFile(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb, int block) __asm__("FUN_08084dcc");
int hfsReadName(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_08085020");

int hfsReadName(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb)
{
    int nonblock;
    traceOut(75, 3, "read_name attr %p", ocb->attr);
    int r = iofunc_read_verify(ctp, msg, ocb, &nonblock);
    if (r != 0) {
        traceOut(75, 1, "read_verify failed: %d %s", r, strerror(r));
        return r;
    }
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE) {
        traceOut(75, 1, "read special type requested: 0x%x", msg->i.xtype);
        return ENOSYS;
    }
    HfsAttr *a = (HfsAttr *)ocb->attr;
    if (S_ISDIR(a->attr.mode)) {
        CNode *n = a->mNode;
        traceOut(75, 3, "reading from dir @ 0x%p, attr 0x%p", n, a);
        if (n == 0)
            return 302;
        CDirNode *d = (CDirNode *)n->v4();
        if (d == 0) {
            traceOut(75, 1, "No directory node found in NameTree");
            return 302;
        }
        if (ocb->offset == d->mCount) {
            traceOut(75, 3, "end of dir file");
            MsgReply(ctp->rcvid, 0, 0, 0);
        } else if (ocb->offset > d->mCount) {
            traceOut(75, 2, "oops... someone seeked past end of dir");
            return EINVAL;
        } else {
            HfsDirent *e = (HfsDirent *)d->at(ocb->offset);
            MsgReply(ctp->rcvid, e->reclen, e, e->reclen);
            ocb->offset++;
            if (msg->i.nbytes > 0)
                ocb->attr->flags |= IOFUNC_ATTR_ATIME;
            traceOut(75, 3, "io_read_directory ok");
        }
        return _RESMGR_NOREPLY;
    }
    if (!S_ISREG(a->attr.mode)) {
        traceOut(75, 1, "attrib corrupt");
        return ENOSYS;
    }
    return hfsReadFile(ctp, msg, ocb, nonblock == 0);
}

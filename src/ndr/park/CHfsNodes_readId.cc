int hfsReadFile(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb, int block) __asm__("FUN_08084dcc");
int hfsReadId(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_0808522c");

int hfsReadId(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb)
{
    int nonblock;
    traceOut(75, 3, "read_id attr %p", ocb->attr);
    if (((HfsAttr *)ocb->attr)->info.b != 0)
        ocb->offset = 0;
    int r = iofunc_read_verify(ctp, msg, ocb, &nonblock);
    if (r != 0) {
        traceOut(75, 1, "read_verify failed: %d %s", r, strerror(r));
        return r;
    }
    if ((msg->i.xtype & _IO_XTYPE_MASK) == _IO_XTYPE_NONE) {
    if (S_ISDIR(ocb->attr->mode)) {
        traceOut(75, 3, "reading from ID dir attr 0x%p", ocb->attr);
        if (ocb->offset == CIDNodeList::instance()->mCount) {
            traceOut(75, 3, "end of dir file");
            MsgReply(ctp->rcvid, 0, 0, 0);
        } else if (ocb->offset > CIDNodeList::instance()->mCount) {
            traceOut(75, 2, "oops... someone seeked past end of dir");
            return EINVAL;
        } else {
            CIDNode *n = CIDNodeList::instance()->at(ocb->offset);
            if (n == 0) {
                traceOut(75, 1, "No Name tree ID node index %d", ocb->offset);
                return 302;
            }
            HfsDirent *e = (HfsDirent *)malloc(0x20);
            if (e == 0) {
                traceOut(75, 1, "can not allocate buffer");
                return ENOMEM;
            }
            short len = snprintf(e->name, 11, "0x%lx", n->mId);
            e->reclen = 0x20;
            e->inoHigh = 0;
            e->ino = 1;
            e->offset = 0;
            e->offsetHigh = 0;
            e->namelen = len;
            MsgReply(ctp->rcvid, 0x20, e, 0x20);
            ocb->offset++;
            free(e);
            if (msg->i.nbytes > 0)
                ocb->attr->flags |= IOFUNC_ATTR_ATIME;
            traceOut(75, 3, "io_read_ID_directory ok");
        }
        return _RESMGR_NOREPLY;
    }
    if (S_ISREG(ocb->attr->mode))
        return hfsReadFile(ctp, msg, ocb, nonblock == 0);
    traceOut(75, 1, "attrib corrupt");
    } else {
        traceOut(75, 1, "read special type requested: 0x%x", msg->i.xtype);
    }
    return ENOSYS;
}

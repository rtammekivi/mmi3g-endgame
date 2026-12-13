int hfsWrite(resmgr_context_t *ctp, io_write_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_080854d0");

int hfsWrite(resmgr_context_t *ctp, io_write_t *msg, iofunc_ocb_t *ocb)
{
    traceOut(75, 3, "writing ID ln %d, offset %lld", msg->i.nbytes, ocb->offset);
    int r = iofunc_write_verify(ctp, msg, ocb, 0);
    if (r != 0) {
        traceOut(75, 1, "write_verify failed: %d %s", r, strerror(r));
        return r;
    }
    if (msg->i.xtype & 1) {
        traceOut(75, 1, "write special type requested: 0x%x", msg->i.xtype);
        return ENOSYS;
    }
    if (!S_ISREG(ocb->attr->mode)) {
        traceOut(75, 1, "attrib corrupt");
        return ENOSYS;
    }
    char *buf = (char *)malloc(msg->i.nbytes);
    if (buf == 0) {
        traceOut(75, 1, "can not allocate buffer");
        return ENOMEM;
    }
    if (((HfsAttr *)ocb->attr)->mNode != 0) {
        CIDNode *n = (CIDNode *)((HfsAttr *)ocb->attr)->mNode->v5();
        if (n != 0) {
            if (((HfsAttr *)ocb->attr)->info.flags == 0) {
                traceOut(75, 2, "write ACCESS not enabled");
                return EACCES;
            }
            resmgr_msgread(ctp, buf, msg->i.nbytes, sizeof(msg->i));
            int w = n->write(ocb->offset, buf, msg->i.nbytes, ocb->attr);
            if (w < 0)
                return 302;
            if (((HfsAttr *)ocb->attr)->info.b == 0)
                ocb->offset += w;
            else
                ocb->offset = 0;
            _IO_SET_WRITE_NBYTES(ctp, w);
            free(buf);
            ocb->attr->flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
            traceOut(75, 3, "hfs_io_write ok");
            return 0;
        }
        traceOut(75, 1, "No Name tree ID node");
    } else {
        traceOut(75, 1, "No Name tree node");
    }
    return 302;
}

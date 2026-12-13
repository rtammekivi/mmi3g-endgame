CValue &CProcessGPS_hfs::value(int id)
{
    if (id == this->id() || id == -1)
        return CContainer::value(id);
    CValue &v = CContainer::value(-1);
    int t = getTimeMs();
    switch (id) {
    case 0x2100a:
        v.setBytes(&mRec80, sizeof mRec80);
        CGpsLog::instance()->write(7, 0x80, t, 0, 0);
        break;
    case 0x2100b:
        v.setBytes(&mRec81, sizeof mRec81);
        CGpsLog::instance()->write(7, 0x81, t, 0, 0);
        break;
    case 0x2100c:
        v.setBytes(&mRec82, sizeof mRec82);
        CGpsLog::instance()->write(7, 0x82, t, 0, 0);
        break;
    case 0x2100d:
        v.setBytes(&mRec83, sizeof mRec83);
        CGpsLog::instance()->write(7, 0x83, t, 0, 0);
        break;
    case 0x2100e:
        v.setBytes(&mRec84, sizeof mRec84);
        CGpsLog::instance()->write(7, 0x84, t, 0, 0);
        break;
    case 0x2100f:
        v.setBytes(&mRecTime, sizeof mRecTime);
        CGpsLog::instance()->write(7, 0x85, t, 0, 0);
        break;
    case 0x21010:
        v.setBytes(&mRecDate, sizeof mRecDate);
        CGpsLog::instance()->write(7, 0x86, t, 0, 0);
        break;
    case 0x21011:
        v.setBytes(&mRec87, sizeof mRec87);
        CGpsLog::instance()->write(7, 0x87, t, 0, 0);
        break;
    case 0x21012:
        v.setBytes(&mRec88, sizeof mRec88);
        CGpsLog::instance()->write(7, 0x88, t, 0, 0);
        break;
    case 0x21013:
        v.setBytes(&mRec89, sizeof mRec89);
        CGpsLog::instance()->write(7, 0x89, t, 0, 0);
        break;
    case 0x21014:
        v.setBytes(&mRec8a, sizeof mRec8a);
        CGpsLog::instance()->write(7, 0x8a, t, 0, 0);
        break;
    case 0x21015:
        v.setBytes(&mRec8b, sizeof mRec8b);
        CGpsLog::instance()->write(7, 0x8b, t, 0, 0);
        break;
    case 0x21016:
        v.setBytes(&mRec8c, sizeof mRec8c);
        CGpsLog::instance()->write(7, 0x8c, t, 0, 0);
        break;
    case 0x21017:
        v.setBytes(&mRec8d, sizeof mRec8d);
        CGpsLog::instance()->write(7, 0x8d, t, 0, 0);
        break;
    case 0x21018:
        v.setBytes(&mRec8e, sizeof mRec8e);
        CGpsLog::instance()->write(7, 0x8e, t, 0, 0);
        break;
    case 0x21019:
        v.setBytes(&mRec8f, sizeof mRec8f);
        CGpsLog::instance()->write(7, 0x8f, t, 0, 0);
        break;
    case 0x2101a:
        v.setBytes(&mRec90, sizeof mRec90);
        CGpsLog::instance()->write(7, 0x90, t, 0, 0);
        break;
    case 0x2101b:
        v.setBytes(&mRecAll, sizeof mRecAll);
        CGpsLog::instance()->write(7, 0x94, t, 0, 0);
        break;
    case 0x2101c:
        v.setBytes(&mRecSats, sizeof mRecSats);
        CGpsLog::instance()->write(7, 0x95, t, 0, 0);
        break;
    case 0x2101d:
        v.setBytes(&mRaw, mRaw.size + 6);
        CGpsLog::instance()->write(7, 0x96, t, 0, 0);
        break;
    case 0x2101f: {
        unsigned n = strlen(mVersion.version) + 1;
        if (n <= 20)
            v.setBytes(mVersion.version, n);
        CGpsLog::instance()->write(7, 0xfb, t, 0, 0);
        break;
    }
    case 0x21020: {
        unsigned n = strlen(mVersion.date) + 1;
        if (n <= 20)
            v.setBytes(mVersion.date, n);
        CGpsLog::instance()->write(7, 0xfc, t, 0, 0);
        break;
    }
    case 0x21021:
        v.setBytes(&mRec91, sizeof mRec91);
        CGpsLog::instance()->write(7, 0x91, t, 0, 0);
        break;
    case 0x21022:
        v.setBytes(&mRec92, sizeof mRec92);
        CGpsLog::instance()->write(7, 0x92, t, 0, 0);
        break;
    case 0x21023:
        v.setBytes(&mRec93, sizeof mRec93);
        CGpsLog::instance()->write(7, 0x93, t, 0, 0);
        break;
    default:
        v.setType(0);
        return v;
    }
    return v;
}

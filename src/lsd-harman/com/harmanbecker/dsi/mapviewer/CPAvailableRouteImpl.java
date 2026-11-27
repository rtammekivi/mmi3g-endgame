/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mapviewer;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.mapviewer.CPNavSegmentIDImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mapviewer.CPAvailableRoute;
import org.dsi.ifc.mapviewer.CPNavSegmentID;

public final class CPAvailableRouteImpl
extends CPAvailableRoute
implements DSIStreamElement {
    public CPAvailableRouteImpl() {
    }

    public CPAvailableRouteImpl(CPNavSegmentID cPNavSegmentID, long l, boolean bl) {
        super(cPNavSegmentID, l, bl);
    }

    public CPAvailableRouteImpl(CPAvailableRoute cPAvailableRoute) {
        super(cPAvailableRoute.navSegmentID, cPAvailableRoute.changeIndicator, cPAvailableRoute.isComplete);
    }

    public short getComponentType() {
        return 17;
    }

    public short getElementType() {
        return 19;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        CPNavSegmentIDImpl cPNavSegmentIDImpl = new CPNavSegmentIDImpl();
        cPNavSegmentIDImpl.decodePayload(dataInputStream);
        this.navSegmentID = cPNavSegmentIDImpl;
        this.changeIndicator = dataInputStream.readLong();
        this.isComplete = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.navSegmentID) {
            CPNavSegmentIDImpl cPNavSegmentIDImpl = new CPNavSegmentIDImpl(this.navSegmentID);
            cPNavSegmentIDImpl.encodePayload(dataOutputStream);
        } else {
            CPNavSegmentIDImpl cPNavSegmentIDImpl = new CPNavSegmentIDImpl(this.navSegmentID);
            cPNavSegmentIDImpl.encodePayload(dataOutputStream);
        }
        dataOutputStream.writeLong(this.changeIndicator);
        dataOutputStream.writeBoolean(this.isComplete);
        return true;
    }
}


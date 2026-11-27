/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mapviewer;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.mapviewer.CPNavLocationWgs84Impl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;
import org.dsi.ifc.mapviewer.ViewPort;

public final class ViewPortImpl
extends ViewPort
implements DSIStreamElement {
    public ViewPortImpl() {
    }

    public ViewPortImpl(CPNavLocationWgs84 cPNavLocationWgs84, short s, int n) {
        super(cPNavLocationWgs84, s, n);
    }

    public ViewPortImpl(ViewPort viewPort) {
        super(viewPort.position, viewPort.rotation, viewPort.zoomIdx);
    }

    public short getComponentType() {
        return 17;
    }

    public short getElementType() {
        return 21;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        CPNavLocationWgs84Impl cPNavLocationWgs84Impl = new CPNavLocationWgs84Impl();
        cPNavLocationWgs84Impl.decodePayload(dataInputStream);
        this.position = cPNavLocationWgs84Impl;
        this.rotation = dataInputStream.readShort();
        this.zoomIdx = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.position) {
            CPNavLocationWgs84Impl cPNavLocationWgs84Impl = new CPNavLocationWgs84Impl(this.position);
            cPNavLocationWgs84Impl.encodePayload(dataOutputStream);
        } else {
            CPNavLocationWgs84Impl cPNavLocationWgs84Impl = new CPNavLocationWgs84Impl(this.position);
            cPNavLocationWgs84Impl.encodePayload(dataOutputStream);
        }
        dataOutputStream.writeShort(this.rotation);
        dataOutputStream.writeInt(this.zoomIdx);
        return true;
    }
}


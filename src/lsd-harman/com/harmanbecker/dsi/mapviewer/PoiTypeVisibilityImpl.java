/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mapviewer;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mapviewer.PoiTypeVisibility;

public final class PoiTypeVisibilityImpl
extends PoiTypeVisibility
implements DSIStreamElement {
    public PoiTypeVisibilityImpl() {
    }

    public PoiTypeVisibilityImpl(long l, boolean bl) {
        super(l, bl);
    }

    public PoiTypeVisibilityImpl(PoiTypeVisibility poiTypeVisibility) {
        super(poiTypeVisibility.poiType, poiTypeVisibility.visible);
    }

    public short getComponentType() {
        return 17;
    }

    public short getElementType() {
        return 9;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.poiType = dataInputStream.readLong();
        this.visible = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.poiType);
        dataOutputStream.writeBoolean(this.visible);
        return true;
    }
}


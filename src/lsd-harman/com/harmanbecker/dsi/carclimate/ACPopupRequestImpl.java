/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carclimate;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carclimate.ACPopupRequest;

public final class ACPopupRequestImpl
extends ACPopupRequest
implements DSIStreamElement {
    public ACPopupRequestImpl() {
    }

    public ACPopupRequestImpl(int n, int n2, int n3, int n4) {
        super(n, n2, n3, n4);
    }

    public ACPopupRequestImpl(ACPopupRequest aCPopupRequest) {
        super(aCPopupRequest.zoneVl, aCPopupRequest.zoneVR, aCPopupRequest.zoneHL, aCPopupRequest.zoneHR);
    }

    public short getComponentType() {
        return 30;
    }

    public short getElementType() {
        return 10;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.zoneVl = dataInputStream.readInt();
        this.zoneVR = dataInputStream.readInt();
        this.zoneHL = dataInputStream.readInt();
        this.zoneHR = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.zoneVl);
        dataOutputStream.writeInt(this.zoneVR);
        dataOutputStream.writeInt(this.zoneHL);
        dataOutputStream.writeInt(this.zoneHR);
        return true;
    }
}


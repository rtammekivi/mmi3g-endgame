/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carkombi;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carkombi.SBCCapabilities;

public final class SBCCapabilitiesImpl
extends SBCCapabilities
implements DSIStreamElement {
    public SBCCapabilitiesImpl() {
    }

    public SBCCapabilitiesImpl(int n, int n2, int n3, int n4) {
        super(n, n2, n3, n4);
    }

    public SBCCapabilitiesImpl(SBCCapabilities sBCCapabilities) {
        super(sBCCapabilities.shiftUpIndication, sBCCapabilities.speedWarning, sBCCapabilities.bCMenue1, sBCCapabilities.bCMenue2);
    }

    public short getComponentType() {
        return 51;
    }

    public short getElementType() {
        return 11;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.shiftUpIndication = dataInputStream.readInt();
        this.speedWarning = dataInputStream.readInt();
        this.bCMenue1 = dataInputStream.readInt();
        this.bCMenue2 = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.shiftUpIndication);
        dataOutputStream.writeInt(this.speedWarning);
        dataOutputStream.writeInt(this.bCMenue1);
        dataOutputStream.writeInt(this.bCMenue2);
        return true;
    }
}


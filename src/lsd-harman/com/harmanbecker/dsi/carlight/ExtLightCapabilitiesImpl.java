/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carlight;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carlight.ExtLightCapabilities;

public final class ExtLightCapabilitiesImpl
extends ExtLightCapabilities
implements DSIStreamElement {
    public ExtLightCapabilitiesImpl() {
    }

    public ExtLightCapabilitiesImpl(int n, int n2, int n3, int n4, int n5, int n6) {
        super(n, n2, n3, n4, n5, n6);
    }

    public ExtLightCapabilitiesImpl(ExtLightCapabilities extLightCapabilities) {
        super(extLightCapabilities.comingHome, extLightCapabilities.leavingHome, extLightCapabilities.switchOnSensitivity, extLightCapabilities.fullBeam, extLightCapabilities.dayLight, extLightCapabilities.touristLight);
    }

    public short getComponentType() {
        return 52;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.comingHome = dataInputStream.readInt();
        this.leavingHome = dataInputStream.readInt();
        this.switchOnSensitivity = dataInputStream.readInt();
        this.fullBeam = dataInputStream.readInt();
        this.dayLight = dataInputStream.readInt();
        this.touristLight = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.comingHome);
        dataOutputStream.writeInt(this.leavingHome);
        dataOutputStream.writeInt(this.switchOnSensitivity);
        dataOutputStream.writeInt(this.fullBeam);
        dataOutputStream.writeInt(this.dayLight);
        dataOutputStream.writeInt(this.touristLight);
        return true;
    }
}


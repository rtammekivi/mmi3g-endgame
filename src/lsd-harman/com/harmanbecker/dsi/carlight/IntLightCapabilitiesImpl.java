/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carlight;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carlight.IntLightCapabilities;

public final class IntLightCapabilitiesImpl
extends IntLightCapabilities
implements DSIStreamElement {
    public IntLightCapabilitiesImpl() {
    }

    public IntLightCapabilitiesImpl(int n, int n2, int n3, int n4, int n5, int n6, int n7, int n8) {
        super(n, n2, n3, n4, n5, n6, n7, n8);
    }

    public IntLightCapabilitiesImpl(IntLightCapabilities intLightCapabilities) {
        super(intLightCapabilities.cabinLightStandard, intLightCapabilities.cabinLightHighway, intLightCapabilities.cabinLightCity, intLightCapabilities.cabinLightCockpit, intLightCapabilities.cabinLightFond, intLightCapabilities.cabinLightAddOn1, intLightCapabilities.cabinLightAddOn2, intLightCapabilities.cabinLightOFF);
    }

    public short getComponentType() {
        return 52;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.cabinLightStandard = dataInputStream.readInt();
        this.cabinLightHighway = dataInputStream.readInt();
        this.cabinLightCity = dataInputStream.readInt();
        this.cabinLightCockpit = dataInputStream.readInt();
        this.cabinLightFond = dataInputStream.readInt();
        this.cabinLightAddOn1 = dataInputStream.readInt();
        this.cabinLightAddOn2 = dataInputStream.readInt();
        this.cabinLightOFF = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.cabinLightStandard);
        dataOutputStream.writeInt(this.cabinLightHighway);
        dataOutputStream.writeInt(this.cabinLightCity);
        dataOutputStream.writeInt(this.cabinLightCockpit);
        dataOutputStream.writeInt(this.cabinLightFond);
        dataOutputStream.writeInt(this.cabinLightAddOn1);
        dataOutputStream.writeInt(this.cabinLightAddOn2);
        dataOutputStream.writeInt(this.cabinLightOFF);
        return true;
    }
}


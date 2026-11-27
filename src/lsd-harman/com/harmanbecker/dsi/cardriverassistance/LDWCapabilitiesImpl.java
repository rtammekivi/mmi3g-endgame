/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.cardriverassistance;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.cardriverassistance.LDWCapabilities;

public final class LDWCapabilitiesImpl
extends LDWCapabilities
implements DSIStreamElement {
    public LDWCapabilitiesImpl() {
    }

    public LDWCapabilitiesImpl(int n, int n2, int n3, int n4, int n5, int n6) {
        super(n, n2, n3, n4, n5, n6);
    }

    public LDWCapabilitiesImpl(LDWCapabilities lDWCapabilities) {
        super(lDWCapabilities.system, lDWCapabilities.warningTime, lDWCapabilities.steeringWheelVibration, lDWCapabilities.hCASteeringWheelVibration, lDWCapabilities.hCASteeringWheelIntervention, lDWCapabilities.device);
    }

    public short getComponentType() {
        return 53;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.system = dataInputStream.readInt();
        this.warningTime = dataInputStream.readInt();
        this.steeringWheelVibration = dataInputStream.readInt();
        this.hCASteeringWheelVibration = dataInputStream.readInt();
        this.hCASteeringWheelIntervention = dataInputStream.readInt();
        this.device = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.system);
        dataOutputStream.writeInt(this.warningTime);
        dataOutputStream.writeInt(this.steeringWheelVibration);
        dataOutputStream.writeInt(this.hCASteeringWheelVibration);
        dataOutputStream.writeInt(this.hCASteeringWheelIntervention);
        dataOutputStream.writeInt(this.device);
        return true;
    }
}


/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carsuspensioncontrol;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carsuspensioncontrol.CharismaCapabilities;

public final class CharismaCapabilitiesImpl
extends CharismaCapabilities
implements DSIStreamElement {
    public CharismaCapabilitiesImpl() {
    }

    public CharismaCapabilitiesImpl(int n, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9, int n10, int n11, int n12) {
        super(n, n2, n3, n4, n5, n6, n7, n8, n9, n10, n11, n12);
    }

    public CharismaCapabilitiesImpl(CharismaCapabilities charismaCapabilities) {
        super(charismaCapabilities.driveConcept, charismaCapabilities.steering, charismaCapabilities.suspensionControl, charismaCapabilities.quattroSport, charismaCapabilities.automaticGear, charismaCapabilities.dynamicSteering, charismaCapabilities.ambienceLight, charismaCapabilities.activeSeat, charismaCapabilities.steeringLight, charismaCapabilities.sound, charismaCapabilities.beltPretensioner, charismaCapabilities.aCC);
    }

    public short getComponentType() {
        return 33;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.driveConcept = dataInputStream.readInt();
        this.steering = dataInputStream.readInt();
        this.suspensionControl = dataInputStream.readInt();
        this.quattroSport = dataInputStream.readInt();
        this.automaticGear = dataInputStream.readInt();
        this.dynamicSteering = dataInputStream.readInt();
        this.ambienceLight = dataInputStream.readInt();
        this.activeSeat = dataInputStream.readInt();
        this.steeringLight = dataInputStream.readInt();
        this.sound = dataInputStream.readInt();
        this.beltPretensioner = dataInputStream.readInt();
        this.aCC = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.driveConcept);
        dataOutputStream.writeInt(this.steering);
        dataOutputStream.writeInt(this.suspensionControl);
        dataOutputStream.writeInt(this.quattroSport);
        dataOutputStream.writeInt(this.automaticGear);
        dataOutputStream.writeInt(this.dynamicSteering);
        dataOutputStream.writeInt(this.ambienceLight);
        dataOutputStream.writeInt(this.activeSeat);
        dataOutputStream.writeInt(this.steeringLight);
        dataOutputStream.writeInt(this.sound);
        dataOutputStream.writeInt(this.beltPretensioner);
        dataOutputStream.writeInt(this.aCC);
        return true;
    }
}


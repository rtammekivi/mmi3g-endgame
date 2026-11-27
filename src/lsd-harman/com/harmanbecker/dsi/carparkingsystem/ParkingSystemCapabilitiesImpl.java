/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carparkingsystem;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carparkingsystem.ParkingSystemCapabilities;

public final class ParkingSystemCapabilitiesImpl
extends ParkingSystemCapabilities
implements DSIStreamElement {
    public ParkingSystemCapabilitiesImpl() {
    }

    public ParkingSystemCapabilitiesImpl(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        super(n, n2, n3, n4, n5, n6, n7);
    }

    public ParkingSystemCapabilitiesImpl(ParkingSystemCapabilities parkingSystemCapabilities) {
        super(parkingSystemCapabilities.parkingSystemFront, parkingSystemCapabilities.parkingSystemRear, parkingSystemCapabilities.opticalParkingSystem, parkingSystemCapabilities.rearviewCamera, parkingSystemCapabilities.aPSMute, parkingSystemCapabilities.entertainmentVolume, parkingSystemCapabilities.sideviewCamera);
    }

    public short getComponentType() {
        return 32;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.parkingSystemFront = dataInputStream.readInt();
        this.parkingSystemRear = dataInputStream.readInt();
        this.opticalParkingSystem = dataInputStream.readInt();
        this.rearviewCamera = dataInputStream.readInt();
        this.aPSMute = dataInputStream.readInt();
        this.entertainmentVolume = dataInputStream.readInt();
        this.sideviewCamera = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.parkingSystemFront);
        dataOutputStream.writeInt(this.parkingSystemRear);
        dataOutputStream.writeInt(this.opticalParkingSystem);
        dataOutputStream.writeInt(this.rearviewCamera);
        dataOutputStream.writeInt(this.aPSMute);
        dataOutputStream.writeInt(this.entertainmentVolume);
        dataOutputStream.writeInt(this.sideviewCamera);
        return true;
    }
}


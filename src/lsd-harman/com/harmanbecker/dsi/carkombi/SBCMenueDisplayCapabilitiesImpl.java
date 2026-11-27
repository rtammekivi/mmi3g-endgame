/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carkombi;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carkombi.SBCMenueDisplayCapabilities;

public final class SBCMenueDisplayCapabilitiesImpl
extends SBCMenueDisplayCapabilities
implements DSIStreamElement {
    public SBCMenueDisplayCapabilitiesImpl() {
    }

    public SBCMenueDisplayCapabilitiesImpl(int n, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9, int n10, int n11, int n12, int n13, int n14, int n15, int n16) {
        super(n, n2, n3, n4, n5, n6, n7, n8, n9, n10, n11, n12, n13, n14, n15, n16);
    }

    public SBCMenueDisplayCapabilitiesImpl(SBCMenueDisplayCapabilities sBCMenueDisplayCapabilities) {
        super(sBCMenueDisplayCapabilities.averageConsumption1, sBCMenueDisplayCapabilities.averageSpeed1, sBCMenueDisplayCapabilities.displayDistance1, sBCMenueDisplayCapabilities.drivingTime1, sBCMenueDisplayCapabilities.averageConsumption2, sBCMenueDisplayCapabilities.averageSpeed2, sBCMenueDisplayCapabilities.displayDistance2, sBCMenueDisplayCapabilities.drivingTime2, sBCMenueDisplayCapabilities.actualConsumption1, sBCMenueDisplayCapabilities.cruisingRange1, sBCMenueDisplayCapabilities.actualConsumption2, sBCMenueDisplayCapabilities.cruisingRange2, sBCMenueDisplayCapabilities.bCLevel, sBCMenueDisplayCapabilities.displayOilTemp, sBCMenueDisplayCapabilities.displayDigSpeed, sBCMenueDisplayCapabilities.displayStopWatch);
    }

    public short getComponentType() {
        return 51;
    }

    public short getElementType() {
        return 14;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.averageConsumption1 = dataInputStream.readInt();
        this.averageSpeed1 = dataInputStream.readInt();
        this.displayDistance1 = dataInputStream.readInt();
        this.drivingTime1 = dataInputStream.readInt();
        this.averageConsumption2 = dataInputStream.readInt();
        this.averageSpeed2 = dataInputStream.readInt();
        this.displayDistance2 = dataInputStream.readInt();
        this.drivingTime2 = dataInputStream.readInt();
        this.actualConsumption1 = dataInputStream.readInt();
        this.cruisingRange1 = dataInputStream.readInt();
        this.actualConsumption2 = dataInputStream.readInt();
        this.cruisingRange2 = dataInputStream.readInt();
        this.bCLevel = dataInputStream.readInt();
        this.displayOilTemp = dataInputStream.readInt();
        this.displayDigSpeed = dataInputStream.readInt();
        this.displayStopWatch = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.averageConsumption1);
        dataOutputStream.writeInt(this.averageSpeed1);
        dataOutputStream.writeInt(this.displayDistance1);
        dataOutputStream.writeInt(this.drivingTime1);
        dataOutputStream.writeInt(this.averageConsumption2);
        dataOutputStream.writeInt(this.averageSpeed2);
        dataOutputStream.writeInt(this.displayDistance2);
        dataOutputStream.writeInt(this.drivingTime2);
        dataOutputStream.writeInt(this.actualConsumption1);
        dataOutputStream.writeInt(this.cruisingRange1);
        dataOutputStream.writeInt(this.actualConsumption2);
        dataOutputStream.writeInt(this.cruisingRange2);
        dataOutputStream.writeInt(this.bCLevel);
        dataOutputStream.writeInt(this.displayOilTemp);
        dataOutputStream.writeInt(this.displayDigSpeed);
        dataOutputStream.writeInt(this.displayStopWatch);
        return true;
    }
}


/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carkombi;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carkombi.SBordComputerDisplayData;

public final class SBordComputerDisplayDataImpl
extends SBordComputerDisplayData
implements DSIStreamElement {
    public SBordComputerDisplayDataImpl() {
    }

    public SBordComputerDisplayDataImpl(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, boolean bl7, boolean bl8, boolean bl9, boolean bl10, boolean bl11, boolean bl12, boolean bl13, boolean bl14, boolean bl15, boolean bl16) {
        super(bl, bl2, bl3, bl4, bl5, bl6, bl7, bl8, bl9, bl10, bl11, bl12, bl13, bl14, bl15, bl16);
    }

    public SBordComputerDisplayDataImpl(SBordComputerDisplayData sBordComputerDisplayData) {
        super(sBordComputerDisplayData.averageConsumption1, sBordComputerDisplayData.averageSpeed1, sBordComputerDisplayData.displayDistance1, sBordComputerDisplayData.drivingTime1, sBordComputerDisplayData.averageConsumption2, sBordComputerDisplayData.averageSpeed2, sBordComputerDisplayData.displayDistance2, sBordComputerDisplayData.drivingTime2, sBordComputerDisplayData.actualConsumption1, sBordComputerDisplayData.cruisingRange1, sBordComputerDisplayData.actualConsumption2, sBordComputerDisplayData.cruisingRange2, sBordComputerDisplayData.bCLevel, sBordComputerDisplayData.displayOilTemp, sBordComputerDisplayData.displayDigSpeed, sBordComputerDisplayData.displayStopWatch);
    }

    public short getComponentType() {
        return 51;
    }

    public short getElementType() {
        return 8;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.averageConsumption1 = dataInputStream.readBoolean();
        this.averageSpeed1 = dataInputStream.readBoolean();
        this.displayDistance1 = dataInputStream.readBoolean();
        this.drivingTime1 = dataInputStream.readBoolean();
        this.averageConsumption2 = dataInputStream.readBoolean();
        this.averageSpeed2 = dataInputStream.readBoolean();
        this.displayDistance2 = dataInputStream.readBoolean();
        this.drivingTime2 = dataInputStream.readBoolean();
        this.actualConsumption1 = dataInputStream.readBoolean();
        this.cruisingRange1 = dataInputStream.readBoolean();
        this.actualConsumption2 = dataInputStream.readBoolean();
        this.cruisingRange2 = dataInputStream.readBoolean();
        this.bCLevel = dataInputStream.readBoolean();
        this.displayOilTemp = dataInputStream.readBoolean();
        this.displayDigSpeed = dataInputStream.readBoolean();
        this.displayStopWatch = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeBoolean(this.averageConsumption1);
        dataOutputStream.writeBoolean(this.averageSpeed1);
        dataOutputStream.writeBoolean(this.displayDistance1);
        dataOutputStream.writeBoolean(this.drivingTime1);
        dataOutputStream.writeBoolean(this.averageConsumption2);
        dataOutputStream.writeBoolean(this.averageSpeed2);
        dataOutputStream.writeBoolean(this.displayDistance2);
        dataOutputStream.writeBoolean(this.drivingTime2);
        dataOutputStream.writeBoolean(this.actualConsumption1);
        dataOutputStream.writeBoolean(this.cruisingRange1);
        dataOutputStream.writeBoolean(this.actualConsumption2);
        dataOutputStream.writeBoolean(this.cruisingRange2);
        dataOutputStream.writeBoolean(this.bCLevel);
        dataOutputStream.writeBoolean(this.displayOilTemp);
        dataOutputStream.writeBoolean(this.displayDigSpeed);
        dataOutputStream.writeBoolean(this.displayStopWatch);
        return true;
    }
}


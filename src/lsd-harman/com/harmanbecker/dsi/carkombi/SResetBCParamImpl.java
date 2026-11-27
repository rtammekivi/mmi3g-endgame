/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carkombi;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carkombi.SResetBCParam;

public final class SResetBCParamImpl
extends SResetBCParam
implements DSIStreamElement {
    public SResetBCParamImpl() {
    }

    public SResetBCParamImpl(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, boolean bl7, boolean bl8, boolean bl9, boolean bl10, boolean bl11, boolean bl12) {
        super(bl, bl2, bl3, bl4, bl5, bl6, bl7, bl8, bl9, bl10, bl11, bl12);
    }

    public SResetBCParamImpl(SResetBCParam sResetBCParam) {
        super(sResetBCParam.drivingDistance1, sResetBCParam.currentConsumption1, sResetBCParam.averageConsumption1, sResetBCParam.averageSpeed1, sResetBCParam.displayDistance1, sResetBCParam.drivingTime1, sResetBCParam.averageConsumption2, sResetBCParam.averageSpeed2, sResetBCParam.displayDistance2, sResetBCParam.drivingTime2, sResetBCParam.drivingDistance2, sResetBCParam.currentConsumption2);
    }

    public short getComponentType() {
        return 51;
    }

    public short getElementType() {
        return 9;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.drivingDistance1 = dataInputStream.readBoolean();
        this.currentConsumption1 = dataInputStream.readBoolean();
        this.averageConsumption1 = dataInputStream.readBoolean();
        this.averageSpeed1 = dataInputStream.readBoolean();
        this.displayDistance1 = dataInputStream.readBoolean();
        this.drivingTime1 = dataInputStream.readBoolean();
        this.averageConsumption2 = dataInputStream.readBoolean();
        this.averageSpeed2 = dataInputStream.readBoolean();
        this.displayDistance2 = dataInputStream.readBoolean();
        this.drivingTime2 = dataInputStream.readBoolean();
        this.drivingDistance2 = dataInputStream.readBoolean();
        this.currentConsumption2 = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeBoolean(this.drivingDistance1);
        dataOutputStream.writeBoolean(this.currentConsumption1);
        dataOutputStream.writeBoolean(this.averageConsumption1);
        dataOutputStream.writeBoolean(this.averageSpeed1);
        dataOutputStream.writeBoolean(this.displayDistance1);
        dataOutputStream.writeBoolean(this.drivingTime1);
        dataOutputStream.writeBoolean(this.averageConsumption2);
        dataOutputStream.writeBoolean(this.averageSpeed2);
        dataOutputStream.writeBoolean(this.displayDistance2);
        dataOutputStream.writeBoolean(this.drivingTime2);
        dataOutputStream.writeBoolean(this.drivingDistance2);
        dataOutputStream.writeBoolean(this.currentConsumption2);
        return true;
    }
}


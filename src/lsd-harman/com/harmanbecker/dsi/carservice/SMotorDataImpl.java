/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carservice;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carservice.SMotorData;

public final class SMotorDataImpl
extends SMotorData
implements DSIStreamElement {
    public SMotorDataImpl() {
    }

    public SMotorDataImpl(int n, int n2, boolean bl) {
        super(n, n2, bl);
    }

    public SMotorDataImpl(SMotorData sMotorData) {
        super(sMotorData.velocity, sMotorData.motorRevolution, sMotorData.stopFlag);
    }

    public short getComponentType() {
        return 50;
    }

    public short getElementType() {
        return 6;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.velocity = dataInputStream.readInt();
        this.motorRevolution = dataInputStream.readInt();
        this.stopFlag = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.velocity);
        dataOutputStream.writeInt(this.motorRevolution);
        dataOutputStream.writeBoolean(this.stopFlag);
        return true;
    }
}


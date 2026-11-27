/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.swdlprogress;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.swdlprogress.GeneralProgress;

public final class GeneralProgressImpl
extends GeneralProgress
implements DSIStreamElement {
    public GeneralProgressImpl() {
    }

    public GeneralProgressImpl(short s, short s2, short s3, short s4, short s5, short s6, short s7) {
        super(s, s2, s3, s4, s5, s6, s7);
    }

    public GeneralProgressImpl(GeneralProgress generalProgress) {
        super(generalProgress.currentStage, generalProgress.maxStage, generalProgress.finishedDevicesWithoutError, generalProgress.updatingDevices, generalProgress.unavailableDevices, generalProgress.finishedDevicesWithError, generalProgress.activeDevices);
    }

    public short getComponentType() {
        return 48;
    }

    public short getElementType() {
        return 3;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.currentStage = dataInputStream.readShort();
        this.maxStage = dataInputStream.readShort();
        this.finishedDevicesWithoutError = dataInputStream.readShort();
        this.updatingDevices = dataInputStream.readShort();
        this.unavailableDevices = dataInputStream.readShort();
        this.finishedDevicesWithError = dataInputStream.readShort();
        this.activeDevices = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.currentStage);
        dataOutputStream.writeShort(this.maxStage);
        dataOutputStream.writeShort(this.finishedDevicesWithoutError);
        dataOutputStream.writeShort(this.updatingDevices);
        dataOutputStream.writeShort(this.unavailableDevices);
        dataOutputStream.writeShort(this.finishedDevicesWithError);
        dataOutputStream.writeShort(this.activeDevices);
        return true;
    }
}


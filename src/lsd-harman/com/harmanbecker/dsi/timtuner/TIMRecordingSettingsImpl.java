/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.timtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.timtuner.TIMRecordingSettings;

public final class TIMRecordingSettingsImpl
extends TIMRecordingSettings
implements DSIStreamElement {
    public TIMRecordingSettingsImpl() {
    }

    public TIMRecordingSettingsImpl(short s, boolean bl) {
        super(s, bl);
    }

    public TIMRecordingSettingsImpl(TIMRecordingSettings tIMRecordingSettings) {
        super(tIMRecordingSettings.numOfRecTimers, tIMRecordingSettings.enableRecAfterShutdown);
    }

    public short getComponentType() {
        return 22;
    }

    public short getElementType() {
        return 8;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.numOfRecTimers = dataInputStream.readShort();
        this.enableRecAfterShutdown = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.numOfRecTimers);
        dataOutputStream.writeBoolean(this.enableRecAfterShutdown);
        return true;
    }
}


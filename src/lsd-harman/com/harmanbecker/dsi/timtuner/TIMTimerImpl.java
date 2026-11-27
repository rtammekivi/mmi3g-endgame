/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.timtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.timtuner.TIMTimer;

public final class TIMTimerImpl
extends TIMTimer
implements DSIStreamElement {
    public TIMTimerImpl() {
    }

    public TIMTimerImpl(short s, short s2, short s3, boolean bl) {
        super(s, s2, s3, bl);
    }

    public TIMTimerImpl(TIMTimer tIMTimer) {
        super(tIMTimer.timerID, tIMTimer.timerMinutes, tIMTimer.timerHour, tIMTimer.timerActive);
    }

    public short getComponentType() {
        return 22;
    }

    public short getElementType() {
        return 4;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.timerID = dataInputStream.readShort();
        this.timerMinutes = dataInputStream.readShort();
        this.timerHour = dataInputStream.readShort();
        this.timerActive = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.timerID);
        dataOutputStream.writeShort(this.timerMinutes);
        dataOutputStream.writeShort(this.timerHour);
        dataOutputStream.writeBoolean(this.timerActive);
        return true;
    }
}


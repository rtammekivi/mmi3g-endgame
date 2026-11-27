/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.tvtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.tvtuner.Time;

public final class TimeImpl
extends Time
implements DSIStreamElement {
    public TimeImpl() {
    }

    public TimeImpl(short s, short s2) {
        super(s, s2);
    }

    public TimeImpl(Time time) {
        super(time.Hour, time.Minute);
    }

    public short getComponentType() {
        return 35;
    }

    public short getElementType() {
        return 3;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.Hour = dataInputStream.readShort();
        this.Minute = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.Hour);
        dataOutputStream.writeShort(this.Minute);
        return true;
    }
}


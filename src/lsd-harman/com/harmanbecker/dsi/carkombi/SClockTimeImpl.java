/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carkombi;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carkombi.SClockTime;

public final class SClockTimeImpl
extends SClockTime
implements DSIStreamElement {
    public SClockTimeImpl() {
    }

    public SClockTimeImpl(short s, short s2, short s3, short s4, boolean bl) {
        super(s, s2, s3, s4, bl);
    }

    public SClockTimeImpl(SClockTime sClockTime) {
        super(sClockTime.hours, sClockTime.minutes, sClockTime.secunds, sClockTime.timeZone, sClockTime.summerTime);
    }

    public short getComponentType() {
        return 51;
    }

    public short getElementType() {
        return 6;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.hours = dataInputStream.readShort();
        this.minutes = dataInputStream.readShort();
        this.secunds = dataInputStream.readShort();
        this.timeZone = dataInputStream.readShort();
        this.summerTime = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.hours);
        dataOutputStream.writeShort(this.minutes);
        dataOutputStream.writeShort(this.secunds);
        dataOutputStream.writeShort(this.timeZone);
        dataOutputStream.writeBoolean(this.summerTime);
        return true;
    }
}


/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carclimate;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.carclimate.AUXTimer;

public final class AUXTimerImpl
extends AUXTimer
implements DSIStreamElement {
    public AUXTimerImpl() {
    }

    public AUXTimerImpl(int n, int n2, int n3, int n4, int n5) {
        super(n, n2, n3, n4, n5);
    }

    public AUXTimerImpl(AUXTimer aUXTimer) {
        super(aUXTimer.hours, aUXTimer.minutes, aUXTimer.day, aUXTimer.month, aUXTimer.year);
    }

    public short getComponentType() {
        return 30;
    }

    public short getElementType() {
        return 7;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.hours = dataInputStream.readInt();
        this.minutes = dataInputStream.readInt();
        this.day = dataInputStream.readInt();
        this.month = dataInputStream.readInt();
        this.year = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.hours);
        dataOutputStream.writeInt(this.minutes);
        dataOutputStream.writeInt(this.day);
        dataOutputStream.writeInt(this.month);
        dataOutputStream.writeInt(this.year);
        return true;
    }
}


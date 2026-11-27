/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mediarecorder;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mediarecorder.RecordingLength;

public final class RecordingLengthImpl
extends RecordingLength
implements DSIStreamElement {
    public RecordingLengthImpl() {
    }

    public RecordingLengthImpl(long l, long l2) {
        super(l, l2);
    }

    public RecordingLengthImpl(RecordingLength recordingLength) {
        super(recordingLength.secondsElapsed, recordingLength.secondsRemaining);
    }

    public short getComponentType() {
        return 28;
    }

    public short getElementType() {
        return 11;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.secondsElapsed = dataInputStream.readLong();
        this.secondsRemaining = dataInputStream.readLong();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.secondsElapsed);
        dataOutputStream.writeLong(this.secondsRemaining);
        return true;
    }
}


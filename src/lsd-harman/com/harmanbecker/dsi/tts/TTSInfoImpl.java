/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.tts;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.tts.TTSInfo;

public final class TTSInfoImpl
extends TTSInfo
implements DSIStreamElement {
    public TTSInfoImpl() {
    }

    public TTSInfoImpl(short s, int n) {
        super(s, n);
    }

    public TTSInfoImpl(TTSInfo tTSInfo) {
        super(tTSInfo.source, tTSInfo.audioInfo);
    }

    public short getComponentType() {
        return 26;
    }

    public short getElementType() {
        return 3;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.source = dataInputStream.readShort();
        this.audioInfo = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.source);
        dataOutputStream.writeInt(this.audioInfo);
        return true;
    }
}


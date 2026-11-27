/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.media;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.media.Capabilities;

public final class CapabilitiesImpl
extends Capabilities
implements DSIStreamElement {
    public CapabilitiesImpl() {
    }

    public CapabilitiesImpl(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, boolean bl7, boolean bl8, boolean bl9, boolean bl10, boolean bl11, boolean bl12, boolean bl13, boolean bl14, boolean bl15, boolean bl16, boolean bl17, boolean bl18) {
        super(bl, bl2, bl3, bl4, bl5, bl6, bl7, bl8, bl9, bl10, bl11, bl12, bl13, bl14, bl15, bl16, bl17, bl18);
    }

    public CapabilitiesImpl(Capabilities capabilities) {
        super(capabilities.skipFwd, capabilities.skipBwd, capabilities.browseWhilePlay, capabilities.fastFwd, capabilities.fastBwd, capabilities.sloMoFwd, capabilities.sloMoBwd, capabilities.stillFwd, capabilities.stillBwd, capabilities.play, capabilities.resume, capabilities.pause, capabilities.stop, capabilities.setEntry, capabilities.setTimePos, capabilities.playbackModes, capabilities.detailInfos, capabilities.listHandling);
    }

    public short getComponentType() {
        return 55;
    }

    public short getElementType() {
        return 6;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.skipFwd = dataInputStream.readBoolean();
        this.skipBwd = dataInputStream.readBoolean();
        this.browseWhilePlay = dataInputStream.readBoolean();
        this.fastFwd = dataInputStream.readBoolean();
        this.fastBwd = dataInputStream.readBoolean();
        this.sloMoFwd = dataInputStream.readBoolean();
        this.sloMoBwd = dataInputStream.readBoolean();
        this.stillFwd = dataInputStream.readBoolean();
        this.stillBwd = dataInputStream.readBoolean();
        this.play = dataInputStream.readBoolean();
        this.resume = dataInputStream.readBoolean();
        this.pause = dataInputStream.readBoolean();
        this.stop = dataInputStream.readBoolean();
        this.setEntry = dataInputStream.readBoolean();
        this.setTimePos = dataInputStream.readBoolean();
        this.playbackModes = dataInputStream.readBoolean();
        this.detailInfos = dataInputStream.readBoolean();
        this.listHandling = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeBoolean(this.skipFwd);
        dataOutputStream.writeBoolean(this.skipBwd);
        dataOutputStream.writeBoolean(this.browseWhilePlay);
        dataOutputStream.writeBoolean(this.fastFwd);
        dataOutputStream.writeBoolean(this.fastBwd);
        dataOutputStream.writeBoolean(this.sloMoFwd);
        dataOutputStream.writeBoolean(this.sloMoBwd);
        dataOutputStream.writeBoolean(this.stillFwd);
        dataOutputStream.writeBoolean(this.stillBwd);
        dataOutputStream.writeBoolean(this.play);
        dataOutputStream.writeBoolean(this.resume);
        dataOutputStream.writeBoolean(this.pause);
        dataOutputStream.writeBoolean(this.stop);
        dataOutputStream.writeBoolean(this.setEntry);
        dataOutputStream.writeBoolean(this.setTimePos);
        dataOutputStream.writeBoolean(this.playbackModes);
        dataOutputStream.writeBoolean(this.detailInfos);
        dataOutputStream.writeBoolean(this.listHandling);
        return true;
    }
}


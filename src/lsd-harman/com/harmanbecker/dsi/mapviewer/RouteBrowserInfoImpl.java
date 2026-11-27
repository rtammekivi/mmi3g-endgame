/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mapviewer;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.mapviewer.RouteBrowserInfo;

public final class RouteBrowserInfoImpl
extends RouteBrowserInfo
implements DSIStreamElement {
    public RouteBrowserInfoImpl() {
    }

    public RouteBrowserInfoImpl(long l, String string) {
        super(l, string);
    }

    public RouteBrowserInfoImpl(RouteBrowserInfo routeBrowserInfo) {
        super(routeBrowserInfo.lengthOfSelectedSegments, routeBrowserInfo.name);
    }

    public short getComponentType() {
        return 17;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.lengthOfSelectedSegments = dataInputStream.readLong();
        try {
            this.name = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.name = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.lengthOfSelectedSegments);
        if (null != this.name) {
            dataOutputStream.writeUTF(this.name);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}


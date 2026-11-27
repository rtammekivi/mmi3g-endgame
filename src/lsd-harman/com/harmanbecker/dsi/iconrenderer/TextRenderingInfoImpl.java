/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.iconrenderer;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.iconrenderer.TextRenderingInfo;

public final class TextRenderingInfoImpl
extends TextRenderingInfo
implements DSIStreamElement {
    public TextRenderingInfoImpl() {
    }

    public TextRenderingInfoImpl(int n, int n2, int n3, int n4, int n5) {
        super(n, n2, n3, n4, n5);
    }

    public TextRenderingInfoImpl(TextRenderingInfo textRenderingInfo) {
        super(textRenderingInfo.fontreference, textRenderingInfo.fontSize, textRenderingInfo.fontColor, textRenderingInfo.deltaX, textRenderingInfo.deltaY);
    }

    public short getComponentType() {
        return 57;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.fontreference = dataInputStream.readInt();
        this.fontSize = dataInputStream.readInt();
        this.fontColor = dataInputStream.readInt();
        this.deltaX = dataInputStream.readInt();
        this.deltaY = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.fontreference);
        dataOutputStream.writeInt(this.fontSize);
        dataOutputStream.writeInt(this.fontColor);
        dataOutputStream.writeInt(this.deltaX);
        dataOutputStream.writeInt(this.deltaY);
        return true;
    }
}


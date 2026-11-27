/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.NavRectangle;

public final class NavRectangleImpl
extends NavRectangle
implements DSIStreamElement {
    public NavRectangleImpl() {
    }

    public NavRectangleImpl(int n, int n2, int n3, int n4) {
        super(n, n2, n3, n4);
    }

    public NavRectangleImpl(NavRectangle navRectangle) {
        super(navRectangle.x_left, navRectangle.x_right, navRectangle.y_bottom, navRectangle.y_up);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 9;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.x_left = dataInputStream.readInt();
        this.x_right = dataInputStream.readInt();
        this.y_bottom = dataInputStream.readInt();
        this.y_up = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.x_left);
        dataOutputStream.writeInt(this.x_right);
        dataOutputStream.writeInt(this.y_bottom);
        dataOutputStream.writeInt(this.y_up);
        return true;
    }
}


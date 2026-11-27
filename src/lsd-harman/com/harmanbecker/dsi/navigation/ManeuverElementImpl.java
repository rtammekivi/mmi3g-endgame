/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.ManeuverElement;

public final class ManeuverElementImpl
extends ManeuverElement
implements DSIStreamElement {
    public ManeuverElementImpl() {
    }

    public ManeuverElementImpl(int n, short s, short s2) {
        super(n, s, s2);
    }

    public ManeuverElementImpl(ManeuverElement maneuverElement) {
        super(maneuverElement.element, maneuverElement.direction, maneuverElement.attribute);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 14;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.element = dataInputStream.readInt();
        this.direction = dataInputStream.readShort();
        this.attribute = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.element);
        dataOutputStream.writeShort(this.direction);
        dataOutputStream.writeShort(this.attribute);
        return true;
    }
}


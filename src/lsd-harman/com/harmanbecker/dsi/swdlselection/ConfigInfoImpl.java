/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.swdlselection;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.swdlselection.ConfigInfo;

public final class ConfigInfoImpl
extends ConfigInfo
implements DSIStreamElement {
    public ConfigInfoImpl() {
    }

    public ConfigInfoImpl(String string, String[] stringArray, String[] stringArray2) {
        super(string, stringArray, stringArray2);
    }

    public ConfigInfoImpl(ConfigInfo configInfo) {
        super(configInfo.componentName, configInfo.packets, configInfo.configs);
    }

    public short getComponentType() {
        return 49;
    }

    public short getElementType() {
        return 9;
    }

    public boolean decodePayload(final DataInputStream dataInputStream) throws IOException {
        try {
            super.componentName = dataInputStream.readUTF();
        }
        catch (final Exception ex) {
            super.componentName = "Invalid String";
        }
        final int int1 = dataInputStream.readInt();
        super.packets = new String[int1];
        if (0 < int1) {
            for (int i = 0; i < int1; ++i) {
                try {
                    super.packets[i] = dataInputStream.readUTF();
                }
                catch (final Exception ex2) {
                    super.packets[i] = "Invalid String";
                }
            }
        }
        final int int2 = dataInputStream.readInt();
        super.configs = new String[int2];
        if (0 < int2) {
            for (int j = 0; j < int2; ++j) {
                try {
                    super.configs[j] = dataInputStream.readUTF();
                }
                catch (final Exception ex3) {
                    super.configs[j] = "Invalid String";
                }
            }
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(final DataOutputStream dataOutputStream) throws IOException {
        if (null != super.componentName) {
            dataOutputStream.writeUTF(super.componentName);
        }
        else {
            dataOutputStream.writeUTF("");
        }
        if (null != super.packets) {
            dataOutputStream.writeInt(super.packets.length);
            for (int i = 0; i < super.packets.length; ++i) {
                dataOutputStream.writeUTF(super.packets[i]);
            }
        }
        else {
            dataOutputStream.writeInt(0);
        }
        if (null != super.configs) {
            dataOutputStream.writeInt(super.configs.length);
            for (int j = 0; j < super.configs.length; ++j) {
                dataOutputStream.writeUTF(super.configs[j]);
            }
        }
        else {
            dataOutputStream.writeInt(0);
        }
        return true;
    }
}


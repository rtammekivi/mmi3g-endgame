/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.log;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.MessageFactory;
import de.audi.atip.util.ByteArrayData;
import java.io.IOException;
import java.io.InputStream;
import java.io.UnsupportedEncodingException;

public class MessageFactoryImpl
implements MessageFactory {
    static final int OFFSET_MASK = 65535;
    static final int MODULE_SHIFT = 16;
    static final int MODULE_MASK = 65535;
    ByteArrayData[] moduleData = new ByteArrayData[32];
    String[] resourceNames = new String[32];
    LogChannel log;

    static final int getOffset(int n) {
        return n & 0xFFFF;
    }

    static final int getModuleId(int n) {
        return n >> 16 & 0xFFFF;
    }

    private ByteArrayData loadResource(int n) {
        String string = this.resourceNames[n];
        if (string != null) {
            ByteArrayData byteArrayData = new ByteArrayData();
            try {
                InputStream inputStream = ClassLoader.getSystemClassLoader().getResourceAsStream(string);
                byteArrayData.read(inputStream);
                this.registerTemplates(n, byteArrayData);
                inputStream.close();
                return byteArrayData;
            }
            catch (Exception exception) {
                Framework.getLogChannel("Fw.Log.Main").log(1000000, 2032643, (long)n);
                return null;
            }
        }
        return null;
    }

    synchronized ByteArrayData getModuleData(int n) {
        int n2 = MessageFactoryImpl.getModuleId(n);
        if (n2 < this.moduleData.length) {
            ByteArrayData byteArrayData = this.moduleData[n2];
            if (byteArrayData == null) {
                if (this.log != null) {
                    this.log.log(100000, "Start loading log messages for module id %1", (long)n2);
                }
                byteArrayData = this.loadResource(n2);
                if (this.log != null) {
                    this.log.log(100000, "Finished loading log messages for module id %1", (long)n2);
                }
            }
            return byteArrayData;
        }
        return null;
    }

    public String getTemplate(int n) {
        ByteArrayData byteArrayData = this.getModuleData(n);
        if (byteArrayData != null) {
            try {
                String string = byteArrayData.getString(MessageFactoryImpl.getOffset(n));
                if (string != null) {
                    return string;
                }
            }
            catch (UnsupportedEncodingException unsupportedEncodingException) {
                return "Undefined MsgId: " + Integer.toHexString(n);
            }
        }
        return "Undefined MsgId: " + Integer.toHexString(n);
    }

    private void ensureCapacity(int n) {
        if (this.log == null) {
            this.log = Framework.getLogChannel("Fw.Log.Main");
        }
        if (n >= this.moduleData.length) {
            int n2 = n + 32 & 0xFFFFFFE0;
            ByteArrayData[] byteArrayDataArray = new ByteArrayData[n2];
            for (int i = 0; i < this.moduleData.length; ++i) {
                byteArrayDataArray[i] = this.moduleData[i];
            }
            this.moduleData = byteArrayDataArray;
            String[] stringArray = new String[n2];
            for (int i = 0; i < this.moduleData.length; ++i) {
                stringArray[i] = this.resourceNames[i];
            }
            this.resourceNames = stringArray;
        }
    }

    public void registerTemplates(int n, ByteArrayData byteArrayData) {
        this.moduleData[n] = byteArrayData;
    }

    public void initLogMessagesFromData(InputStream inputStream, int n, String string) {
        this.ensureCapacity(n);
        this.resourceNames[n] = string;
        try {
            inputStream.close();
        }
        catch (Exception exception) {
            Framework.getLogChannel("Fw.Log.Main").log(1000000, 2032643, (long)n);
        }
    }

    public synchronized void initLogMessagesFromProperties(InputStream inputStream, int n) {
        this.ensureCapacity(n);
        try {
            ByteArrayData byteArrayData = new ByteArrayData();
            byteArrayData.readFromProperties(inputStream);
            this.registerTemplates(n, byteArrayData);
            inputStream.close();
        }
        catch (IOException iOException) {
            Framework.getLogChannel("Fw.Log.Main").log(1000000, 2032644, (long)n);
        }
    }
}


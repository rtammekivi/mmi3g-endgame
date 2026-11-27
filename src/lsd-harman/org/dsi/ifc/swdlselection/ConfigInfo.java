// 
// Decompiled by Procyon v0.6.0
// 

package org.dsi.ifc.swdlselection;

import java.io.StringWriter;

public class ConfigInfo
{
    public String componentName;
    public String[] packets;
    public String[] configs;
    
    public ConfigInfo() {
        this.componentName = null;
        this.packets = null;
        this.configs = null;
    }
    
    public ConfigInfo(final String componentName, final String[] packets, final String[] configs) {
        this.componentName = componentName;
        this.packets = packets;
        this.configs = configs;
    }
    
    public String getComponentName() {
        return this.componentName;
    }
    
    public String[] getPackets() {
        return this.packets;
    }
    
    public String[] getConfigs() {
        return this.configs;
    }
    
    public String toString() {
        final StringWriter stringWriter = new StringWriter();
        stringWriter.write("ConfigInfo(");
        stringWriter.write(this.componentName);
        stringWriter.write(",");
        if (null == this.packets) {
            stringWriter.write("<null>");
        }
        else {
            for (int i = 0; i < this.packets.length; ++i) {
                stringWriter.write(String.valueOf(this.packets[i]));
            }
        }
        stringWriter.write(",");
        if (null == this.configs) {
            stringWriter.write("<null>");
        }
        else {
            for (int j = 0; j < this.configs.length; ++j) {
                stringWriter.write(String.valueOf(this.configs[j]));
            }
        }
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

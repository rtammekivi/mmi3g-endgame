// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.i18n;

public class Language
{
    private String code;
    private String name;
    private String hmiCode;
    
    public Language(final String s, final String name, final String hmiCode) {
        this.code = s;
        this.name = name;
        if (hmiCode != null) {
            this.hmiCode = hmiCode;
        }
        else {
            this.hmiCode = s;
        }
    }
    
    public String getCode() {
        return this.code;
    }
    
    public String getName() {
        return this.name;
    }
    
    public String gethmiCode() {
        return this.hmiCode;
    }
}

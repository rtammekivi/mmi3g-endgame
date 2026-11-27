// 
// Decompiled by Procyon v0.6.0
// 

package org.dsi.ifc.telephone;

import java.io.StringWriter;

public class SuppServiceResponseStruct
{
    public CWResult[] telCWResult;
    public CFData2[] telCFData2;
    public FACData2[] telFACData2;
    public int telCLIRState;
    public int telCLIRNWState;
    public int telServiceStat;
    public String telResponseText;
    
    public SuppServiceResponseStruct() {
        this.telCWResult = null;
        this.telCFData2 = null;
        this.telFACData2 = null;
        this.telCLIRState = 0;
        this.telCLIRNWState = 0;
        this.telServiceStat = 0;
        this.telResponseText = null;
    }
    
    public SuppServiceResponseStruct(final CWResult[] telCWResult, final CFData2[] telCFData2, final FACData2[] telFACData2, final int telCLIRState, final int telCLIRNWState, final int telServiceStat, final String telResponseText) {
        this.telCWResult = telCWResult;
        this.telCFData2 = telCFData2;
        this.telFACData2 = telFACData2;
        this.telCLIRState = telCLIRState;
        this.telCLIRNWState = telCLIRNWState;
        this.telServiceStat = telServiceStat;
        this.telResponseText = telResponseText;
    }
    
    public CWResult[] getTelCWResult() {
        return this.telCWResult;
    }
    
    public CFData2[] getTelCFData2() {
        return this.telCFData2;
    }
    
    public FACData2[] getTelFACData2() {
        return this.telFACData2;
    }
    
    public int getTelCLIRState() {
        return this.telCLIRState;
    }
    
    public int getTelCLIRNWState() {
        return this.telCLIRNWState;
    }
    
    public int getTelServiceStat() {
        return this.telServiceStat;
    }
    
    public String getTelResponseText() {
        return this.telResponseText;
    }
    
    public String toString() {
        final StringWriter stringWriter = new StringWriter();
        stringWriter.write("SuppServiceResponseStruct(");
        if (null == this.telCWResult) {
            stringWriter.write("<null>");
        }
        else {
            for (int i = 0; i < this.telCWResult.length; ++i) {
                stringWriter.write(this.telCWResult[i].toString());
            }
        }
        stringWriter.write(",");
        if (null == this.telCFData2) {
            stringWriter.write("<null>");
        }
        else {
            for (int j = 0; j < this.telCFData2.length; ++j) {
                stringWriter.write(this.telCFData2[j].toString());
            }
        }
        stringWriter.write(",");
        if (null == this.telFACData2) {
            stringWriter.write("<null>");
        }
        else {
            for (int k = 0; k < this.telFACData2.length; ++k) {
                stringWriter.write(this.telFACData2[k].toString());
            }
        }
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telCLIRState));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telCLIRNWState));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.telServiceStat));
        stringWriter.write(",");
        stringWriter.write(this.telResponseText);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

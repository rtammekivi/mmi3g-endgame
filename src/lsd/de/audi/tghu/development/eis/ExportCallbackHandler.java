// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.development.eis;

import de.audi.tghu.development.model.TLVDecoder;
import java.util.Collection;
import java.util.Iterator;
import java.io.IOException;
import java.io.FileNotFoundException;
import de.audi.commons.tools.LineWriter;
import java.io.File;
import java.text.DecimalFormat;
import java.util.ArrayList;
import de.audi.tghu.development.model.DecoderConsumer;
import de.audi.tghu.development.eis.EISCallbackHandler;
import de.audi.tghu.development.eis.ExportKey;
import de.audi.tghu.development.eis.ListEntry;

public class ExportCallbackHandler implements EISCallbackHandler, DecoderConsumer
{
    private static ExportCallbackHandler handler;
    ArrayList properties;
    private ArrayList exportKeys;
    private boolean exportRunning;
    
    public static ExportCallbackHandler getInstance() {
        if (ExportCallbackHandler.handler == null) {
            ExportCallbackHandler.handler = new ExportCallbackHandler();
        }
        return ExportCallbackHandler.handler;
    }
    
    private ExportCallbackHandler() {
        this.properties = null;
        this.exportKeys = null;
        this.exportRunning = false;
        this.properties = new ArrayList();
    }
    
    public int saveExport(final String s) {
        int n = 0;
        try {
            int n2 = 0;
            final DecimalFormat decimalFormat = new DecimalFormat("000");
            File file = null;
            do {
                final String format = decimalFormat.format(n2);
                file = new File(s + "." + format);
                ++n2;
            } while (file != null && file.exists());
            final LineWriter lineWriter = new LineWriter(file);
            final Iterator iterator = this.properties.iterator();
            ListEntry listEntry;
            Object key;
            Object value;
            while (iterator.hasNext()) {
                listEntry = (ListEntry)iterator.next();
                key = listEntry.getKey();
                value = listEntry.getValue();
                if (key == null && value != null) {
                    lineWriter.writeln("  " + value);
                }
                if (key != null && value == null) {
                    lineWriter.writeln(key + ":");
                }
                if (key != null && value != null) {
                    lineWriter.writeln(key + "=" + value);
                }
            }
            lineWriter.close();
            this.properties.clear();
        }
        catch (final FileNotFoundException ex) {
            n = -1;
        }
        catch (final IOException ex2) {
            n = -2;
        }
        return n;
    }
    
    private ExportKey toBeExported(final ExportKey exportKey) {
        if (this.exportKeys != null && this.exportRunning == true) {
            synchronized (this.exportKeys) {
                if (this.exportKeys.size() == 0) {
                    this.exportRunning = false;
                    return null;
                }
                final Iterator iterator = this.exportKeys.iterator();
                ExportKey exportKey2;
                while (iterator.hasNext()) {
                    exportKey2 = (ExportKey)iterator.next();
                    if (exportKey2.equals(exportKey)) {
                        this.exportKeys.remove(exportKey2);
                        return exportKey2;
                    }
                }
            }
        }
        return null;
    }
    
    public void startExport() {
        this.exportRunning = true;
    }
    
    public void stopExport() {
        this.exportRunning = false;
    }
    
    public void setExportKeys(final ArrayList exportKeys) {
        synchronized (exportKeys) {
            if (this.exportKeys != null) {
                this.exportKeys.addAll(exportKeys);
            }
            else {
                this.exportKeys = exportKeys;
            }
        }
        this.exportRunning = true;
    }
    
    public void updateInt(int n, int n2, long l, int n3) {
        ExportKey exportKey = new ExportKey(n2, l);
        if ((exportKey = this.toBeExported(exportKey)) != null) {
            this.properties.add(new ListEntry(exportKey.getLabel(), String.valueOf(n3)));
        }
    }
    
    public void updateString(int n, int n2, long l, String string) {
        ExportKey exportKey = new ExportKey(n2, l);
        if ((exportKey = this.toBeExported(exportKey)) != null) {
            this.properties.add(new ListEntry(exportKey.getLabel(), string));
        }
    }
    
    public void updateObject(int n, int n2, long l, byte[] byArray) {
        ExportKey exportKey = new ExportKey(n2, l);
        if ((exportKey = this.toBeExported(exportKey)) != null) {
            this.properties.add(new ListEntry(exportKey.getLabel(), null));
            TLVDecoder tLVDecoder = new TLVDecoder(byArray, this);
            tLVDecoder.decode();
        }
    }
    
    public void consumeElement(final int n, final Object o) {
        switch (n) {
            case 3: {
                this.properties.add(new ListEntry(null, String.valueOf(o)));
                break;
            }
            case 8: {
                this.properties.add(new ListEntry(null, (String)o));
                break;
            }
        }
    }
    
    public void updateIntArray(int n, int n2, long l, int[] nArray) {
        ExportKey exportKey = new ExportKey(n2, l);
        if ((exportKey = this.toBeExported(exportKey)) != null) {
            this.properties.add(new ListEntry(exportKey.getLabel(), nArray.toString()));
        }
    }
    
    public void handleError(final int n, final int n2, final long n3, final String s) {
    }
    
    static {
        ExportCallbackHandler.handler = null;
    }
}

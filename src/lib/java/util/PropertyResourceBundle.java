// 
// Decompiled by Procyon v0.6.0
// 

package java.util;

import java.io.IOException;
import java.io.InputStream;

public class PropertyResourceBundle extends ResourceBundle
{
    final Properties resources;
    
    public PropertyResourceBundle(final InputStream inputStream) throws IOException {
        (this.resources = new Properties()).load(inputStream);
    }
    
    public Enumeration getKeys() {
        if (super.parent == null) {
            return this.resources.keys();
        }
        return new Enumeration() {
            Enumeration local = PropertyResourceBundle.this.resources.keys();
            Enumeration pEnum = PropertyResourceBundle.this.parent.getKeys();
            Object nextElement = null;
            
            private boolean findNext() {
                if (this.nextElement != null) {
                    return true;
                }
                while (this.pEnum.hasMoreElements()) {
                    final String nextElement = (String)this.pEnum.nextElement();
                    if (!PropertyResourceBundle.this.resources.containsKey(nextElement)) {
                        this.nextElement = nextElement;
                        return true;
                    }
                }
                return false;
            }
            
            public boolean hasMoreElements() {
                return this.local.hasMoreElements() || this.findNext();
            }
            
            public Object nextElement() {
                if (this.local.hasMoreElements()) {
                    return this.local.nextElement();
                }
                if (this.findNext()) {
                    final Object nextElement = this.nextElement;
                    this.nextElement = null;
                    return nextElement;
                }
                return this.pEnum.nextElement();
            }
        };
    }
    
    public Object handleGetObject(final String s) {
        return this.resources.get(s);
    }
}

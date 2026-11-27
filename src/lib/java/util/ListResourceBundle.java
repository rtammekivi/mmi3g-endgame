// 
// Decompiled by Procyon v0.6.0
// 

package java.util;

public abstract class ListResourceBundle extends ResourceBundle
{
    Hashtable table;
    
    protected abstract Object[][] getContents();
    
    public Enumeration getKeys() {
        if (this.table == null) {
            this.initializeTable();
        }
        if (super.parent == null) {
            return this.table.keys();
        }
        return new Enumeration() {
            Enumeration local = ListResourceBundle.this.table.keys();
            Enumeration pEnum = ListResourceBundle.this.parent.getKeys();
            Object nextElement = null;
            
            private boolean findNext() {
                if (this.nextElement != null) {
                    return true;
                }
                while (this.pEnum.hasMoreElements()) {
                    final String nextElement = (String)this.pEnum.nextElement();
                    if (!ListResourceBundle.this.table.containsKey(nextElement)) {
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
    
    public final Object handleGetObject(final String s) {
        if (this.table == null) {
            this.initializeTable();
        }
        return this.table.get(s);
    }
    
    private synchronized void initializeTable() {
        if (this.table == null) {
            final Object[][] contents = this.getContents();
            this.table = new Hashtable((contents.length / 3 << 2) + 3);
            for (int i = 0; i < contents.length; ++i) {
                this.table.put(contents[i][0], contents[i][1]);
            }
        }
    }
}

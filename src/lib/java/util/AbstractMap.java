// 
// Decompiled by Procyon v0.6.0
// 

package java.util;

public abstract class AbstractMap implements Map
{
    Set keySet;
    Collection valuesCollection;
    
    protected AbstractMap() {
        this.keySet = null;
        this.valuesCollection = null;
    }
    
    public void clear() {
        this.entrySet().clear();
    }
    
    public boolean containsKey(final Object o) {
        final Iterator iterator = this.entrySet().iterator();
        if (o != null) {
            while (iterator.hasNext()) {
                if (o.equals(((Entry)iterator.next()).getKey())) {
                    return true;
                }
            }
        }
        else {
            while (iterator.hasNext()) {
                if (((Entry)iterator.next()).getKey() == null) {
                    return true;
                }
            }
        }
        return false;
    }
    
    public boolean containsValue(final Object o) {
        final Iterator iterator = this.entrySet().iterator();
        if (o != null) {
            while (iterator.hasNext()) {
                if (o.equals(((Entry)iterator.next()).getValue())) {
                    return true;
                }
            }
        }
        else {
            while (iterator.hasNext()) {
                if (((Entry)iterator.next()).getValue() == null) {
                    return true;
                }
            }
        }
        return false;
    }
    
    public abstract Set entrySet();
    
    public boolean equals(final Object o) {
        if (this == o) {
            return true;
        }
        if (!(o instanceof Map)) {
            return false;
        }
        final Map map = (Map)o;
        if (this.size() != map.size()) {
            return false;
        }
        final Set entrySet = map.entrySet();
        final Iterator iterator = this.entrySet().iterator();
        while (iterator.hasNext()) {
            if (!entrySet.contains(iterator.next())) {
                return false;
            }
        }
        return true;
    }
    
    public Object get(final Object o) {
        final Iterator iterator = this.entrySet().iterator();
        if (o != null) {
            while (iterator.hasNext()) {
                final Entry entry = (Entry)iterator.next();
                if (o.equals(entry.getKey())) {
                    return entry.getValue();
                }
            }
        }
        else {
            while (iterator.hasNext()) {
                final Entry entry2 = (Entry)iterator.next();
                if (entry2.getKey() == null) {
                    return entry2.getValue();
                }
            }
        }
        return null;
    }
    
    public int hashCode() {
        int n = 0;
        final Iterator iterator = this.entrySet().iterator();
        while (iterator.hasNext()) {
            n += iterator.next().hashCode();
        }
        return n;
    }
    
    public boolean isEmpty() {
        return this.size() == 0;
    }
    
    public Set keySet() {
        if (this.keySet == null) {
            this.keySet = new AbstractSet() {
                public boolean contains(final Object o) {
                    return AbstractMap.this.containsKey(o);
                }
                
                public int size() {
                    return AbstractMap.this.size();
                }
                
                public Iterator iterator() {
                    return new Iterator() {
                        Iterator setIterator = AbstractMap.this.entrySet().iterator();
                        
                        public boolean hasNext() {
                            return this.setIterator.hasNext();
                        }
                        
                        public Object next() {
                            return ((Entry)this.setIterator.next()).getKey();
                        }
                        
                        public void remove() {
                            this.setIterator.remove();
                        }
                    };
                }
            };
        }
        return this.keySet;
    }
    
    public Object put(final Object o, final Object o2) {
        throw new UnsupportedOperationException();
    }
    
    public void putAll(final Map map) {
        final Iterator iterator = map.entrySet().iterator();
        while (iterator.hasNext()) {
            final Entry entry = (Entry)iterator.next();
            this.put(entry.getKey(), entry.getValue());
        }
    }
    
    public Object remove(final Object o) {
        final Iterator iterator = this.entrySet().iterator();
        if (o != null) {
            while (iterator.hasNext()) {
                final Entry entry = (Entry)iterator.next();
                if (o.equals(entry.getKey())) {
                    iterator.remove();
                    return entry.getValue();
                }
            }
        }
        else {
            while (iterator.hasNext()) {
                final Entry entry2 = (Entry)iterator.next();
                if (entry2.getKey() == null) {
                    iterator.remove();
                    return entry2.getValue();
                }
            }
        }
        return null;
    }
    
    public int size() {
        return this.entrySet().size();
    }
    
    public String toString() {
        if (this.isEmpty()) {
            return "{}";
        }
        final StringBuffer sb = new StringBuffer(this.size() * 28);
        sb.append('{');
        final Iterator iterator = this.entrySet().iterator();
        while (iterator.hasNext()) {
            final Entry entry = (Entry)iterator.next();
            final Object key = entry.getKey();
            if (key != this) {
                sb.append(key);
            }
            else {
                sb.append("(this Map)");
            }
            sb.append('=');
            final Object value = entry.getValue();
            if (value != this) {
                sb.append(value);
            }
            else {
                sb.append("(this Map)");
            }
            sb.append(", ");
        }
        if (sb.length() > 1) {
            sb.setLength(sb.length() - 2);
        }
        sb.append('}');
        return sb.toString();
    }
    
    public Collection values() {
        if (this.valuesCollection == null) {
            this.valuesCollection = new AbstractCollection() {
                public int size() {
                    return AbstractMap.this.size();
                }
                
                public boolean contains(final Object o) {
                    return AbstractMap.this.containsValue(o);
                }
                
                public Iterator iterator() {
                    return new Iterator() {
                        Iterator setIterator = AbstractMap.this.entrySet().iterator();
                        
                        public boolean hasNext() {
                            return this.setIterator.hasNext();
                        }
                        
                        public Object next() {
                            return ((Entry)this.setIterator.next()).getValue();
                        }
                        
                        public void remove() {
                            this.setIterator.remove();
                        }
                    };
                }
            };
        }
        return this.valuesCollection;
    }
    
    protected Object clone() throws CloneNotSupportedException {
        final AbstractMap abstractMap = (AbstractMap)super.clone();
        abstractMap.keySet = null;
        abstractMap.valuesCollection = null;
        return abstractMap;
    }
}

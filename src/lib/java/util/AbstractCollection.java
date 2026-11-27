// 
// Decompiled by Procyon v0.6.0
// 

package java.util;

import java.lang.reflect.Array;

public abstract class AbstractCollection implements Collection
{
    protected AbstractCollection() {
    }
    
    public boolean add(final Object o) {
        throw new UnsupportedOperationException();
    }
    
    public boolean addAll(final Collection collection) {
        boolean b = false;
        final Iterator iterator = collection.iterator();
        while (iterator.hasNext()) {
            if (this.add(iterator.next())) {
                b = true;
            }
        }
        return b;
    }
    
    public void clear() {
        final Iterator iterator = this.iterator();
        while (iterator.hasNext()) {
            iterator.next();
            iterator.remove();
        }
    }
    
    public boolean contains(final Object o) {
        final Iterator iterator = this.iterator();
        if (o != null) {
            while (iterator.hasNext()) {
                if (o.equals(iterator.next())) {
                    return true;
                }
            }
        }
        else {
            while (iterator.hasNext()) {
                if (iterator.next() == null) {
                    return true;
                }
            }
        }
        return false;
    }
    
    public boolean containsAll(final Collection collection) {
        final Iterator iterator = collection.iterator();
        while (iterator.hasNext()) {
            if (!this.contains(iterator.next())) {
                return false;
            }
        }
        return true;
    }
    
    public boolean isEmpty() {
        return this.size() == 0;
    }
    
    public abstract Iterator iterator();
    
    public boolean remove(final Object o) {
        final Iterator iterator = this.iterator();
        if (o != null) {
            while (iterator.hasNext()) {
                if (o.equals(iterator.next())) {
                    iterator.remove();
                    return true;
                }
            }
        }
        else {
            while (iterator.hasNext()) {
                if (iterator.next() == null) {
                    iterator.remove();
                    return true;
                }
            }
        }
        return false;
    }
    
    public boolean removeAll(final Collection collection) {
        boolean b = false;
        final Iterator iterator = this.iterator();
        while (iterator.hasNext()) {
            if (collection.contains(iterator.next())) {
                iterator.remove();
                b = true;
            }
        }
        return b;
    }
    
    public boolean retainAll(final Collection collection) {
        boolean b = false;
        final Iterator iterator = this.iterator();
        while (iterator.hasNext()) {
            if (!collection.contains(iterator.next())) {
                iterator.remove();
                b = true;
            }
        }
        return b;
    }
    
    public abstract int size();
    
    public Object[] toArray() {
        int size;
        int i;
        Iterator iterator;
        Object[] array;
        for (size = this.size(), i = 0, iterator = this.iterator(), array = new Object[size]; i < size; array[i++] = iterator.next()) {}
        return array;
    }
    
    public Object[] toArray(Object[] array) {
        final int size = this.size();
        int i = 0;
        final Iterator iterator = this.iterator();
        if (size > array.length) {
            array = (Object[])Array.newInstance(array.getClass().getComponentType(), size);
        }
        while (i < size) {
            array[i++] = iterator.next();
        }
        if (i < array.length) {
            array[i] = null;
        }
        return array;
    }
    
    public String toString() {
        if (this.isEmpty()) {
            return "[]";
        }
        final StringBuffer sb = new StringBuffer(this.size() * 16);
        sb.append('[');
        final Iterator iterator = this.iterator();
        while (iterator.hasNext()) {
            final Object next = iterator.next();
            if (next != this) {
                sb.append(next);
            }
            else {
                sb.append("(this Collection)");
            }
            sb.append(", ");
        }
        if (sb.length() > 1) {
            sb.setLength(sb.length() - 2);
        }
        sb.append(']');
        return sb.toString();
    }
}

// 
// Decompiled by Procyon v0.6.0
// 

package java.util;

public abstract class AbstractList extends AbstractCollection implements List
{
    protected transient int modCount;
    
    protected AbstractList() {
        this.modCount = 0;
    }
    
    public void add(final int n, final Object o) {
        throw new UnsupportedOperationException();
    }
    
    public boolean add(final Object o) {
        this.add(this.size(), o);
        return true;
    }
    
    public boolean addAll(int n, final Collection collection) {
        final Iterator iterator = collection.iterator();
        while (iterator.hasNext()) {
            this.add(n++, iterator.next());
        }
        return !collection.isEmpty();
    }
    
    public void clear() {
        this.removeRange(0, this.size());
    }
    
    public boolean equals(final Object o) {
        if (this == o) {
            return true;
        }
        if (!(o instanceof List)) {
            return false;
        }
        final List list = (List)o;
        if (list.size() != this.size()) {
            return false;
        }
        final Iterator iterator = this.iterator();
        final Iterator iterator2 = list.iterator();
        while (iterator.hasNext()) {
            final Object next = iterator.next();
            final Object next2 = iterator2.next();
            if (next == null) {
                if (next2 == null) {
                    continue;
                }
            }
            else if (next.equals(next2)) {
                continue;
            }
            return false;
        }
        return true;
    }
    
    public abstract Object get(final int p0);
    
    public int hashCode() {
        int n = 1;
        final Iterator iterator = this.iterator();
        while (iterator.hasNext()) {
            final Object next = iterator.next();
            n = 31 * n + ((next == null) ? 0 : next.hashCode());
        }
        return n;
    }
    
    public int indexOf(final Object o) {
        final ListIterator listIterator = this.listIterator();
        if (o != null) {
            while (listIterator.hasNext()) {
                if (o.equals(listIterator.next())) {
                    return listIterator.previousIndex();
                }
            }
        }
        else {
            while (listIterator.hasNext()) {
                if (listIterator.next() == null) {
                    return listIterator.previousIndex();
                }
            }
        }
        return -1;
    }
    
    public Iterator iterator() {
        return new SimpleListIterator();
    }
    
    public int lastIndexOf(final Object o) {
        final ListIterator listIterator = this.listIterator(this.size());
        if (o != null) {
            while (listIterator.hasPrevious()) {
                if (o.equals(listIterator.previous())) {
                    return listIterator.nextIndex();
                }
            }
        }
        else {
            while (listIterator.hasPrevious()) {
                if (listIterator.previous() == null) {
                    return listIterator.nextIndex();
                }
            }
        }
        return -1;
    }
    
    public ListIterator listIterator() {
        return this.listIterator(0);
    }
    
    public ListIterator listIterator(final int n) {
        return new FullListIterator(n);
    }
    
    public Object remove(final int n) {
        throw new UnsupportedOperationException();
    }
    
    protected void removeRange(final int n, final int n2) {
        final ListIterator listIterator = this.listIterator(n);
        for (int i = n; i < n2; ++i) {
            listIterator.next();
            listIterator.remove();
        }
    }
    
    public Object set(final int n, final Object o) {
        throw new UnsupportedOperationException();
    }
    
    public List subList(final int n, final int n2) {
        if (n < 0 || n2 > this.size()) {
            throw new IndexOutOfBoundsException();
        }
        if (n <= n2) {
            return new SubAbstractList(this, n, n2);
        }
        throw new IllegalArgumentException();
    }
    
    private static class SubAbstractList extends AbstractList
    {
        private final AbstractList fullList;
        private int offset;
        private int size;
        
        SubAbstractList(final AbstractList fullList, final int offset, final int n) {
            this.fullList = fullList;
            super.modCount = this.fullList.modCount;
            this.offset = offset;
            this.size = n - offset;
        }
        
        public void add(final int n, final Object o) {
            if (super.modCount != this.fullList.modCount) {
                throw new ConcurrentModificationException();
            }
            if (n >= 0 && n <= this.size) {
                this.fullList.add(n + this.offset, o);
                ++this.size;
                super.modCount = this.fullList.modCount;
                return;
            }
            throw new IndexOutOfBoundsException();
        }
        
        public boolean addAll(final int n, final Collection collection) {
            if (super.modCount != this.fullList.modCount) {
                throw new ConcurrentModificationException();
            }
            if (n >= 0 && n <= this.size) {
                final boolean addAll = this.fullList.addAll(n + this.offset, collection);
                if (addAll) {
                    this.size += collection.size();
                    super.modCount = this.fullList.modCount;
                }
                return addAll;
            }
            throw new IndexOutOfBoundsException();
        }
        
        public boolean addAll(final Collection collection) {
            if (super.modCount == this.fullList.modCount) {
                final boolean addAll = this.fullList.addAll(this.size, collection);
                if (addAll) {
                    this.size += collection.size();
                    super.modCount = this.fullList.modCount;
                }
                return addAll;
            }
            throw new ConcurrentModificationException();
        }
        
        public Object get(final int n) {
            if (super.modCount != this.fullList.modCount) {
                throw new ConcurrentModificationException();
            }
            if (n >= 0 && n <= this.size) {
                return this.fullList.get(n + this.offset);
            }
            throw new IndexOutOfBoundsException();
        }
        
        public Iterator iterator() {
            return this.listIterator(0);
        }
        
        public ListIterator listIterator(final int n) {
            if (super.modCount != this.fullList.modCount) {
                throw new ConcurrentModificationException();
            }
            if (n >= 0 && n <= this.size) {
                return new SubAbstractListIterator(this.fullList.listIterator(n + this.offset), this, this.offset, this.size);
            }
            throw new IndexOutOfBoundsException();
        }
        
        public Object remove(final int n) {
            if (super.modCount != this.fullList.modCount) {
                throw new ConcurrentModificationException();
            }
            if (n >= 0 && n <= this.size) {
                final Object remove = this.fullList.remove(n + this.offset);
                --this.size;
                super.modCount = this.fullList.modCount;
                return remove;
            }
            throw new IndexOutOfBoundsException();
        }
        
        protected void removeRange(final int n, final int n2) {
            if (n != n2) {
                if (super.modCount != this.fullList.modCount) {
                    throw new ConcurrentModificationException();
                }
                this.fullList.removeRange(n + this.offset, n2 + this.offset);
                this.size -= n2 - n;
                super.modCount = this.fullList.modCount;
            }
        }
        
        public Object set(final int n, final Object o) {
            if (super.modCount != this.fullList.modCount) {
                throw new ConcurrentModificationException();
            }
            if (n >= 0 && n <= this.size) {
                return this.fullList.set(n + this.offset, o);
            }
            throw new IndexOutOfBoundsException();
        }
        
        public int size() {
            return this.size;
        }
        
        void sizeChanged(final boolean b) {
            if (b) {
                ++this.size;
            }
            else {
                --this.size;
            }
            super.modCount = this.fullList.modCount;
        }
        
        private static final class SubAbstractListIterator implements ListIterator
        {
            private final SubAbstractList subList;
            private final ListIterator iterator;
            private int start;
            private int end;
            
            SubAbstractListIterator(final ListIterator iterator, final SubAbstractList subList, final int start, final int n) {
                this.iterator = iterator;
                this.subList = subList;
                this.start = start;
                this.end = this.start + n;
            }
            
            public void add(final Object o) {
                this.iterator.add(o);
                this.subList.sizeChanged(true);
                ++this.end;
            }
            
            public boolean hasNext() {
                return this.iterator.nextIndex() < this.end;
            }
            
            public boolean hasPrevious() {
                return this.iterator.previousIndex() >= this.start;
            }
            
            public Object next() {
                if (this.iterator.nextIndex() < this.end) {
                    return this.iterator.next();
                }
                throw new NoSuchElementException();
            }
            
            public int nextIndex() {
                return this.iterator.nextIndex() - this.start;
            }
            
            public Object previous() {
                if (this.iterator.previousIndex() >= this.start) {
                    return this.iterator.previous();
                }
                throw new NoSuchElementException();
            }
            
            public int previousIndex() {
                final int previousIndex = this.iterator.previousIndex();
                if (previousIndex >= this.start) {
                    return previousIndex - this.start;
                }
                return -1;
            }
            
            public void remove() {
                this.iterator.remove();
                this.subList.sizeChanged(false);
                --this.end;
            }
            
            public void set(final Object o) {
                this.iterator.set(o);
            }
        }
    }
    
    private final class FullListIterator extends SimpleListIterator implements ListIterator
    {
        FullListIterator(final int n) {
            if (n >= 0 && n <= AbstractList.this.size()) {
                super.pos = n - 1;
                return;
            }
            throw new IndexOutOfBoundsException();
        }
        
        public void add(final Object o) {
            if (super.expectedModCount == AbstractList.this.modCount) {
                try {
                    AbstractList.this.add(super.pos + 1, o);
                }
                catch (final IndexOutOfBoundsException ex) {
                    throw new NoSuchElementException();
                }
                ++super.pos;
                super.lastPosition = -1;
                if (AbstractList.this.modCount != super.expectedModCount) {
                    ++super.expectedModCount;
                }
                return;
            }
            throw new ConcurrentModificationException();
        }
        
        public boolean hasPrevious() {
            return super.pos >= 0;
        }
        
        public int nextIndex() {
            return super.pos + 1;
        }
        
        public Object previous() {
            if (super.expectedModCount == AbstractList.this.modCount) {
                try {
                    final Object value = AbstractList.this.get(super.pos);
                    super.lastPosition = super.pos;
                    --super.pos;
                    return value;
                }
                catch (final IndexOutOfBoundsException ex) {
                    throw new NoSuchElementException();
                }
            }
            throw new ConcurrentModificationException();
        }
        
        public int previousIndex() {
            return super.pos;
        }
        
        public void set(final Object o) {
            if (super.expectedModCount == AbstractList.this.modCount) {
                try {
                    AbstractList.this.set(super.lastPosition, o);
                    return;
                }
                catch (final IndexOutOfBoundsException ex) {
                    throw new IllegalStateException();
                }
            }
            throw new ConcurrentModificationException();
        }
    }
    
    private class SimpleListIterator implements Iterator
    {
        int pos;
        int expectedModCount;
        int lastPosition;
        
        SimpleListIterator() {
            this.pos = -1;
            this.lastPosition = -1;
            this.expectedModCount = AbstractList.this.modCount;
        }
        
        public boolean hasNext() {
            return this.pos + 1 < AbstractList.this.size();
        }
        
        public Object next() {
            if (this.expectedModCount == AbstractList.this.modCount) {
                try {
                    final Object value = AbstractList.this.get(this.pos + 1);
                    this.lastPosition = ++this.pos;
                    return value;
                }
                catch (final IndexOutOfBoundsException ex) {
                    throw new NoSuchElementException();
                }
            }
            throw new ConcurrentModificationException();
        }
        
        public void remove() {
            if (this.expectedModCount == AbstractList.this.modCount) {
                try {
                    AbstractList.this.remove(this.lastPosition);
                }
                catch (final IndexOutOfBoundsException ex) {
                    throw new IllegalStateException();
                }
                if (AbstractList.this.modCount != this.expectedModCount) {
                    ++this.expectedModCount;
                }
                if (this.pos == this.lastPosition) {
                    --this.pos;
                }
                this.lastPosition = -1;
                return;
            }
            throw new ConcurrentModificationException();
        }
    }
}

// 
// Decompiled by Procyon v0.6.0
// 

package java.util;

import java.io.ObjectInputStream;
import java.io.IOException;
import java.io.ObjectOutputStream;
import java.lang.reflect.Array;
import java.io.Serializable;

public class LinkedList extends AbstractSequentialList implements List, Cloneable, Serializable
{
    private static final long serialVersionUID = 876323262645176354L;
    transient int size;
    transient Link voidLink;
    
    public LinkedList() {
        this.size = 0;
        this.voidLink = new Link(null, null, null);
        final Link voidLink = this.voidLink;
        voidLink.previous = voidLink;
        final Link voidLink2 = this.voidLink;
        voidLink2.next = voidLink2;
    }
    
    public LinkedList(final Collection collection) {
        this();
        this.addAll(collection);
    }
    
    public void add(final int n, final Object o) {
        if (n >= 0 && n <= this.size) {
            Link link = this.voidLink;
            if (n < this.size / 2) {
                for (int i = 0; i <= n; ++i) {
                    link = link.next;
                }
            }
            else {
                for (int j = this.size; j > n; --j) {
                    link = link.previous;
                }
            }
            final Link previous = link.previous;
            final Link link2 = new Link(o, previous, link);
            previous.next = link2;
            link.previous = link2;
            ++this.size;
            ++super.modCount;
            return;
        }
        throw new IndexOutOfBoundsException();
    }
    
    public boolean add(final Object o) {
        final Link previous = this.voidLink.previous;
        final Link link = new Link(o, previous, this.voidLink);
        this.voidLink.previous = link;
        previous.next = link;
        ++this.size;
        ++super.modCount;
        return true;
    }
    
    public boolean addAll(final int n, final Collection collection) {
        final int size = collection.size();
        if (size == 0) {
            return false;
        }
        if (n >= 0 && n <= this.size) {
            Link previous = this.voidLink;
            if (n < this.size / 2) {
                for (int i = 0; i < n; ++i) {
                    previous = previous.next;
                }
            }
            else {
                for (int j = this.size; j >= n; --j) {
                    previous = previous.previous;
                }
            }
            final Link next = previous.next;
            final Iterator iterator = collection.iterator();
            while (iterator.hasNext()) {
                final Link next2 = new Link(iterator.next(), previous, null);
                previous.next = next2;
                previous = next2;
            }
            previous.next = next;
            next.previous = previous;
            this.size += size;
            ++super.modCount;
            return true;
        }
        throw new IndexOutOfBoundsException();
    }
    
    public boolean addAll(final Collection collection) {
        final int size = collection.size();
        if (size == 0) {
            return false;
        }
        Link previous = this.voidLink.previous;
        final Iterator iterator = collection.iterator();
        while (iterator.hasNext()) {
            final Link next = new Link(iterator.next(), previous, null);
            previous.next = next;
            previous = next;
        }
        previous.next = this.voidLink;
        this.voidLink.previous = previous;
        this.size += size;
        ++super.modCount;
        return true;
    }
    
    public void addFirst(final Object o) {
        final Link next = this.voidLink.next;
        final Link link = new Link(o, this.voidLink, next);
        this.voidLink.next = link;
        next.previous = link;
        ++this.size;
        ++super.modCount;
    }
    
    public void addLast(final Object o) {
        final Link previous = this.voidLink.previous;
        final Link link = new Link(o, previous, this.voidLink);
        this.voidLink.previous = link;
        previous.next = link;
        ++this.size;
        ++super.modCount;
    }
    
    public void clear() {
        if (this.size > 0) {
            this.size = 0;
            final Link voidLink = this.voidLink;
            voidLink.next = voidLink;
            final Link voidLink2 = this.voidLink;
            voidLink2.previous = voidLink2;
            ++super.modCount;
        }
    }
    
    public Object clone() {
        return new LinkedList(this);
    }
    
    public boolean contains(final Object o) {
        Link link = this.voidLink.next;
        if (o != null) {
            while (link != this.voidLink) {
                if (o.equals(link.data)) {
                    return true;
                }
                link = link.next;
            }
        }
        else {
            while (link != this.voidLink) {
                if (link.data == null) {
                    return true;
                }
                link = link.next;
            }
        }
        return false;
    }
    
    public Object get(final int n) {
        if (n >= 0 && n < this.size) {
            Link link = this.voidLink;
            if (n < this.size / 2) {
                for (int i = 0; i <= n; ++i) {
                    link = link.next;
                }
            }
            else {
                for (int j = this.size; j > n; --j) {
                    link = link.previous;
                }
            }
            return link.data;
        }
        throw new IndexOutOfBoundsException();
    }
    
    public Object getFirst() {
        final Link next = this.voidLink.next;
        if (next != this.voidLink) {
            return next.data;
        }
        throw new NoSuchElementException();
    }
    
    public Object getLast() {
        final Link previous = this.voidLink.previous;
        if (previous != this.voidLink) {
            return previous.data;
        }
        throw new NoSuchElementException();
    }
    
    public int indexOf(final Object o) {
        int n = 0;
        Link link = this.voidLink.next;
        if (o != null) {
            while (link != this.voidLink) {
                if (o.equals(link.data)) {
                    return n;
                }
                link = link.next;
                ++n;
            }
        }
        else {
            while (link != this.voidLink) {
                if (link.data == null) {
                    return n;
                }
                link = link.next;
                ++n;
            }
        }
        return -1;
    }
    
    public int lastIndexOf(final Object o) {
        int size = this.size;
        Link link = this.voidLink.previous;
        if (o != null) {
            while (link != this.voidLink) {
                --size;
                if (o.equals(link.data)) {
                    return size;
                }
                link = link.previous;
            }
        }
        else {
            while (link != this.voidLink) {
                --size;
                if (link.data == null) {
                    return size;
                }
                link = link.previous;
            }
        }
        return -1;
    }
    
    public ListIterator listIterator(final int n) {
        return new LinkIterator(this, n);
    }
    
    public Object remove(final int n) {
        if (n >= 0 && n < this.size) {
            Link link = this.voidLink;
            if (n < this.size / 2) {
                for (int i = 0; i <= n; ++i) {
                    link = link.next;
                }
            }
            else {
                for (int j = this.size; j > n; --j) {
                    link = link.previous;
                }
            }
            final Link previous = link.previous;
            final Link next = link.next;
            previous.next = next;
            next.previous = previous;
            --this.size;
            ++super.modCount;
            return link.data;
        }
        throw new IndexOutOfBoundsException();
    }
    
    public boolean remove(final Object o) {
        Link link = this.voidLink.next;
        if (o != null) {
            while (link != this.voidLink) {
                if (o.equals(link.data)) {
                    break;
                }
                link = link.next;
            }
        }
        else {
            while (link != this.voidLink && link.data != null) {
                link = link.next;
            }
        }
        if (link == this.voidLink) {
            return false;
        }
        final Link next = link.next;
        final Link previous = link.previous;
        previous.next = next;
        next.previous = previous;
        --this.size;
        ++super.modCount;
        return true;
    }
    
    public Object removeFirst() {
        final Link next = this.voidLink.next;
        if (next != this.voidLink) {
            final Link next2 = next.next;
            this.voidLink.next = next2;
            next2.previous = this.voidLink;
            --this.size;
            ++super.modCount;
            return next.data;
        }
        throw new NoSuchElementException();
    }
    
    public Object removeLast() {
        final Link previous = this.voidLink.previous;
        if (previous != this.voidLink) {
            final Link previous2 = previous.previous;
            this.voidLink.previous = previous2;
            previous2.next = this.voidLink;
            --this.size;
            ++super.modCount;
            return previous.data;
        }
        throw new NoSuchElementException();
    }
    
    public Object set(final int n, final Object data) {
        if (n >= 0 && n < this.size) {
            Link link = this.voidLink;
            if (n < this.size / 2) {
                for (int i = 0; i <= n; ++i) {
                    link = link.next;
                }
            }
            else {
                for (int j = this.size; j > n; --j) {
                    link = link.previous;
                }
            }
            final Object data2 = link.data;
            link.data = data;
            return data2;
        }
        throw new IndexOutOfBoundsException();
    }
    
    public int size() {
        return this.size;
    }
    
    public Object[] toArray() {
        int n = 0;
        final Object[] array = new Object[this.size];
        for (Link link = this.voidLink.next; link != this.voidLink; link = link.next) {
            array[n++] = link.data;
        }
        return array;
    }
    
    public Object[] toArray(Object[] array) {
        int n = 0;
        if (this.size > array.length) {
            array = (Object[])Array.newInstance(array.getClass().getComponentType(), this.size);
        }
        for (Link link = this.voidLink.next; link != this.voidLink; link = link.next) {
            array[n++] = link.data;
        }
        if (n < array.length) {
            array[n] = null;
        }
        return array;
    }
    
    private void writeObject(final ObjectOutputStream objectOutputStream) throws IOException {
        objectOutputStream.defaultWriteObject();
        objectOutputStream.writeInt(this.size);
        final Iterator iterator = this.iterator();
        while (iterator.hasNext()) {
            objectOutputStream.writeObject(iterator.next());
        }
    }
    
    private void readObject(final ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        objectInputStream.defaultReadObject();
        this.size = objectInputStream.readInt();
        this.voidLink = new Link(null, null, null);
        Link voidLink = this.voidLink;
        int size = this.size;
        while (--size >= 0) {
            final Link next = new Link(objectInputStream.readObject(), voidLink, null);
            voidLink.next = next;
            voidLink = next;
        }
        voidLink.next = this.voidLink;
        this.voidLink.previous = voidLink;
    }
    
    private static final class Link
    {
        Object data;
        Link previous;
        Link next;
        
        Link(final Object data, final Link previous, final Link next) {
            this.data = data;
            this.previous = previous;
            this.next = next;
        }
    }
    
    private static final class LinkIterator implements ListIterator
    {
        int pos;
        int expectedModCount;
        final LinkedList list;
        Link link;
        Link lastLink;
        
        LinkIterator(final LinkedList list, final int n) {
            this.list = list;
            this.expectedModCount = this.list.modCount;
            if (n >= 0 && n <= this.list.size) {
                this.link = this.list.voidLink;
                if (n < this.list.size / 2) {
                    this.pos = -1;
                    while (this.pos + 1 < n) {
                        this.link = this.link.next;
                        ++this.pos;
                    }
                }
                else {
                    this.pos = this.list.size;
                    while (this.pos >= n) {
                        this.link = this.link.previous;
                        --this.pos;
                    }
                }
                return;
            }
            throw new IndexOutOfBoundsException();
        }
        
        public void add(final Object o) {
            if (this.expectedModCount == this.list.modCount) {
                final Link next = this.link.next;
                final Link link = new Link(o, this.link, next);
                this.link.next = link;
                next.previous = link;
                this.link = link;
                this.lastLink = null;
                ++this.pos;
                ++this.expectedModCount;
                final LinkedList list = this.list;
                ++list.size;
                final LinkedList list2 = this.list;
                ++list2.modCount;
                return;
            }
            throw new ConcurrentModificationException();
        }
        
        public boolean hasNext() {
            return this.link.next != this.list.voidLink;
        }
        
        public boolean hasPrevious() {
            return this.link != this.list.voidLink;
        }
        
        public Object next() {
            if (this.expectedModCount != this.list.modCount) {
                throw new ConcurrentModificationException();
            }
            final Link next = this.link.next;
            if (next != this.list.voidLink) {
                final Link link = next;
                this.link = link;
                this.lastLink = link;
                ++this.pos;
                return this.link.data;
            }
            throw new NoSuchElementException();
        }
        
        public int nextIndex() {
            return this.pos + 1;
        }
        
        public Object previous() {
            if (this.expectedModCount != this.list.modCount) {
                throw new ConcurrentModificationException();
            }
            if (this.link != this.list.voidLink) {
                this.lastLink = this.link;
                this.link = this.link.previous;
                --this.pos;
                return this.lastLink.data;
            }
            throw new NoSuchElementException();
        }
        
        public int previousIndex() {
            return this.pos;
        }
        
        public void remove() {
            if (this.expectedModCount != this.list.modCount) {
                throw new ConcurrentModificationException();
            }
            if (this.lastLink != null) {
                final Link next = this.lastLink.next;
                final Link previous = this.lastLink.previous;
                next.previous = previous;
                previous.next = next;
                if (this.lastLink == this.link) {
                    --this.pos;
                }
                this.link = previous;
                this.lastLink = null;
                ++this.expectedModCount;
                final LinkedList list = this.list;
                --list.size;
                final LinkedList list2 = this.list;
                ++list2.modCount;
                return;
            }
            throw new IllegalStateException();
        }
        
        public void set(final Object data) {
            if (this.expectedModCount != this.list.modCount) {
                throw new ConcurrentModificationException();
            }
            if (this.lastLink != null) {
                this.lastLink.data = data;
                return;
            }
            throw new IllegalStateException();
        }
    }
}

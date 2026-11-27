// 
// Decompiled by Procyon v0.6.0
// 

package java.util;

public class StringTokenizer implements Enumeration
{
    private final String string;
    private String delimiters;
    private final boolean returnDelimiters;
    private int position;
    
    public StringTokenizer(final String s) {
        this(s, " \t\n\r\f", false);
    }
    
    public StringTokenizer(final String s, final String s2) {
        this(s, s2, false);
    }
    
    public StringTokenizer(final String string, final String delimiters, final boolean returnDelimiters) {
        if (string != null) {
            this.string = string;
            this.delimiters = delimiters;
            this.returnDelimiters = returnDelimiters;
            this.position = 0;
            return;
        }
        throw new NullPointerException();
    }
    
   	public int countTokens() {
   		int count = 0;
   		boolean inToken = false;
   		for (int i = position, length = string.length(); i < length; i++) {
   			if (delimiters.indexOf(string.charAt(i), 0) >= 0) {
   				if (returnDelimiters)
   					count++;
   				if (inToken) {
   					count++;
   					inToken = false;
   				}
   			} else {
   				inToken = true;
   			}
   		}
   		if (inToken)
   			count++;
   		return count;
   	}
    
    public boolean hasMoreElements() {
        return this.hasMoreTokens();
    }
    
    public boolean hasMoreTokens() {
        final int length = this.string.length();
        if (this.position < length) {
            if (this.returnDelimiters) {
                return true;
            }
            for (int i = this.position; i < length; ++i) {
                if (this.delimiters.indexOf(this.string.charAt(i), 0) == -1) {
                    return true;
                }
            }
        }
        return false;
    }
    
    public Object nextElement() {
        return this.nextToken();
    }
    
    public String nextToken() {
        int position = this.position;
        final int length = this.string.length();
        if (position < length) {
            if (this.returnDelimiters) {
                if (this.delimiters.indexOf(this.string.charAt(this.position), 0) >= 0) {
                    return String.valueOf(this.string.charAt(this.position++));
                }
                ++this.position;
                while (this.position < length) {
                    if (this.delimiters.indexOf(this.string.charAt(this.position), 0) >= 0) {
                        return this.string.substring(position, this.position);
                    }
                    ++this.position;
                }
                return this.string.substring(position);
            }
            else {
                while (position < length && this.delimiters.indexOf(this.string.charAt(position), 0) >= 0) {
                    ++position;
                }
                if ((this.position = position) < length) {
                    ++this.position;
                    while (this.position < length) {
                        if (this.delimiters.indexOf(this.string.charAt(this.position), 0) >= 0) {
                            return this.string.substring(position, this.position);
                        }
                        ++this.position;
                    }
                    return this.string.substring(position);
                }
            }
        }
        throw new NoSuchElementException();
    }
    
    public String nextToken(final String delimiters) {
        this.delimiters = delimiters;
        return this.nextToken();
    }
}

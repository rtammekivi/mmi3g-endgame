/*
 * Decompiled with CFR 0.152.
 */
package java.lang.reflect;

import com.ibm.oti.lang.reflect.ProxyClassFile;
import com.ibm.oti.util.Msg;
import java.io.Serializable;
import java.lang.ref.WeakReference;
import java.lang.reflect.InvocationHandler;
import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Modifier;
import java.util.HashMap;
import java.util.Map;
import java.util.WeakHashMap;

public class Proxy
implements Serializable {
    private static final long serialVersionUID = -2222568056686623797L;
    private static Map loaderCache = new WeakHashMap();
    private static Map proxyCache = new WeakHashMap();
    private static int NextClassNameIndex = 0;
    protected InvocationHandler h;

    private Proxy() {
    }

    protected Proxy(InvocationHandler invocationHandler) {
        this.h = invocationHandler;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
   	public static Class getProxyClass(ClassLoader loader, Class[] interfaces)
   			throws IllegalArgumentException {
   		// check that interfaces are a valid array of visible interfaces
   		if (interfaces == null)
   			throw new NullPointerException();
   		String commonPackageName = null;
   		for (int i = 0, length = interfaces.length; i < length; i++) {
   			Class next = interfaces[i];
   			if (next == null)
   				throw new NullPointerException();
   			String name = next.getName();
   			if (!next.isInterface())
   				throw new IllegalArgumentException(Msg.getString("K00ed", name));
   			if (loader != next.getClassLoader()) {
   				try {
   					if (next != Class.forName(name, false, loader))
   						throw new IllegalArgumentException(Msg.getString(
   								"K00ee", name));
   				} catch (ClassNotFoundException ex) {
   					throw new IllegalArgumentException(Msg.getString("K00ee",
   							name));
   				}
   			}
   			for (int j = i + 1; j < length; j++)
   				if (next == interfaces[j])
   					throw new IllegalArgumentException(Msg.getString("K00ef",
   							name));
   			if (!Modifier.isPublic(next.getModifiers())) {
   				int last = name.lastIndexOf('.');
   				String p = last == -1 ? "" : name.substring(0, last);
   				if (commonPackageName == null)
   					commonPackageName = p;
   				else if (!commonPackageName.equals(p))
   					throw new IllegalArgumentException(Msg.getString("K00f0"));
   			}
   		}
   
   		// search cache for matching proxy class using the class loader
   		synchronized (loaderCache) {
   			Map interfaceCache = (Map) loaderCache.get(loader);
   			if (interfaceCache == null)
   				loaderCache.put(loader, (interfaceCache = new HashMap()));
   
   			String interfaceKey = "";
   			if (interfaces.length == 1) {
   				interfaceKey = interfaces[0].getName();
   			} else {
   				StringBuffer names = new StringBuffer();
   				for (int i = 0, length = interfaces.length; i < length; i++) {
   					names.append(interfaces[i].getName());
   					names.append(' ');
   				}
   				interfaceKey = names.toString();
   			}
   
   			Class newClass;
   			WeakReference ref = (WeakReference) interfaceCache
   					.get(interfaceKey);
   			if (ref == null) {
   				String nextClassName = "$Proxy" + NextClassNameIndex++;
   				if (commonPackageName != null)
   					nextClassName = commonPackageName + "." + nextClassName;
   				byte[] classFileBytes = ProxyClassFile.generateBytes(
   						nextClassName, interfaces);
   				if (loader == null)
   					loader = ClassLoader.getSystemClassLoader();
   				newClass = defineClassImpl(loader, nextClassName.replace('.',
   						'/'), classFileBytes);
   				// Need a weak reference to the class so it can
   				// be unloaded if the class loader is discarded
   				interfaceCache.put(interfaceKey, new WeakReference(newClass));
   				synchronized (proxyCache) {
   					proxyCache.put(newClass, ""); // the value is unused
   				}
   			} else {
   				newClass = (Class) ref.get();
   			}
   			return newClass;
   		}
   	}

    public static Object newProxyInstance(ClassLoader classLoader, Class[] classArray, InvocationHandler invocationHandler) throws IllegalArgumentException {
        if (invocationHandler == null) throw new NullPointerException();
        try {
            Class clazz = Proxy.getProxyClass((ClassLoader)classLoader, (Class[])classArray);
            Class[] classArray2 = new Class[1];
            Class clazz2 = java.lang.reflect.InvocationHandler.class;
            classArray2[0] = clazz2;
            return clazz.getConstructor((Class[])classArray2).newInstance((Object[])new Object[]{invocationHandler});
        }
        catch (NoSuchMethodException noSuchMethodException) {
            throw new InternalError((String)noSuchMethodException.toString());
        }
        catch (IllegalAccessException illegalAccessException) {
            throw new InternalError((String)illegalAccessException.toString());
        }
        catch (InstantiationException instantiationException) {
            throw new InternalError((String)instantiationException.toString());
        }
        catch (InvocationTargetException invocationTargetException) {
            throw new InternalError((String)invocationTargetException.getTargetException().toString());
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public static boolean isProxyClass(Class clazz) {
        if (clazz == null) throw new NullPointerException();
        Map map = proxyCache;
        synchronized (map) {
            return proxyCache.containsKey((Object)clazz);
        }
    }

    public static InvocationHandler getInvocationHandler(Object object) throws IllegalArgumentException {
        if (!Proxy.isProxyClass((Class)object.getClass())) throw new IllegalArgumentException((String)Msg.getString((String)"K00f1"));
        return ((Proxy)object).h;
    }

    private static native Class defineClassImpl(ClassLoader var0, String var1, byte[] var2);
}


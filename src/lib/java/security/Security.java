/*
 * Decompiled with CFR 0.152.
 */
package java.security;

import com.ibm.oti.util.Msg;
import java.io.BufferedInputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.io.InputStream;
import java.security.AccessController;
import java.security.InvalidParameterException;
import java.security.Permission;
import java.security.PrivilegedAction;
import java.security.Provider;
import java.security.SecurityPermission;
import java.util.Enumeration;
import java.util.Hashtable;
import java.util.Iterator;
import java.util.Map;
import java.util.Properties;
import java.util.Set;
import java.util.Vector;

public final class Security {
    private static final String[] defaultProperties = new String[]{"package.access", "com.ibm.oti.", "policy.provider", "com.ibm.oti.util.DefaultPolicy", "security.provider.1", "com.ibm.oti.security.provider.OTI"};
    private static final Properties securityProperties = Security.loadSecurityProperties();
    private static final Vector providersByPriority = new Vector();
    private static final Hashtable providersByName = new Hashtable((int)20);
    private static boolean providersLoaded = false;
    private static final int CRYPTO_SERVICE = 0;
    private static final int ALGORITHM_OR_TYPE = 1;
    private static final int ATTRIBUTE_NAME = 2;
    private static final int ATTRIBUTE_VALUE = 3;

    private Security() {
    }

    public static String getProperty(String string) {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager == null) return securityProperties.getProperty((String)string);
        securityManager.checkPermission((Permission)new SecurityPermission((String)("getProperty." + string)));
        return securityProperties.getProperty((String)string);
    }

    public static void setProperty(String string, String string2) {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkPermission((Permission)new SecurityPermission((String)("setProperty." + string)));
        }
        securityProperties.put((Object)string, (Object)string2);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public static int addProvider(Provider provider) {
        if (!providersLoaded) {
            Security.loadSecurityProviders();
        }
        Vector vector = providersByPriority;
        synchronized (vector) {
            return Security.insertProviderAt((Provider)provider, (int)(providersByPriority.size() + 1));
        }
    }

    public static Provider getProvider(String string) {
        if (providersLoaded) return (Provider)providersByName.get((Object)string);
        Security.loadSecurityProviders();
        return (Provider)providersByName.get((Object)string);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public static Provider[] getProviders() {
        if (!providersLoaded) {
            Security.loadSecurityProviders();
        }
        Vector vector = providersByPriority;
        synchronized (vector) {
            Provider[] objectArray = new Provider[providersByPriority.size()];
            providersByPriority.copyInto((Object[])objectArray);
            return objectArray;
        }
    }

    private static boolean checkAttribute(String string, String string2, String string3) {
        if (string2.length() == 0) {
            return true;
        }
        try {
            int n = Integer.parseInt((String)string3);
            int n2 = Integer.parseInt((String)string2);
            if (n < n2) return false;
            return true;
        }
        catch (NumberFormatException numberFormatException) {
            return string3.equals((Object)string2);
        }
    }

    private static String[] parserOfFilter(String string) {
        String[] stringArray = new String[4];
        char[] cArray = new char[]{'.', ' ', ':'};
        int n = 0;
        int n2 = 0;
        int n3 = string.length();
        int n4 = 0;
        n4 = 0;
        while (n4 < cArray.length && n < n3 && n2 != -1) {
            n2 = string.indexOf((int)cArray[n4], (int)n);
            if (n2 == -1) {
                stringArray[n4] = new String((String)string.substring((int)n, (int)n3));
                break;
            }
            stringArray[n4] = new String((String)string.substring((int)n, (int)n2));
            n = n2 + 1;
            while (n < n3 && string.charAt((int)n) == ' ') {
                ++n;
            }
            ++n4;
        }
        if (n2 == -1) return stringArray;
        stringArray[n4] = new String((String)string.substring((int)n, (int)n3));
        return stringArray;
    }

   	private static Provider[] getProvidersUsingFilters(Provider[] providers,
   			String[] filters, int typeOfFilter) {
   
   		int numberOfProviders = providers.length;
   
   		if (numberOfProviders > 0) {
   
   			String bufKey = filters[CRYPTO_SERVICE] + "."
   					+ filters[ALGORITHM_OR_TYPE];
   			String algAlias = "Alg.Alias." + bufKey;
   
   			boolean isNotFound = true;
   
   			for (int i = 0; i < providers.length; i++) {
   				isNotFound = true;
   
   				String key = bufKey;
   
   				String alias = providers[i].getProperty(algAlias);
   				if (alias != null) {
   					key = filters[CRYPTO_SERVICE] + "." + alias;
   				}
   
   				String property = providers[i].getProperty(key);
   				if (property != null) {
   					if (typeOfFilter == 1) {
   						isNotFound = false;
   					} else if (typeOfFilter == 2) {
   						key = key + ' ' + filters[ATTRIBUTE_NAME];
   
   						String value = providers[i].getProperty(key);
   
   						if (value != null) {
   							if (checkAttribute(filters[ATTRIBUTE_NAME],
   									filters[ATTRIBUTE_VALUE], value))
   								isNotFound = false;
   						}
   					}
   				}
   
   				if (isNotFound) {
   					providers[i] = null;
   					numberOfProviders--;
   				}
   			}
   
   			if (numberOfProviders > 0) {
   				Provider[] filterResult = new Provider[numberOfProviders];
   				int j = 0;
   				for (int i = 0; i < providers.length; i++) {
   					if (providers[i] != null) {
   						filterResult[j++] = providers[i];
   					}
   				}
   				providers = filterResult;
   			} else {
   				providers = null;
   			}
   		} else {
   			providers = null;
   		}
   		return providers;
   	}

    public static Provider[] getProviders(String string) {
        Provider[] providerArray = Security.getProviders();
        if (providerArray.length == 0) {
            return null;
        }
        String[] stringArray = Security.parserOfFilter((String)string);
        int n = 0;
        if (stringArray[0] != null && stringArray[1] != null) {
            if (stringArray[2] != null || stringArray[3] != null) {
                if (stringArray[2] != null && stringArray[3] != null) {
                    if (stringArray[2].length() > 0) {
                        n = 2;
                    } else if (stringArray[3].length() == 0) {
                        n = 1;
                    }
                }
            } else if (stringArray[1].length() > 0) {
                n = 1;
            }
        }
        if (n != 0) return Security.getProvidersUsingFilters((Provider[])providerArray, (String[])stringArray, (int)n);
        throw new InvalidParameterException((String)Msg.getString((String)"K01a6"));
    }

    public static Provider[] getProviders(Map map) {
        Provider[] providerArray = Security.getProviders();
        if (providerArray.length == 0) {
            return null;
        }
        if (map == null) {
            return providerArray;
        }
        Set set = map.keySet();
        if (set == null) {
            return providerArray;
        }
        Iterator iterator = set.iterator();
        while (iterator.hasNext()) {
            String string = (String)iterator.next();
            String string2 = (String)map.get((Object)string);
            String[] stringArray = Security.parserOfFilter((String)string);
            int n = 0;
            if (stringArray[0] != null && stringArray[1] != null) {
                if (stringArray[2] != null) {
                    if (stringArray[3] != null) {
                        throw new InvalidParameterException((String)Msg.getString((String)"K01a6"));
                    }
                    if (string2.length() >= 0) {
                        n = 2;
                        stringArray[3] = string2;
                    }
                } else if (string2.length() == 0 && stringArray[1].length() > 0) {
                    n = 1;
                }
            }
            if (n == 0) {
                throw new InvalidParameterException((String)Msg.getString((String)"K01a6"));
            }
            if ((providerArray = Security.getProvidersUsingFilters((Provider[])providerArray, (String[])stringArray, (int)n)) != null) continue;
            return null;
        }
        return providerArray;
    }

    public static int insertProviderAt(Provider provider, int n) {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkSecurityAccess((String)("insertProvider." + provider.getName()));
        }
        if (providersLoaded) return Security.insertAt((Provider)provider, (int)n);
        Security.loadSecurityProviders();
        return Security.insertAt((Provider)provider, (int)n);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     * WARNING - Removed back jump from a try to a catch block - possible behaviour change.
     */
   	private static int insertAt(Provider provider, int position) {
   		synchronized (providersByPriority) {
   			if (providersByName.get(provider.getName()) != null)
   				// Already registered, no-op and return -1
   				return -1;
   
   			// First adjust, positions are 1-based and Vector is 0-based
   			position--;
   			if (position < 0 || position > providersByPriority.size())
   				position = providersByPriority.size();
   			providersByPriority.insertElementAt(provider, position);
   			providersByName.put(provider.getName(), provider);
   		}
   		// Now adjust again to 1-based offset
   		return ++position;
   	}

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
   	public static void removeProvider(String name) {
   		SecurityManager security = System.getSecurityManager();
   		if (security != null)
   			security.checkSecurityAccess("removeProvider." + name);
   		if (!providersLoaded)
   			loadSecurityProviders();
   		synchronized (providersByPriority) {
   			int foundIndex = -1;
   			for (int i = 0; i < providersByPriority.size(); i++) {
   				Provider p = (Provider) providersByPriority.elementAt(i);
   				if (name.equals(p.getName())) {
   					foundIndex = i;
   					break;
   				}
   			}
   			if (foundIndex >= 0) {
   				// Found something
   				providersByPriority.removeElementAt(foundIndex);
   				providersByName.remove(name);
   			}
   		}
   	}

    private static Properties loadDefaultProperties() {
        Properties properties = new Properties();
        int n = 0;
        while (n < defaultProperties.length) {
            properties.put((Object)defaultProperties[n], (Object)defaultProperties[n + 1]);
            n += 2;
        }
        return properties;
    }

    private static Properties loadSecurityProperties() {
        Properties properties = null;
        String string = System.getProperty((String)"java.home");
        File file = new File((String)string, (String)"lib/security/java.security");
        if (file.exists()) {
            InputStream inputStream = null;
            try {
                inputStream = new BufferedInputStream((InputStream)new FileInputStream((File)file));
                properties = new Properties();
                properties.load((InputStream)inputStream);
                Enumeration enumeration = properties.keys();
                while (enumeration.hasMoreElements()) {
                    String string2 = (String)enumeration.nextElement();
                    properties.put((Object)string2, (Object)((String)properties.get((Object)string2)).trim());
                }
            }
            catch (FileNotFoundException fileNotFoundException) {
            }
            catch (IOException iOException) {
                properties = null;
            }
            finally {
                if (inputStream != null) {
                    try {
                        inputStream.close();
                    }
                    catch (IOException iOException) {}
                }
            }
        }
        if (properties != null) return properties;
        return Security.loadDefaultProperties();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private static void loadSecurityProviders() {
        Vector vector = providersByPriority;
        synchronized (vector) {
            if (providersLoaded) {
                return;
            }
            providersLoaded = true;
            AccessController.doPrivileged((PrivilegedAction)new PrivilegedAction(){

                public Object run() {
                    String string;
                    int n = 1;
                    while ((string = Security.getProperty((String)("security.provider." + n++))) != null) {
                        try {
                            Class clazz = Class.forName((String)string, (boolean)true, (ClassLoader)ClassLoader.getSystemClassLoader());
                            Provider provider = (Provider)clazz.newInstance();
                            Security.insertAt((Provider)((Provider)provider), (int)((int)(providersByPriority.size() + 1)));
                        }
                        catch (ClassNotFoundException classNotFoundException) {
                        }
                        catch (IllegalAccessException illegalAccessException) {
                        }
                        catch (InstantiationException instantiationException) {}
                    }
                    return null;
                }
            });
            return;
        }
    }
}


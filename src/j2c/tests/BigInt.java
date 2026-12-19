import java.math.BigInteger;

public class BigInt {
    public static void main(String[] args) {
        BigInteger a = new BigInteger("123456789012345678901234567890123456789");
        BigInteger b = new BigInteger("-987654321098765432109876543210");
        BigInteger c = new BigInteger("18446744073709551616");
        BigInteger[] xs = {a, b, c, a.negate(), BigInteger.ZERO, BigInteger.ONE, BigInteger.valueOf(-1),
                           BigInteger.valueOf(Long.MIN_VALUE), BigInteger.valueOf(Long.MAX_VALUE), c.negate()};
        for (int i = 0; i < xs.length; i++) {
            for (int j = 0; j < xs.length; j++) {
                BigInteger x = xs[i], y = xs[j];
                StringBuffer sb = new StringBuffer();
                sb.append(i).append(',').append(j).append(' ');
                sb.append(x.add(y)).append(' ').append(x.subtract(y)).append(' ').append(x.multiply(y));
                sb.append(' ').append(x.compareTo(y));
                if (y.signum() != 0) sb.append(' ').append(x.divide(y)).append(' ').append(x.remainder(y));
                System.out.println(sb);
            }
            System.out.println(xs[i].shiftLeft(70) + " " + xs[i].shiftRight(3) + " " + xs[i].shiftRight(100)
                               + " " + xs[i].bitLength() + " " + xs[i].toString(16));
        }
        BigInteger m = new BigInteger("c4f8e3a9b1d27f0b5e6a8c9d3f1e2b4a7c8d9e0f1a2b3c4d5e6f708192a3b4c5d", 16);
        BigInteger e = BigInteger.valueOf(65537);
        BigInteger base = new BigInteger("31415926535897932384626433832795028841971693993751");
        System.out.println(base.modPow(e, m).toString(16));
        System.out.println(base.pow(5));
        System.out.println(base.gcd(m) + " " + base.mod(m));
        try {
            a.divide(BigInteger.ZERO);
        } catch (ArithmeticException ex) {
            System.out.println("div0");
        }
    }
}

package pkg;

import android.annotation.IntDef;
import java.lang.annotation.Retention;
import java.lang.annotation.RetentionPolicy;

public class Test {
    public static void test(@Values int v) {}

    public static void main(String... args) {
        @Values int v1 = Values.VALUE_A;
        @Values int v2 = 1; // should error
        @Values int v3 = 3; // should error

        test(v1);
        test(Values.VALUE_A);
        test(1); // should error
    }
}

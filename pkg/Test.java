package pkg;

import android.annotation.IntDef;
import java.lang.annotation.Retention;
import java.lang.annotation.RetentionPolicy;

public class Test {
    @IntDef(value = {VALUE_A, VALUE_B})
    @Retention(RetentionPolicy.SOURCE)
    public @interface Values {}

    public static final int VALUE_A = 1;
    public static final int VALUE_B = 2;

    public static void test(@Values int v) {}

    public static void main(String... args) {
        @Values int v1 = VALUE_A;
        @Values int v2 = 1; // should error
        @Values int v3 = 3; // should error

        test(v1);
        test(VALUE_A);
        test(1); // should error
    }
}

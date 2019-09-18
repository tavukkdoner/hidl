package android.pkg;

import android.annotation.IntDef;
import java.lang.annotation.Retention;
import java.lang.annotation.RetentionPolicy;

@IntDef(value = {Values.VALUE_A, Values.VALUE_B})
@Retention(RetentionPolicy.SOURCE)
public @interface Values {
    public static final int VALUE_A = 0;
    public static final int VALUE_B = 1;
}

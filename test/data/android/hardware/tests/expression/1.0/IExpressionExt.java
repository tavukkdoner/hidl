package android.hardware.tests.expression.V1_0;

import android.os.IHwBinder;
import android.os.IHwInterface;
import android.os.HwBinder;
import android.os.HwBlob;
import android.os.HwParcel;

import java.util.Arrays;
import java.util.Vector;

import android.hardware.tests.expression.V1_0.IExpression;

public interface IExpressionExt extends IHwInterface {
  public static final String kInterfaceName = "android.hardware.tests.expression@1.0::IExpressionExt";

  public static IExpressionExt asInterface(IHwBinder binder) {
    if (binder == null) {
      return null;
    }

    IHwInterface iface =
        binder.queryLocalInterface(kInterfaceName);

    if ((iface != null) && (iface instanceof IExpressionExt)) {
      return (IExpressionExt)iface;
    }

    return new IExpressionExt.Proxy(binder);
  }

  public IHwBinder asBinder();

  public static final int kOp_FOO3 = IHwBinder.FIRST_CALL_TRANSACTION;
  public static final int kOp_FOO1 = IHwBinder.FIRST_CALL_TRANSACTION + 1;
  public static final int kOpEnd = IHwBinder.FIRST_CALL_TRANSACTION + 2;

  void foo3(int[] array);
  void foo1(int[] array);

  public static final class Proxy implements IExpressionExt {
    private IHwBinder mRemote;

    public Proxy(IHwBinder remote) {
      mRemote = remote;
    }

    public IHwBinder asBinder() {
      return mRemote;
    }

    // Methods from ::android::hardware::tests::expression::V1_0::IExpressionExt follow.
    public void foo3(int[] array) {
      HwParcel request = new HwParcel();
      request.writeInterfaceToken(IExpressionExt.kInterfaceName);
      request.writeInt32Array(20, array);

      HwParcel reply = new HwParcel();
      mRemote.transact(kOp_FOO3, request, reply, 0 /* flags */);
      reply.verifySuccess();
      request.releaseTemporaryStorage();
    }

    public void foo1(int[] array) {
      HwParcel request = new HwParcel();
      request.writeInterfaceToken(IExpressionExt.kInterfaceName);
      request.writeInt32Array((int)(IExpression.Constants.CONST_FOO), array);

      HwParcel reply = new HwParcel();
      mRemote.transact(kOp_FOO1, request, reply, 0 /* flags */);
      reply.verifySuccess();
      request.releaseTemporaryStorage();
    }

  }

  public static abstract class Stub extends HwBinder implements IExpressionExt {
    public IHwBinder asBinder() {
      return this;
    }

    public IHwInterface queryLocalInterface(String descriptor) {
      if (kInterfaceName.equals(descriptor)) {
        return this;
      }
      return null;
    }

    public void onTransact(int code, HwParcel request, final HwParcel reply, int flags) {
      switch (code) {
        case IExpressionExt.kOp_FOO3:
        {
          request.enforceInterface(IExpressionExt.kInterfaceName);

          int[] array = request.readInt32Array(20);
          foo3(array);
          reply.writeStatus(HwParcel.STATUS_SUCCESS);
          reply.send();
          break;
        }

        case IExpressionExt.kOp_FOO1:
        {
          request.enforceInterface(IExpressionExt.kInterfaceName);

          int[] array = request.readInt32Array((int)(IExpression.Constants.CONST_FOO));
          foo1(array);
          reply.writeStatus(HwParcel.STATUS_SUCCESS);
          reply.send();
          break;
        }

      }
    }
  }
}

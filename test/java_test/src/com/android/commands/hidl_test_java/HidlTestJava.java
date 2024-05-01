/*
 * Copyright (C) 2016 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

package com.android.commands.hidl_test_java;

import static android.system.OsConstants.MAP_SHARED;
import static android.system.OsConstants.PROT_READ;
import static android.system.OsConstants.PROT_WRITE;

import android.hardware.tests.baz.V1_0.IBase;
import android.hardware.tests.baz.V1_0.IBaz;
import android.hardware.tests.baz.V1_0.IBaz.MyHandle;
import android.hardware.tests.baz.V1_0.IBaz.NestedStruct;
import android.hardware.tests.baz.V1_0.IBazCallback;
import android.hardware.tests.baz.V1_0.IQuux;
import android.hardware.tests.memory.V2_0.IMemoryInterface;
import android.hardware.tests.memory.V2_0.TwoMemory;
import android.hardware.tests.safeunion.V1_0.ISafeUnion;
import android.hardware.tests.safeunion.V1_0.ISafeUnion.HandleTypeSafeUnion;
import android.hardware.tests.safeunion.V1_0.ISafeUnion.InterfaceTypeSafeUnion;
import android.hardware.tests.safeunion.V1_0.ISafeUnion.LargeSafeUnion;
import android.hardware.tests.safeunion.V1_0.ISafeUnion.SmallSafeUnion;
import android.hidl.manager.V1_0.IServiceManager;
import android.os.DeadObjectException;
import android.os.HidlMemory;
import android.os.HidlMemoryUtil;
import android.os.HidlSupport;
import android.os.HwBinder;
import android.os.HwParcel;
import android.os.IBinder;
import android.os.IHwBinder;
import android.os.NativeHandle;
import android.os.RemoteException;
import android.os.SharedMemory;
import android.system.ErrnoException;
import android.system.Os;
import android.util.Log;
import java.io.File;
import java.io.FileDescriptor;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.nio.ByteBuffer;
import java.nio.DirectByteBuffer;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.NoSuchElementException;
import java.util.Objects;

public final class HidlTestJava {
    private static final String TAG = "HidlTestJava";

    public static void main(String[] args) {
        int exitCode = 1;
        try {
            exitCode = new HidlTestJava().run(args);
        } catch (Exception e) {
            e.printStackTrace();
            Log.e(TAG, "Error ", e);
        }
        System.exit(exitCode);
    }

    public int run(String[] args) throws RemoteException, IOException, ErrnoException {
        HwBinder.setTrebleTestingOverride(true);

        if (args[0].equals("-c")) {
            client();
        } else if (args[0].equals("-s")) {
            server();
        } else {
            Log.e(TAG, "Usage: HidlTestJava  -c(lient) | -s(erver)");
            System.err.printf("Usage: HidlTestJava  -c(lient) | -s(erver)\n");
            return 1;
        }

        return 0;
    }

    final class HidlDeathRecipient implements HwBinder.DeathRecipient {
        final Object mLock = new Object();
        boolean mCalled = false;
        long mCookie = 0;

        @Override
        public void serviceDied(long cookie) {
            synchronized (mLock) {
                mCalled = true;
                mCookie = cookie;
                mLock.notify();
            }
        }

        public boolean cookieMatches(long cookie) {
            synchronized (mLock) {
                return mCookie == cookie;
            }
        }

        public boolean waitUntilServiceDied(long timeoutMillis) {
            synchronized(mLock) {
                while (!mCalled) {
                    try {
                        mLock.wait(timeoutMillis);
                    } catch (InterruptedException e) {
                        continue; // Spin for another loop
                    }
                    break; // got notified or timeout hit
                }
                return mCalled;
            }
        }
    };

    private void ExpectTrue(boolean x) {
        if (x) {
            return;
        }

        throw new RuntimeException();
    }

    private void ExpectFalse(boolean x) {
        ExpectTrue(!x);
    }

    private void ExpectWithin(double a, double b, double precision, String onError) {
        if (Math.abs(a - b) < precision) {
            return;
        }
        System.err.printf(
                "Expected '%f' to be within '%f' of '%f'. %s\n", a, precision, b, onError);
        Log.e(TAG,
                "Expected '" + a + "' to be within '" + precision + "' of '" + b + "'. " + onError);
        throw new RuntimeException();
    }

    private void Expect(String result, String s) {
        if (result.equals(s)) {
            return;
        }

        System.err.printf("Expected '%s', got '%s'\n", s, result);
        Log.e(TAG, "Expected '" + s + "', got '" + result + "'");
        throw new RuntimeException();
    }

    // .equals and HidlSupport.interfacesEqual should have the same behavior.
    private void ExpectEqual(android.hidl.base.V1_0.IBase l, android.hidl.base.V1_0.IBase r) {
        ExpectTrue(Objects.equals(l, r));
        ExpectTrue(Objects.equals(r, l));
        ExpectTrue(HidlSupport.interfacesEqual(l, r));
        ExpectTrue(HidlSupport.interfacesEqual(r, l));
    }
    private void ExpectNotEqual(android.hidl.base.V1_0.IBase l, android.hidl.base.V1_0.IBase r) {
        ExpectFalse(Objects.equals(l, r));
        ExpectFalse(Objects.equals(r, l));
        ExpectFalse(HidlSupport.interfacesEqual(l, r));
        ExpectFalse(HidlSupport.interfacesEqual(r, l));
    }

    class BazCallback extends IBazCallback.Stub {
        private boolean mCalled;

        public BazCallback() {
            mCalled = false;
        }

        boolean wasCalled() {
            return mCalled;
        }

        public void heyItsMe(IBazCallback cb) throws RemoteException {
            mCalled = true;

            cb.heyItsMe(null);
        }

        public void hey() {
            mCalled = true;
        }

        @Override public boolean equals(Object other) {
            return other != null && other.getClass() == BazCallback.class &&
                ((BazCallback) other).mCalled == mCalled;
        }
        @Override public int hashCode() { return mCalled ? 1 : 0; }
    }

    private String numberToEnglish(int x) {
        final String[] kDigits = {
            "zero",
            "one",
            "two",
            "three",
            "four",
            "five",
            "six",
            "seven",
            "eight",
            "nine",
        };

        if (x < 0) {
            return "negative " + numberToEnglish(-x);
        }

        if (x < 10) {
            return kDigits[x];
        }

        if (x <= 15) {
            final String[] kSpecialTens = {
                "ten", "eleven", "twelve", "thirteen", "fourteen", "fifteen",
            };

            return kSpecialTens[x - 10];
        }

        if (x < 20) {
            return kDigits[x % 10] + "teen";
        }

        if (x < 100) {
            final String[] kDecades = {
                "twenty", "thirty", "forty", "fifty", "sixty", "seventy",
                "eighty", "ninety",
            };

            return kDecades[x / 10 - 2] + kDigits[x % 10];
        }

        return "positively huge!";
    }

    private void ExpectDeepEq(Object l, Object r) {
        ExpectTrue(HidlSupport.deepEquals(l, r));
        ExpectTrue(HidlSupport.deepHashCode(l) == HidlSupport.deepHashCode(r));
    }

    private void ExpectDeepNe(Object l, Object r) {
        ExpectTrue(!HidlSupport.deepEquals(l, r));
    }

    private void runClientMemoryTests() throws RemoteException, IOException, ErrnoException {
        IMemoryInterface memoryInterface;
        try {
            memoryInterface = IMemoryInterface.getService();
        } catch (NoSuchElementException e) {
            // If the test didn't register the memory interface, don't try to test it.
            return;
        }

        {
            HidlMemory hidlMem = HidlMemoryUtil.byteArrayToHidlMemory(
                    new byte[]{0x00, 0x12, 0x34, 0x56});
            memoryInterface.bitwiseNot(hidlMem);
            byte[] result = HidlMemoryUtil.hidlMemoryToByteArray(hidlMem);

            ExpectTrue(Arrays.equals(result,
                    new byte[]{(byte) 0xFF, (byte) 0xED, (byte) 0xCB, (byte) 0xA9}));

            hidlMem.close();
        }

        {
            HidlMemory hidlMem = memoryInterface.getTestMem();
            byte[] data = HidlMemoryUtil.hidlMemoryToByteArray(hidlMem);
            for (int i = 0; i < 8; ++i) {
                ExpectTrue(data[i] == (byte) i);
            }
            hidlMem.close();
        }

        {
            TwoMemory in = new TwoMemory();
            in.mem1 = HidlMemoryUtil.byteArrayToHidlMemory(new byte[]{10, 11, 12, 13});
            in.mem2 = HidlMemoryUtil.byteArrayToHidlMemory(new byte[]{2, 4, 6, 8});
            TwoMemory out = memoryInterface.getSumDiff(in);
            ExpectTrue(Arrays.equals(HidlMemoryUtil.hidlMemoryToByteArray(out.mem1),
                    new byte[]{12, 15, 18, 21}));
            ExpectTrue(Arrays.equals(HidlMemoryUtil.hidlMemoryToByteArray(out.mem2),
                    new byte[]{8, 7, 6, 5}));
            in.mem1.close();
            in.mem2.close();
            out.mem1.close();
            out.mem2.close();
        }
    }

    private void runClientSafeUnionTests() throws RemoteException, IOException {
        ISafeUnion safeunionInterface = ISafeUnion.getService();

        {
            // SafeUnionNoInitTest
            LargeSafeUnion safeUnion = safeunionInterface.newLargeSafeUnion();
            ExpectTrue(safeUnion.getDiscriminator() == LargeSafeUnion.hidl_discriminator.noinit);
        }
        {
            // SafeUnionSimpleTest
            LargeSafeUnion safeUnion = safeunionInterface.newLargeSafeUnion();

            safeUnion = safeunionInterface.setA(safeUnion, (byte) -5);
            ExpectTrue(safeUnion.getDiscriminator() == LargeSafeUnion.hidl_discriminator.a);
            ExpectTrue(safeUnion.a() == (byte) -5);

            safeUnion = safeunionInterface.setD(safeUnion, Long.MAX_VALUE);
            ExpectTrue(safeUnion.getDiscriminator() == LargeSafeUnion.hidl_discriminator.d);
            ExpectTrue(safeUnion.d() == Long.MAX_VALUE);
        }
        {
            // SafeUnionArrayLikeTypesTest
            long[] testArray = new long[] {1, -2, 3, -4, 5};
            ArrayList<Long> testVector = new ArrayList<Long>(Arrays.asList(Long.MAX_VALUE));

            LargeSafeUnion safeUnion = safeunionInterface.newLargeSafeUnion();
            safeUnion = safeunionInterface.setF(safeUnion, testArray);
            ExpectTrue(safeUnion.getDiscriminator() == LargeSafeUnion.hidl_discriminator.f);
            ExpectDeepEq(testArray, safeUnion.f());

            safeUnion = safeunionInterface.newLargeSafeUnion();
            safeUnion = safeunionInterface.setI(safeUnion, testVector);
            ExpectTrue(safeUnion.getDiscriminator() == LargeSafeUnion.hidl_discriminator.i);
            ExpectDeepEq(testVector, safeUnion.i());
        }
        {
            // SafeUnionStringTypeTest
            String testString = "This is an inordinately long test string.";

            LargeSafeUnion safeUnion = safeunionInterface.newLargeSafeUnion();
            safeUnion = safeunionInterface.setG(safeUnion, testString);
            ExpectTrue(safeUnion.getDiscriminator() == LargeSafeUnion.hidl_discriminator.g);
            ExpectDeepEq(testString, safeUnion.g());
        }
        {
            // SafeUnionNestedTest
            SmallSafeUnion smallSafeUnion = new SmallSafeUnion();
            smallSafeUnion.a((byte) 1);

            LargeSafeUnion safeUnion = safeunionInterface.newLargeSafeUnion();
            safeUnion = safeunionInterface.setL(safeUnion, smallSafeUnion);
            ExpectTrue(safeUnion.getDiscriminator() == LargeSafeUnion.hidl_discriminator.l);
            ExpectTrue(safeUnion.l().getDiscriminator() == SmallSafeUnion.hidl_discriminator.a);
            ExpectTrue(safeUnion.l().a() == (byte) 1);
        }
        {
            // SafeUnionEnumTest
            LargeSafeUnion safeUnion = safeunionInterface.newLargeSafeUnion();
            safeUnion = safeunionInterface.setM(safeUnion, ISafeUnion.BitField.V1);
            ExpectTrue(safeUnion.getDiscriminator() == LargeSafeUnion.hidl_discriminator.m);
            ExpectTrue(safeUnion.m() == ISafeUnion.BitField.V1);
        }
        {
            // SafeUnionBitFieldTest
            LargeSafeUnion safeUnion = safeunionInterface.newLargeSafeUnion();
            safeUnion = safeunionInterface.setN(safeUnion, ISafeUnion.BitField.V1);
            ExpectTrue(safeUnion.getDiscriminator() == LargeSafeUnion.hidl_discriminator.n);
            ExpectTrue(safeUnion.n() == ISafeUnion.BitField.V1);
        }
        {
            // SafeUnionInterfaceNullNativeHandleTest
            InterfaceTypeSafeUnion safeUnion = new InterfaceTypeSafeUnion();

            safeUnion = safeunionInterface.setInterfaceF(safeUnion, null);
            ExpectTrue(safeUnion.getDiscriminator() == InterfaceTypeSafeUnion.hidl_discriminator.f);
            ExpectTrue(safeUnion.f() == null);
        }
        {
            // SafeUnionInterfaceTest
            byte[] testArray = new byte[] {-1, -2, -3, 0, 1, 2, 3};
            ArrayList<String> testVector = new ArrayList(Arrays.asList("So", "Many", "Words"));
            String testStringA = "Hello";
            String testStringB = "World";

            ArrayList<NativeHandle> testHandlesVector = new ArrayList<>();
            for (int i = 0; i < 128; i++) {
                testHandlesVector.add(new NativeHandle());
            }

            InterfaceTypeSafeUnion safeUnion = safeunionInterface.newInterfaceTypeSafeUnion();
            safeUnion = safeunionInterface.setInterfaceB(safeUnion, testArray);
            ExpectTrue(safeUnion.getDiscriminator() == InterfaceTypeSafeUnion.hidl_discriminator.b);
            ExpectDeepEq(testArray, safeUnion.b());

            IServiceManager anInterface = IServiceManager.getService();
            safeUnion.c(anInterface);
            ExpectTrue(safeUnion.getDiscriminator() == InterfaceTypeSafeUnion.hidl_discriminator.c);
            ExpectTrue(HidlSupport.interfacesEqual(anInterface, safeUnion.c()));

            safeUnion = safeunionInterface.setInterfaceD(safeUnion, testStringA);
            ExpectTrue(safeUnion.getDiscriminator() == InterfaceTypeSafeUnion.hidl_discriminator.d);
            Expect(testStringA, safeUnion.d());

            safeUnion = safeunionInterface.setInterfaceE(safeUnion, testVector);
            ExpectTrue(safeUnion.getDiscriminator() == InterfaceTypeSafeUnion.hidl_discriminator.e);
            ExpectDeepEq(testVector, safeUnion.e());

            safeUnion = safeunionInterface.setInterfaceG(safeUnion, testHandlesVector);
            ExpectTrue(safeUnion.getDiscriminator() == InterfaceTypeSafeUnion.hidl_discriminator.g);
            ExpectTrue(safeUnion.g().size() == testHandlesVector.size());

            for (int i = 0; i < testHandlesVector.size(); i++) {
                ExpectFalse(safeUnion.g().get(i).hasSingleFileDescriptor());
            }
        }
        {
            // SafeUnionNullNativeHandleTest
            HandleTypeSafeUnion safeUnion = new HandleTypeSafeUnion();

            safeUnion = safeunionInterface.setHandleA(safeUnion, null);
            ExpectTrue(safeUnion.getDiscriminator() == HandleTypeSafeUnion.hidl_discriminator.a);
            ExpectTrue(safeUnion.a() == null);
        }
        {
            // SafeUnionDefaultNativeHandleTest
            NativeHandle[] testHandlesArray = new NativeHandle[5];
            for (int i = 0; i < testHandlesArray.length; i++) {
                testHandlesArray[i] = new NativeHandle();
            }

            ArrayList<NativeHandle> testHandlesList = new ArrayList<NativeHandle>(
                Arrays.asList(testHandlesArray));

            HandleTypeSafeUnion safeUnion = safeunionInterface.newHandleTypeSafeUnion();
            safeUnion = safeunionInterface.setHandleA(safeUnion, new NativeHandle());
            ExpectTrue(safeUnion.getDiscriminator() == HandleTypeSafeUnion.hidl_discriminator.a);
            ExpectFalse(safeUnion.a().hasSingleFileDescriptor());

            safeUnion = safeunionInterface.setHandleB(safeUnion, testHandlesArray);
            ExpectTrue(safeUnion.getDiscriminator() == HandleTypeSafeUnion.hidl_discriminator.b);
            ExpectTrue(safeUnion.b().length == testHandlesArray.length);

            for (int i = 0; i < testHandlesArray.length; i++) {
                ExpectFalse(safeUnion.b()[i].hasSingleFileDescriptor());
            }

            safeUnion = safeunionInterface.setHandleC(safeUnion, testHandlesList);
            ExpectTrue(safeUnion.getDiscriminator() == HandleTypeSafeUnion.hidl_discriminator.c);
            ExpectTrue(safeUnion.c().size() == testHandlesList.size());

            for (int i = 0; i < testHandlesList.size(); i++) {
                ExpectFalse(safeUnion.c().get(i).hasSingleFileDescriptor());
            }
        }
        {
            // SafeUnionNativeHandleWithFdTest
            final String testFileName = "/data/local/tmp/SafeUnionNativeHandleWithFdTest";
            final String[] testStrings = {"This ", "is ", "so ", "much ", "data!\n"};
            File file = new File(testFileName);

            if (file.exists()) { ExpectTrue(file.delete()); }
            ExpectTrue(file.createNewFile());

            StringBuilder builder = new StringBuilder();
            for (String testString : testStrings) {
                builder.append(testString);
            }
            final String goldenResult = builder.toString();

            ArrayList<NativeHandle> testHandlesList = new ArrayList<NativeHandle>();
            FileOutputStream fos = new FileOutputStream(file);
            for (int i = 0; i < testStrings.length; i++) {
                testHandlesList.add(new NativeHandle(fos.getFD(), false /*own*/));
            }

            HandleTypeSafeUnion safeUnion = safeunionInterface.newHandleTypeSafeUnion();
            safeUnion = safeunionInterface.setHandleC(safeUnion, testHandlesList);
            for (int i = 0; i < safeUnion.c().size(); i++) {
                ExpectTrue(safeUnion.c().get(i).hasSingleFileDescriptor());

                // If you want to copy it out of the binder buffer or save it, it needs to be duped.
                // This isn't necessary for the test since it is kept open for the binder window.
                NativeHandle handle = safeUnion.c().get(i);
                if (i%2 == 0) handle = handle.dup();

                // Original fd is duped if not dup'd above
                FileDescriptor resultFd = handle.getFileDescriptor();
                ExpectTrue(resultFd.getInt$() != fos.getFD().getInt$());

                FileOutputStream otherFos = new FileOutputStream(resultFd);
                otherFos.write(testStrings[i].getBytes());
                otherFos.flush();

                otherFos.close();

                if (i%2 == 0) handle.close();
            }

            byte[] resultData = new byte[(int) file.length()];
            FileInputStream fis = new FileInputStream(file);
            fis.read(resultData);

            String result = new String(resultData);
            Expect(result, goldenResult);

            fis.close();
            fos.close();
            ExpectTrue(file.delete());
        }
        {
            // SafeUnionEqualityTest
            LargeSafeUnion one = safeunionInterface.newLargeSafeUnion();
            LargeSafeUnion two = safeunionInterface.newLargeSafeUnion();
            ExpectTrue(one.equals(two));

            one = safeunionInterface.setA(one, (byte) 1);
            ExpectFalse(one.equals(two));

            two = safeunionInterface.setB(two, (byte) 1);
            ExpectFalse(one.equals(two));

            two = safeunionInterface.setA(two, (byte) 2);
            ExpectFalse(one.equals(two));

            two = safeunionInterface.setA(two, (byte) 1);
            ExpectTrue(one.equals(two));
        }
        {
            // SafeUnionDeepEqualityTest
            ArrayList<Long> testVectorA = new ArrayList(Arrays.asList(1L, 2L, 3L));
            ArrayList<Long> testVectorB = new ArrayList(Arrays.asList(2L, 1L, 3L));

            LargeSafeUnion one = safeunionInterface.newLargeSafeUnion();
            LargeSafeUnion two = safeunionInterface.newLargeSafeUnion();

            one = safeunionInterface.setI(one, testVectorA);
            two = safeunionInterface.setI(two, testVectorB);
            ExpectFalse(one.equals(two));

            two = safeunionInterface.setI(two, (ArrayList<Long>) testVectorA.clone());
            ExpectTrue(one.equals(two));
        }
        {
            // SafeUnionHashCodeTest
            ArrayList<Boolean> testVector =
                new ArrayList(Arrays.asList(true, false, false, true, true));

            LargeSafeUnion one = safeunionInterface.newLargeSafeUnion();
            LargeSafeUnion two = safeunionInterface.newLargeSafeUnion();

            one = safeunionInterface.setH(one, testVector);
            two = safeunionInterface.setA(two, (byte) -5);
            ExpectFalse(one.hashCode() == two.hashCode());

            two = safeunionInterface.setH(two, (ArrayList<Boolean>) testVector.clone());
            ExpectTrue(one.hashCode() == two.hashCode());
        }
    }

    private void client() throws RemoteException, IOException, ErrnoException {

        ExpectDeepEq(null, null);
        ExpectDeepNe(null, new String());
        ExpectDeepNe(new String(), null);
        ExpectDeepEq(new String(), new String());
        ExpectDeepEq("hey", "hey");

        ExpectDeepEq(new int[]{1,2}, new int[]{1,2});
        ExpectDeepNe(new int[]{1,2}, new int[]{1,3});
        ExpectDeepNe(new int[]{1,2}, new int[]{1,2,3});
        ExpectDeepEq(new int[][]{{1,2},{3,4}}, new int[][]{{1,2},{3,4}});
        ExpectDeepNe(new int[][]{{1,2},{3,4}}, new int[][]{{1,2},{3,5}});
        ExpectDeepNe(new int[][]{{1,2},{3,4}}, new int[][]{{1,2,3},{4,5,6}});
        ExpectDeepNe(new int[][]{{1,2},{3,4}}, new int[][]{{1,2},{3,4,5}});

        ExpectDeepEq(new Integer[]{1,2}, new Integer[]{1,2});
        ExpectDeepNe(new Integer[]{1,2}, new Integer[]{1,3});
        ExpectDeepNe(new Integer[]{1,2}, new Integer[]{1,2,3});
        ExpectDeepEq(new Integer[][]{{1,2},{3,4}}, new Integer[][]{{1,2},{3,4}});
        ExpectDeepNe(new Integer[][]{{1,2},{3,4}}, new Integer[][]{{1,2},{3,5}});
        ExpectDeepNe(new Integer[][]{{1,2},{3,4}}, new Integer[][]{{1,2,3},{4,5,6}});
        ExpectDeepNe(new Integer[][]{{1,2},{3,4}}, new Integer[][]{{1,2},{3,4,5}});

        ExpectDeepEq(new ArrayList(Arrays.asList(1, 2)),
                     new ArrayList(Arrays.asList(1, 2)));
        ExpectDeepNe(new ArrayList(Arrays.asList(1, 2)),
                     new ArrayList(Arrays.asList(1, 2, 3)));

        ExpectDeepEq(new ArrayList(Arrays.asList(new int[]{1,2}, new int[]{3,4})),
                     new ArrayList(Arrays.asList(new int[]{1,2}, new int[]{3,4})));
        ExpectDeepNe(new ArrayList(Arrays.asList(new int[]{1,2}, new int[]{3,4})),
                     new ArrayList(Arrays.asList(new int[]{1,2}, new int[]{3,5})));

        ExpectDeepEq(new ArrayList(Arrays.asList(new Integer[]{1,2}, new Integer[]{3,4})),
                     new ArrayList(Arrays.asList(new Integer[]{1,2}, new Integer[]{3,4})));
        ExpectDeepNe(new ArrayList(Arrays.asList(new Integer[]{1,2}, new Integer[]{3,4})),
                     new ArrayList(Arrays.asList(new Integer[]{1,2}, new Integer[]{3,5})));

        ExpectDeepEq(new ArrayList[]{new ArrayList(Arrays.asList(1,2)),
                                     new ArrayList(Arrays.asList(3,4))},
                     new ArrayList[]{new ArrayList(Arrays.asList(1,2)),
                                     new ArrayList(Arrays.asList(3,4))});

        {
            // Test proper exceptions are thrown
            try {
                IBase proxy = IBase.getService("this-doesn't-exist");
                // this should never run
                ExpectTrue(false);
            } catch (Exception e) {
                ExpectTrue(e instanceof NoSuchElementException);
            }
        }

        {
            // Test proper exceptions are thrown
            try {
                // not in manifest, so won't wait
                IBase proxy = IBase.getService("this-doesn't-exist", true /*retry*/);
                // this should never run
                ExpectTrue(false);
            } catch (Exception e) {
                ExpectTrue(e instanceof NoSuchElementException);
            }
        }

        {
            // Test access through base interface binder.
            IBase baseProxy = IBase.getService();
            baseProxy.someBaseMethod();

            IBaz bazProxy = IBaz.castFrom(baseProxy);
            ExpectTrue(bazProxy != null);

            // IQuux is completely unrelated to IBase/IBaz, so the following
            // should fail, i.e. return null.
            IQuux quuxProxy = IQuux.castFrom(baseProxy);
            ExpectTrue(quuxProxy == null);
        }

        {
            // Test waiting API
            IBase baseProxyA = IBaz.getService(true /* retry */);
            ExpectTrue(baseProxyA != null);
            IBase baseProxyB = IBaz.getService(false /* retry */);
            ExpectTrue(baseProxyB != null);
        }

        IBaz proxy = IBaz.getService();

        proxy.ping();

        proxy.someBaseMethod();

        {
            Expect(proxy.interfaceDescriptor(), IBaz.kInterfaceName);
        }

        for (int asdf = 0; asdf < 1000; asdf++) {
            {
                // TestArrays
                IBase.LotsOfPrimitiveArrays in = new IBase.LotsOfPrimitiveArrays();

                for (int i = 0; i < 128; ++i) {
                    in.byte1[i] = (byte) i;
                    in.boolean1[i] = (i & 4) != 0;
                    in.double1[i] = i;
                }

                int m = 0;
                for (int i = 0; i < 8; ++i) {
                    for (int j = 0; j < 128; ++j, ++m) {
                        in.byte2[i][j] = (byte) m;
                        in.boolean2[i][j] = (m & 4) != 0;
                        in.double2[i][j] = m;
                    }
                }

                m = 0;
                for (int i = 0; i < 8; ++i) {
                    for (int j = 0; j < 16; ++j) {
                        for (int k = 0; k < 128; ++k, ++m) {
                            in.byte3[i][j][k] = (byte) m;
                            in.boolean3[i][j][k] = (m & 4) != 0;
                            in.double3[i][j][k] = m;
                        }
                    }
                }

                IBase.LotsOfPrimitiveArrays out = proxy.testArrays(in);

                final double PRECISION = 0.00001f;

                // This fails
                ExpectDeepEq(in.byte1, out.byte1);
                ExpectDeepEq(in.byte2, out.byte2);
                ExpectDeepEq(in.byte3, out.byte3);
                ExpectDeepEq(in.boolean1, out.boolean1);
                ExpectDeepEq(in.boolean2, out.boolean2);
                ExpectDeepEq(in.boolean3, out.boolean3);
                for (int i = 0; i < 128; ++i) {
                    ExpectWithin(
                            in.double1[i], out.double1[i], PRECISION, String.format("i = %d", i));
                }
                for (int i = 0; i < 8; ++i) {
                    for (int j = 0; j < 128; ++j) {
                        ExpectWithin(in.double2[i][j], out.double2[i][j], PRECISION,
                                String.format("i = %d, j = %d", i, j));
                    }
                }
                for (int i = 0; i < 8; ++i) {
                    for (int j = 0; j < 16; ++j) {
                        for (int k = 0; k < 128; ++k) {
                            ExpectWithin(in.double3[i][j][k], out.double3[i][j][k], PRECISION,
                                    String.format("i = %d, j = %d, k = %d", i, j, k));
                        }
                    }
                }
                ExpectDeepEq(in.double1, out.double1);
                ExpectDeepEq(in.double2, out.double2);
                ExpectDeepEq(in.double3, out.double3);
                ExpectDeepEq(in, out);
            }
        }

        {
            // testByteVecs

            ArrayList<byte[]> in = new ArrayList<byte[]>();

            int k = 0;
            for (int i = 0; i < 8; ++i) {
                byte[] elem = new byte[128];
                for (int j = 0; j < 128; ++j, ++k) {
                    elem[j] = (byte)k;
                }
                in.add(elem);
            }

            ArrayList<byte[]> out = proxy.testByteVecs(in);

            ExpectDeepEq(in, out);
        }

        {
            // testByteVecs w/ mismatched element lengths.

            ArrayList<byte[]> in = new ArrayList<byte[]>();

            int k = 0;
            for (int i = 0; i < 8; ++i) {
                byte[] elem = new byte[128 - i];
                for (int j = 0; j < (128 - i); ++j, ++k) {
                    elem[j] = (byte)k;
                }
                in.add(elem);
            }

            boolean failedAsItShould = false;

            try {
                ArrayList<byte[]> out = proxy.testByteVecs(in);
            }
            catch (IllegalArgumentException e) {
                failedAsItShould = true;
            }

            ExpectTrue(failedAsItShould);
        }

        {
            // testBooleanVecs

            ArrayList<boolean[]> in = new ArrayList<boolean[]>();

            int k = 0;
            for (int i = 0; i < 8; ++i) {
                boolean[] elem = new boolean[128];
                for (int j = 0; j < 128; ++j, ++k) {
                    elem[j] = (k & 4) != 0;
                }
                in.add(elem);
            }

            ArrayList<boolean[]> out = proxy.testBooleanVecs(in);
            ExpectDeepEq(in, out);
        }

        {
            // testDoubleVecs

            ArrayList<double[]> in = new ArrayList<double[]>();

            int k = 0;
            for (int i = 0; i < 8; ++i) {
                double[] elem = new double[128];
                for (int j = 0; j < 128; ++j, ++k) {
                    elem[j] = k;
                }
                in.add(elem);
            }

            ArrayList<double[]> out = proxy.testDoubleVecs(in);
            ExpectDeepEq(in, out);
        }
        {
            // testProxyEquals
            // TODO(b/68727931): test passthrough services as well.

            IBase proxy1 = IBase.getService();
            IBase proxy2 = IBase.getService();
            IBaz proxy3 = IBaz.getService();
            IBazCallback callback1 = new BazCallback();
            IBazCallback callback2 = new BazCallback();
            IServiceManager manager = IServiceManager.getService();

            // test hwbinder proxies
            ExpectEqual(proxy1, proxy2); // same proxy class
            ExpectEqual(proxy1, proxy3); // different proxy class

            // negative tests
            ExpectNotEqual(proxy1, null);
            ExpectNotEqual(proxy1, callback1); // proxy != stub
            ExpectNotEqual(proxy1, manager);

            // HidlSupport.interfacesEqual use overridden .equals for stubs
            ExpectEqual(callback1, callback1);
            ExpectEqual(callback1, callback2);
            callback1.hey();
            ExpectNotEqual(callback1, callback2);
            callback2.hey();
            ExpectEqual(callback1, callback2);

            // test hash for proxies
            java.util.HashSet<IBase> set = new java.util.HashSet<>();
            set.add(proxy1);
            ExpectTrue(set.contains(proxy1)); // hash is stable
            ExpectTrue(set.contains(proxy2));
            ExpectFalse(set.contains(manager));
        }
        {
            IBaz baz = IBaz.getService();
            ExpectTrue(baz != null);
            IBaz.StructWithInterface swi = new IBaz.StructWithInterface();
            swi.iface = IServiceManager.getService();
            swi.number = 12345678;
            IBaz.StructWithInterface swi_back = baz.haveSomeStructWithInterface(swi);
            ExpectTrue(swi_back != null);
            ExpectTrue(swi_back.iface != null);
            ExpectTrue(HidlSupport.interfacesEqual(swi.iface, swi_back.iface));
            ExpectTrue(swi_back.number == 12345678);
        }

        runClientSafeUnionTests();

        // currently no Java implementation of this
        if (!proxy.isJava()) {
            runClientMemoryTests();
        }

        // --- DEATH RECIPIENT TESTING ---
        // This must always be done last, since it will kill the native server process
        HidlDeathRecipient recipient1 = new HidlDeathRecipient();
        HidlDeathRecipient recipient2 = new HidlDeathRecipient();

        final int cookie1 = 0x1481;
        final int cookie2 = 0x1482;
        final int cookie3 = 0x1483;
        ExpectTrue(proxy.linkToDeath(recipient1, cookie1));

        ExpectTrue(proxy.linkToDeath(recipient1, cookie3));
        ExpectTrue(proxy.unlinkToDeath(recipient1));

        ExpectTrue(proxy.linkToDeath(recipient2, cookie2));
        ExpectTrue(proxy.unlinkToDeath(recipient2));
        try {
            proxy.dieNow();
        } catch (DeadObjectException e) {
            // Expected
        }
        ExpectTrue(recipient1.waitUntilServiceDied(2000 /*timeoutMillis*/));
        ExpectTrue(!recipient2.waitUntilServiceDied(2000 /*timeoutMillis*/));
        ExpectTrue(recipient1.cookieMatches(cookie1));
        Log.d(TAG, "OK, exiting");
    }

    class Baz extends IBaz.Stub {
        // from IBase
        public boolean isJava() {
            Log.d(TAG, "Baz isJava");
            return true;
        }

        public void someBaseMethod() {
            Log.d(TAG, "Baz someBaseMethod");
        }

        public IBase.Foo someOtherBaseMethod(IBase.Foo foo) {
            Log.d(TAG, "Baz someOtherBaseMethod " + foo.toString());
            return foo;
        }

        public IBase.Foo[] someMethodWithFooArrays(IBase.Foo[] fooInput) {
            Log.d(TAG, "Baz someMethodWithFooArrays " + Arrays.toString(fooInput));

            IBase.Foo[] fooOutput = new IBase.Foo[2];
            fooOutput[0] = fooInput[1];
            fooOutput[1] = fooInput[0];

            return fooOutput;
        }

        public ArrayList<IBase.Foo> someMethodWithFooVectors(
                ArrayList<IBase.Foo> fooInput) {
            Log.d(TAG, "Baz someMethodWithFooVectors " + fooInput.toString());

            ArrayList<IBase.Foo> fooOutput = new ArrayList<IBase.Foo>();
            fooOutput.add(fooInput.get(1));
            fooOutput.add(fooInput.get(0));

            return fooOutput;
        }

        public IBase.VectorOfArray someMethodWithVectorOfArray(
                IBase.VectorOfArray in) {
            Log.d(TAG, "Baz someMethodWithVectorOfArray " + in.toString());

            IBase.VectorOfArray out = new IBase.VectorOfArray();
            int n = in.addresses.size();
            for (int i = 0; i < n; ++i) {
                out.addresses.add(in.addresses.get(n - i - 1));
            }

            return out;
        }

        public ArrayList<byte[/* 6 */]> someMethodTakingAVectorOfArray(
                ArrayList<byte[/* 6 */]> in) {
            Log.d(TAG, "Baz someMethodTakingAVectorOfArray");

            int n = in.size();
            ArrayList<byte[]> out = new ArrayList<byte[]>();
            for (int i = 0; i < n; ++i) {
                out.add(in.get(n - i - 1));
            }

            return out;
        }

        public IBase.StringMatrix3x5 transpose(IBase.StringMatrix5x3 in) {
            Log.d(TAG, "Baz transpose " + in.toString());

            IBase.StringMatrix3x5 out = new IBase.StringMatrix3x5();
            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 5; ++j) {
                    out.s[i][j] = in.s[j][i];
                }
            }

            return out;
        }

        public String[][] transpose2(String[][] in) {
            Log.d(TAG, "Baz transpose2 " + Arrays.deepToString(in));

            String[][] out = new String[3][5];
            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 5; ++j) {
                    out[i][j] = in[j][i];
                }
            }

            return out;
        }

        public boolean someBoolMethod(boolean x) {
            Log.d(TAG, "Baz someBoolMethod(" + x + ")");

            return !x;
        }

        public boolean[] someBoolArrayMethod(boolean[] x) {
            Log.d(TAG, "Baz someBoolArrayMethod(" + Arrays.toString(x) + ")");

            boolean[] out = new boolean[4];
            out[0] = !x[0];
            out[1] = !x[1];
            out[2] = !x[2];
            out[3] = true;

            return out;
        }

        public ArrayList<Boolean> someBoolVectorMethod(ArrayList<Boolean> x) {
            Log.d(TAG, "Baz someBoolVectorMethod(" + x.toString() + ")");

            ArrayList<Boolean> out = new ArrayList<Boolean>();
            for (int i = 0; i < x.size(); ++i) {
                out.add(!x.get(i));
            }

            return out;
        }

        public void doThis(float param) {
            Log.d(TAG, "Baz doThis " + param);
        }

        public int doThatAndReturnSomething(long param) {
            Log.d(TAG, "Baz doThatAndReturnSomething " + param);
            return 666;
        }

        public double doQuiteABit(int a, long b, float c, double d) {
            Log.d(TAG, "Baz doQuiteABit " + a + ", " + b + ", " + c + ", " + d);
            return 666.5;
        }

        public int[] doSomethingElse(int[] param) {
            Log.d(TAG, "Baz doSomethingElse " + Arrays.toString(param));

            int[] something = new int[32];
            for (int i = 0; i < 15; ++i) {
                something[i] = 2 * param[i];
                something[15 + i] = param[i];
            }
            something[30] = 1;
            something[31] = 2;

            return something;
        }

        public String doStuffAndReturnAString() {
            Log.d(TAG, "doStuffAndReturnAString");
            return "Hello, world!";
        }

        public ArrayList<Integer> mapThisVector(ArrayList<Integer> param) {
            Log.d(TAG, "mapThisVector " + param.toString());

            ArrayList<Integer> out = new ArrayList<Integer>();

            for (int i = 0; i < param.size(); ++i) {
                out.add(2 * param.get(i));
            }

            return out;
        }

        public void takeAMask(byte bf, byte first, IBase.MyMask second, byte third,
                takeAMaskCallback cb) {
            cb.onValues(bf, (byte) (bf | first), (byte) (second.value & bf), (byte) (bf & third));
        }

        public LotsOfPrimitiveArrays testArrays(LotsOfPrimitiveArrays in) {
            Log.d(TAG, "tesArrays " + in.toString());
            return in;
        }

        public ArrayList<byte[]> testByteVecs(ArrayList<byte[]> in) {
            return in;
        }

        public ArrayList<boolean[]> testBooleanVecs(ArrayList<boolean[]> in) {
            return in;
        }

        public ArrayList<double[]> testDoubleVecs(ArrayList<double[]> in) {
            return in;
        }

        public byte returnABitField() {
            return 0;
        }

        public int size(int size) {
            return size;
        }

        @Override
        public ArrayList<NestedStruct> getNestedStructs() throws RemoteException {
            return new ArrayList<>();
        }

        class BazCallback extends IBazCallback.Stub {
            public void heyItsMe(IBazCallback cb) {
                Log.d(TAG, "SERVER: heyItsMe");
            }

            public void hey() {
                Log.d(TAG, "SERVER: hey");
            }
        }

        public void callMe(IBazCallback cb) throws RemoteException {
            Log.d(TAG, "callMe");
            cb.heyItsMe(new BazCallback());
        }

        private IBazCallback mStoredCallback;
        public void callMeLater(IBazCallback cb) {
            mStoredCallback = cb;
        }

        public void iAmFreeNow() throws RemoteException {
            if (mStoredCallback != null) {
                mStoredCallback.hey();
            }
        }

        public void dieNow() { System.exit(0); }

        public byte useAnEnum(byte zzz) {
            Log.d(TAG, "useAnEnum " + zzz);
            return SomeEnum.quux;
        }

        public String[] haveSomeStrings(String[] array) {
            Log.d(TAG, "haveSomeStrings ["
                        + "\"" + array[0] + "\", "
                        + "\"" + array[1] + "\", "
                        + "\"" + array[2] + "\"]");

            String[] result = new String[2];
            result[0] = "Hello";
            result[1] = "World";

            return result;
        }

        public ArrayList<String> haveAStringVec(ArrayList<String> vector) {
            Log.d(TAG, "haveAStringVec ["
                        + "\"" + vector.get(0) + "\", "
                        + "\"" + vector.get(1) + "\", "
                        + "\"" + vector.get(2) + "\"]");

            ArrayList<String> result = new ArrayList<String>();
            result.add("Hello");
            result.add("World");

            return result;
        }

        public ArrayList<Byte> repeatBitfieldVec(ArrayList<Byte> vector) { return vector; }

        public void returnABunchOfStrings(returnABunchOfStringsCallback cb) {
            cb.onValues("Eins", "Zwei", "Drei");
        }

        public StructWithInterface haveSomeStructWithInterface(StructWithInterface swi) {
            return swi;
        }
    }

    class SafeUnion extends ISafeUnion.Stub {
        @Override
        public LargeSafeUnion newLargeSafeUnion() {
            Log.d(TAG, "SERVER: newLargeSafeUnion");
            return new LargeSafeUnion();
        }

        @Override
        public LargeSafeUnion setA(LargeSafeUnion safeUnion, byte a) {
            Log.d(TAG, "SERVER: setA(" + a + ")");
            safeUnion.a(a);

            return safeUnion;
        }

        @Override
        public LargeSafeUnion setB(LargeSafeUnion safeUnion, short b) {
            Log.d(TAG, "SERVER: setB(" + b + ")");
            safeUnion.b(b);

            return safeUnion;
        }

        @Override
        public LargeSafeUnion setC(LargeSafeUnion safeUnion, int c) {
            Log.d(TAG, "SERVER: setC(" + c + ")");
            safeUnion.c(c);

            return safeUnion;
        }

        @Override
        public LargeSafeUnion setD(LargeSafeUnion safeUnion, long d) {
            Log.d(TAG, "SERVER: setD(" + d + ")");
            safeUnion.d(d);

            return safeUnion;
        }

        @Override
        public LargeSafeUnion setE(LargeSafeUnion safeUnion, byte[/* 13 */] e) {
            Log.d(TAG, "SERVER: setE(" + Arrays.toString(e) + ")");
            safeUnion.e(e);

            return safeUnion;
        }

        @Override
        public LargeSafeUnion setF(LargeSafeUnion safeUnion, long[/* 5 */] f) {
            Log.d(TAG, "SERVER: setF(" + Arrays.toString(f) + ")");
            safeUnion.f(f);

            return safeUnion;
        }

        @Override
        public LargeSafeUnion setG(LargeSafeUnion safeUnion, String g) {
            Log.d(TAG, "SERVER: setG(" + g + ")");
            safeUnion.g(g);

            return safeUnion;
        }

        @Override
        public LargeSafeUnion setH(LargeSafeUnion safeUnion, ArrayList<Boolean> h) {
            Log.d(TAG, "SERVER: setH(" + h + ")");
            safeUnion.h(h);

            return safeUnion;
        }

        @Override
        public LargeSafeUnion setI(LargeSafeUnion safeUnion, ArrayList<Long> i) {
            Log.d(TAG, "SERVER: setI(" + i + ")");
            safeUnion.i(i);

            return safeUnion;
        }

        @Override
        public LargeSafeUnion setJ(LargeSafeUnion safeUnion, ISafeUnion.J j) {
            Log.d(TAG, "SERVER: setJ(" + j + ")");
            safeUnion.j(j);

            return safeUnion;
        }

        @Override
        public LargeSafeUnion setK(LargeSafeUnion safeUnion, LargeSafeUnion.K k) {
            Log.d(TAG, "SERVER: setK(" + k + ")");
            safeUnion.k(k);

            return safeUnion;
        }

        @Override
        public LargeSafeUnion setL(LargeSafeUnion safeUnion, SmallSafeUnion l) {
            Log.d(TAG, "SERVER: setL(" + l + ")");
            safeUnion.l(l);

            return safeUnion;
        }

        @Override
        public LargeSafeUnion setM(LargeSafeUnion safeUnion, byte m) {
            Log.d(TAG, "SERVER: setM(" + m + ")");
            safeUnion.m(m);

            return safeUnion;
        }

        @Override
        public LargeSafeUnion setN(LargeSafeUnion safeUnion, byte n) {
            Log.d(TAG, "SERVER: setN(" + n + ")");
            safeUnion.n(n);

            return safeUnion;
        }

        @Override
        public InterfaceTypeSafeUnion newInterfaceTypeSafeUnion() {
            Log.d(TAG, "SERVER: newInterfaceTypeSafeUnion");
            return new InterfaceTypeSafeUnion();
        }

        @Override
        public InterfaceTypeSafeUnion setInterfaceA(InterfaceTypeSafeUnion safeUnion, int a) {
            Log.d(TAG, "SERVER: setInterfaceA(" + a + ")");
            safeUnion.a(a);

            return safeUnion;
        }

        @Override
        public InterfaceTypeSafeUnion setInterfaceB(
            InterfaceTypeSafeUnion safeUnion, byte[/* 7 */] b) {
            Log.d(TAG, "SERVER: setInterfaceB(" + Arrays.toString(b) + ")");
            safeUnion.b(b);

            return safeUnion;
        }

        @Override
        public InterfaceTypeSafeUnion setInterfaceC(
                InterfaceTypeSafeUnion safeUnion, android.hidl.base.V1_0.IBase c) {
            Log.d(TAG, "SERVER: setInterfaceC(" + c + ")");
            safeUnion.c(c);

            return safeUnion;
        }

        @Override
        public InterfaceTypeSafeUnion setInterfaceD(InterfaceTypeSafeUnion safeUnion, String d) {
            Log.d(TAG, "SERVER: setInterfaceD(" + d + ")");
            safeUnion.d(d);

            return safeUnion;
        }

        @Override
        public InterfaceTypeSafeUnion setInterfaceE(
            InterfaceTypeSafeUnion safeUnion, ArrayList<String> e) {
            Log.d(TAG, "SERVER: setInterfaceE(" + e + ")");
            safeUnion.e(e);

            return safeUnion;
        }

        @Override
        public InterfaceTypeSafeUnion setInterfaceF(
            InterfaceTypeSafeUnion safeUnion, NativeHandle f) {
            Log.d(TAG, "SERVER: setInterfaceF(" + f + ")");
            safeUnion.f(f);

            return safeUnion;
        }

        @Override
        public InterfaceTypeSafeUnion setInterfaceG(
            InterfaceTypeSafeUnion safeUnion, ArrayList<NativeHandle> g) {
            Log.d(TAG, "SERVER: setInterfaceG(" + g + ")");
            safeUnion.g(g);

            return safeUnion;
        }

        @Override
        public HandleTypeSafeUnion newHandleTypeSafeUnion() {
            Log.d(TAG, "SERVER: newHandleTypeSafeUnion");
            return new HandleTypeSafeUnion();
        }

        @Override
        public HandleTypeSafeUnion setHandleA(HandleTypeSafeUnion safeUnion, NativeHandle a) {
            Log.d(TAG, "SERVER: setHandleA(" + a + ")");
            safeUnion.a(a);

            return safeUnion;
        }

        @Override
        public HandleTypeSafeUnion setHandleB(HandleTypeSafeUnion safeUnion, NativeHandle[] b) {
            Log.d(TAG, "SERVER: setHandleB(" + Arrays.toString(b) + ")");
            safeUnion.b(b);

            return safeUnion;
        }

        @Override
        public HandleTypeSafeUnion setHandleC(HandleTypeSafeUnion safeUnion,
                                              ArrayList<NativeHandle> c) {
            Log.d(TAG, "SERVER: setHandleC(" + c + ")");
            safeUnion.c(c);

            return safeUnion;
        }
    }

    private void server() throws RemoteException {
        HwBinder.configureRpcThreadpool(1, true);

        Baz baz = new Baz();
        baz.registerAsService("default");

        try {
            IBaz.getService("default");
            throw new RuntimeException("Java in-process enabled");
        } catch (NoSuchElementException e) {
            // as expected
        }

        SafeUnion safeunionInterface = new SafeUnion();
        safeunionInterface.registerAsService("default");

        HwBinder.joinRpcThreadpool();
    }
}

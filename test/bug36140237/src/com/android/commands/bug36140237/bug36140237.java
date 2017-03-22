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

package com.android.commands.bug36140237;

import android.hardware.bug36140237.V1_0.IAppService;
import android.hardware.bug36140237.V1_0.IListener;
import android.hardware.bug36140237.V1_0.myData;

import android.os.HwBinder;
import android.os.RemoteException;
import android.util.Log;

import java.util.ArrayList;
import java.util.Arrays;

public final class bug36140237 {
    private static final String TAG = "bug36140237";

    public static void main(String[] args) {
        int exitCode = 1;
        try {
            exitCode = new bug36140237().run(args);
        } catch (Exception e) {
            Log.e(TAG, "Error ", e);
        }
        System.exit(exitCode);
    }

    public int run(String[] args) throws RemoteException {
        client();

        return 0;
    }

    class MyListener extends IListener.Stub {
        public MyListener() {
        }

        public void onDataReceived(myData data) throws RemoteException {
            Log.d(TAG, "onDataReceived " + data);
        }
    }

    private void client() throws RemoteException {
        IAppService appService = IAppService.getService();

        MyListener listener = new MyListener();
        boolean success = appService.registerToService(listener);

        myData data = new myData();
        data.abc = false;
        data.xyz = 667;
        data.listofStrings.add("Hello");
        data.listofStrings.add("world!");

        success = appService.sendData(data);

        Log.d(TAG, "OK, exiting");
    }
}

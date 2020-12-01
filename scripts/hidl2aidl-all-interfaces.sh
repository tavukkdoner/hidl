#!/usr/bin/env bash

# Runs all released packages through the hidl2aidl tool and reports any failures
# Requires that hidl2aidl is built.
# 'm hidl2aidl'

TEST_DIR=test_remove_me
ANY_FAIL=0
source ${ANDROID_BUILD_TOP}/system/tools/hidl/scripts/hal-queries.sh

for i in $(aosp-released-packages);
do
    hidl2aidl -o $TEST_DIR -f $i;
    if [ $? -ne 0 ]; then
        echo FAIL: $i;
        ANY_FAIL=1;
    fi
done
rm -rf $TEST_DIR
if [ $ANY_FAIL -eq 0 ]; then
    echo All passed!;
fi

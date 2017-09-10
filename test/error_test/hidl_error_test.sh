#!/bin/bash

for i in $(ls -d */); do
  hidl-gen -Lcheck -rtest:system/tools/hidl/test/error_test test.${i%%/}@1.0 > /dev/null 2>&1
  if [ $? -ne 1 ] ; then
    printf "FAIL: %s\n" ${i%%/}
    exit 1;
  fi
done

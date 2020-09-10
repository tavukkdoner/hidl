#!/usr/bin/env python3

import os
import subprocess
import unittest

def run_cmd(cmd, ignore_error=False):
    print("Running command:", cmd)
    p = subprocess.Popen(cmd, shell=True)
    p.communicate()
    if not ignore_error and p.returncode:
        raise subprocess.CalledProcessError(p.returncode, cmd)
    return p.returncode

class TestHidlJava(unittest.TestCase):
    pass

def cleanup(cmd):
    binary = cmd.split()[0]
    run_cmd("adb shell killall %s >/dev/null 2>&1" % binary, ignore_error=True)

def make_test(client, server):
    def test(self):
        try:
            env = "CLASSPATH=/data/framework/hidl_test_java_java.jar"

            cleanup(client)
            cleanup(server)
            run_cmd("adb shell \"( %s %s -s ) </dev/null >/dev/null 2>&1 &\"" % (env, server))
            run_cmd("adb shell %s %s -c" % (env, client))
        finally:
            cleanup(client)
            cleanup(server)
    return test

def has_binary(binary):
    return 0 == run_cmd("adb shell ls %s >/dev/null" % binary, ignore_error=True)

if __name__ == '__main__':
    cmds = ["app_process /data/framework com.android.commands.hidl_test_java.HidlTestJava"]

    if has_binary("/data/nativetest/hidl_test_java_native/hidl_test_java_native"):
        cmds += ["/data/nativetest/hidl_test_java_native/hidl_test_java_native"]

    if has_binary("/data/nativetest64/hidl_test_java_native/hidl_test_java_native"):
        cmds += ["/data/nativetest64/hidl_test_java_native/hidl_test_java_native"]

    assert len(cmds) >= 2

    def short_name(cmd):
        if "app" in cmd:
            return "java"
        if "64" in cmd:
            return "64"
        return "32"

    for client in cmds:
        for server in cmds:
            # TODO(b/168152294) test all combinations
            if client == server:
                continue
            test_name = 'test_%s_to_%s' % (short_name(client), short_name(server))
            test = make_test(client, server)
            setattr(TestHidlJava, test_name, test)

    suite = unittest.TestLoader().loadTestsFromTestCase(TestHidlJava)
    unittest.TextTestRunner(verbosity=2).run(suite)

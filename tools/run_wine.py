#!/usr/bin/env python3
"""Run a Windows program of the build under Wine: run_wine.py <wine> <wineserver> <program> [arguments...]

A wineserver exits 3 seconds after its last program, and a program that connects to it at that moment dies with "wine
client error:0: recvmsg: Connection reset by peer". So this first starts the prefix's server with a longer wait (it
does nothing if one is running), and runs the program once more if it still ends with that error. Any other failure,
the compiler's own errors included, is passed on as it is.
"""
import re
import subprocess
import sys
import tempfile

SERVER_SECONDS = 60
CONNECTION_LOST = re.compile(rb"^wine client error:\w+: \w+: Connection reset by peer", re.M)


def run(command):
    # A file, not a pipe: Wine's background processes would inherit the pipe and keep it open.
    with tempfile.TemporaryFile() as output:
        status = subprocess.run(command, stdin=subprocess.DEVNULL, stdout=output, stderr=subprocess.STDOUT).returncode
        output.seek(0)
        return status, output.read()


def main():
    wine, server, *program = sys.argv[1:]
    run([server, f"-p{SERVER_SECONDS}"])
    status, output = run([wine, *program])
    if status and CONNECTION_LOST.search(output):
        print("run_wine.py: lost the connection to wineserver, trying once more", flush=True)
        status, output = run([wine, *program])
    sys.stdout.buffer.write(output)
    return status if status >= 0 else 128 - status


if __name__ == "__main__":
    sys.exit(main())

# FujiPrint prototype 0.1 — offline mock

This is a host-side test of strict sequential chunk validation, not a printer driver or camera firmware. It sends no network traffic and cannot print a photograph. The test data is synthetic and is not a valid JPEG. Real printer request sizes, retry semantics and session framing remain unverified.

On a Mac or Linux computer with a C compiler:

    cc -std=c11 -Wall -Wextra -Werror transfer.c -o transfer-test
    ./transfer-test

Expected: PASS: mock transfer, reassembly, invalid offset, length, capacity and completion checks

Never install this on the X100VI. No physical printer or camera test has been performed.

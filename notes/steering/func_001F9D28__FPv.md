# func_001F9D28__FPv (0x001F9D28, _Unknown/tu_001F8C98, w08-r3)

97.47% on the branch; MATCH in the test build (native 991111, `-DSKIP_ASM`) with

```cpp
        int status = ASYNCFILE_getstatus(self->Unknown0004);
        if (status == 1) {
            ... // release, use and free the shapes, clear the handle
        } else if (status == -1) {
            return 0;
        } else {
            return 0;
        }
```

- What it changes: one more use of status, which puts it before the argument in register allocation. No instruction is left of the test.
- For it: ASYNCFILE_getstatus does return -1 for an unknown handle, and sound/asyncsys tests for it. An error message compiled out of the
  release build would leave exactly this.
- Against: both arms do the same, so nothing in retail's code shows the test. Left out.

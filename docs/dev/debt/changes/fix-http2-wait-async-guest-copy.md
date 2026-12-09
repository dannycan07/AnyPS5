# libSceHttp2

## change [sceHttp2WaitAsync]

- [sceHttp2WaitAsync](../../../core/libs/prx/libSceHttp2/Export.cpp) (libSceHttp2) - copies the queued async result to `result` and reads and writes back `timeout` through `GuestCopyIn_nid_no_patch` and `GuestCopyOut_nid_no_patch` while preserving `errno`, returning `0x817B1225` (`ERROR_NULL_POINTER`) without dequeuing the completion if `result` is unwritable or `timeout` is unreadable or unwritable; whether the console returns an error or faults on unmapped memory is unmeasured.

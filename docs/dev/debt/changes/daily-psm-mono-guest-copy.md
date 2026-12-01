# libScePsm

## add Functional

- [ScePsmMonoArrayLength, ScePsmMonoStringLength, ScePsmMonoStringToUtf8 and ScePsmMonoGcWbarrierGenericStore](../../../core/libs/prx/libScePsm/Export.cpp) (libScePsm) - reading the array length, string length and UTF-16 characters through `GuestCopyIn_nid_no_patch` and writing the barrier slot through `GuestCopyOut_nid_no_patch`, preserving `errno`, is a host-safety fallback: the length accessors return 0, `ScePsmMonoStringToUtf8` returns null and the store is skipped on inaccessible guest pointers; the firmware faults on those pointers instead and its behaviour is not measured on a console.

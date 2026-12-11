# libSceHttp2

## add Functional

- [sceHttp2SendRequestAsync](../../../core/libs/prx/libSceHttp2/Export.cpp) (libSceHttp2) - the `kqueue_option` structure is copied in with `GuestCopyIn_nid_no_patch` before the request is queued; an unreadable one returns 0x817B11FE, as an unreadable body does, with `errno` preserved and nothing queued. A host-safety fallback: console behaviour on unmapped memory is unmeasured.

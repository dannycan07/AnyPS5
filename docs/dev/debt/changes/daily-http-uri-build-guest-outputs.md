# libSceHttp

## add Functional

- [sceHttpUriBuild output access](../../../core/libs/prx/libSceHttp/src/Uri.cpp) (libSceHttp) - returning `SCE_HTTP_ERROR_INVALID_VALUE` (`0x804311FE`) for an unwritable output buffer or size pointer through `GuestCopyOut_nid_no_patch`, preserving host errno, is a host-safety fallback; the firmware does not check pointer accessibility and its behaviour there is not measured on a console. Reading the element and its string fields still uses direct pointer access.

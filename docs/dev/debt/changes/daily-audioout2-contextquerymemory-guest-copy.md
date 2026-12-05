# libSceAudioOut

## add Functional

- [sceAudioOut2ContextQueryMemory guest pointer](../../../core/libs/prx/libSceAudioOut/src/AudioOut2Context.cpp) (libSceAudioOut) - reading the context parameters through `GuestCopyIn_nid_no_patch`, returning `0x80260502` while preserving `errno` on an unreadable pointer, is a host-safety fallback; the firmware behaviour for an inaccessible parameter pointer is not measured on a console.

# libSceAudioOut

## add Functional

- [sceAudioOutOutputs](../../../core/libs/prx/libSceAudioOut/src/AudioOut.cpp) (libSceAudioOut) - reading the output parameter array through `GuestCopyIn_nid_no_patch` and returning `SCE_AUDIO_OUT_ERROR_INVALID_POINTER` (`0x80260004`) while preserving `errno` when an entry is unreadable is a host-safety fallback; the firmware faults on such a pointer instead and its behaviour is not measured on a console.

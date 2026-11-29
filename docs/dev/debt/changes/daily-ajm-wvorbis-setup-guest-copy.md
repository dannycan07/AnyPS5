# libSceAjm.native

## add Functional

- [sceAjmDecWVorbisCreateSetupPacket](../../../core/libs/prx/libSceAjm.native/Export.cpp) (libSceAjmWVorbis, implemented in libSceAjm.native) - the parameter block is copied from guest memory before validation, and an unreadable block returns `0x8A6E0001` like a null one. The console error on unmapped memory is unmeasured; this follows `sceAjmDecWVorbisCreateHeaderPacket`. The export still throws after validation.

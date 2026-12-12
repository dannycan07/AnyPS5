# libSceAudioOut

## add Mastering guest access

- [sceAudioOut2ContextSetAttributes and sceAudioOut2LoContextSetAttributes](../../../core/libs/prx/libSceAudioOut/src/AudioOut2Context.cpp) - each attribute record is read through a checked guest copy, and an unreadable record returns `0x80268001`, the code the null attribute list already returns. Console behavior on unmapped guest addresses is unmeasured.

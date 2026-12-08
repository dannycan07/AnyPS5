# libSceSystemService

## add Functional

- [sceAppMessagingTryGetEventFlag guest output](../../../core/libs/prx/libSceSystemService/src/AppMessaging.cpp) (libSceSystemService) - the console's error for a flags pointer it cannot write is not measured. As a host-safety fallback the call returns 0x80C50004, its null-pointer code, leaves the event flags uncleared and preserves `errno`.

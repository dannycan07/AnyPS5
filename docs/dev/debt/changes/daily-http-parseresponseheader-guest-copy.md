# libSceHttp

## change [sceHttpGetCookie](../../../core/libs/prx/libSceHttp/src/Cookies.cpp)

- [sceHttpGetCookie](../../../core/libs/prx/libSceHttp/src/Cookies.cpp), [URI functions](../../../core/libs/prx/libSceHttp/src/Uri.cpp) and [Aps5HttpClient_Read](../../../core/libs/prx/libSceHttp/src/Client.cpp) still read or write guest buffers in place, so an unmapped buffer crashes the host instead of returning `ERROR_INVALID_VALUE`. `sceHttpGetCookie` needs a stored cookie, which the tests cannot create offline. The Uri and Client functions overlap open pull requests. [sceHttpParseResponseHeader](../../../core/libs/prx/libSceHttp/Export.cpp) copies the field name and writes its outputs through the guest copy helpers and returns `0x804321FE` when one is unreadable or unwritable, which is not measured on a console; it still reads the header in place, since it returns pointers into it.

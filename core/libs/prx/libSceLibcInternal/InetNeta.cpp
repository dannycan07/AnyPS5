/*
 * Copyright (c) 2004 by Internet Systems Consortium, Inc. ("ISC")
 * Copyright (c) 1996,1999 by Internet Software Consortium.
 *
 * Permission to use, copy, modify, and distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND ISC DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS.  IN NO EVENT SHALL ISC BE LIABLE FOR
 * ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
 * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
 * ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT
 * OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 */
/* Adapted from FreeBSD release/11.4.0 lib/libc/inet/inet_neta.c: https://github.com/freebsd/freebsd-src/blob/8c639945a44588f6cfdddfb057bb5aad88735da0/lib/libc/inet/inet_neta.c */
#include "prx/libSceLibcInternal/include/Api.hpp"
#include "prx/libc/include/Api.hpp"
#include "prx/libc/include/General.hpp"
#include "prx/libc/include/general/VabiMacros.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace {

// FreeBSD EMSGSIZE, as the guest reads it.
constexpr int MessageTooLong = 40;

}

extern "C" char* APS5_VABI inet_neta_nid_postfix(std::uint32_t source, char* destination, std::size_t size) {
    char local[sizeof "255.255.255.255"] = {};
    char* cursor = local;
    const auto flush = [&] {
        const std::size_t written = cursor == local ? 0 : static_cast<std::size_t>(cursor - local) + 1;
        if (!GuestCopyOut_nid_no_patch(destination, local, written)) APS5_INVALID_ARG_EX;
    };
    while (source != 0) {
        const auto octet = static_cast<unsigned char>(source >> 24);
        source <<= 8;
        if (octet == 0) continue;
        if (size < sizeof "255.") {
            flush();
            *__error_nid_postfix() = MessageTooLong;
            return nullptr;
        }
        char* const start = cursor;
        cursor += std::snprintf(cursor, size, "%u", static_cast<unsigned int>(octet));
        if (source != 0) {
            *cursor++ = '.';
            *cursor = '\0';
        }
        size -= static_cast<std::size_t>(cursor - start);
    }
    if (cursor == local) {
        if (size < sizeof "0.0.0.0") {
            *__error_nid_postfix() = MessageTooLong;
            return nullptr;
        }
        std::strcpy(cursor, "0.0.0.0");
        cursor += sizeof "0.0.0.0" - 1;
    }
    flush();
    return destination;
}

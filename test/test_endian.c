#include <p101_endian/endian.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static int failures;

#define EXPECT(expression)                                                                                                             \
    do                                                                                                                                 \
    {                                                                                                                                  \
        if(!(expression))                                                                                                              \
        {                                                                                                                              \
            fprintf(stderr, "%s:%d: error: %s\n", __FILE__, __LINE__, #expression);                                                  \
            failures++;                                                                                                                \
        }                                                                                                                              \
    } while(0)

static bool native_is_little_endian(void)
{
    const uint16_t value = UINT16_C(0x0102);
    const uint8_t *bytes;

    bytes = (const uint8_t *)&value;
    return bytes[0] == UINT8_C(0x02);
}

int main(void)
{
    const uint16_t value16 = UINT16_C(0x1234);
    const uint32_t value32 = UINT32_C(0x12345678);
    const uint64_t value64 = UINT64_C(0x0123456789abcdef);
    int            status;

    EXPECT(p101_bswap16(NULL, value16) == UINT16_C(0x3412));
    EXPECT(p101_bswap32(NULL, value32) == UINT32_C(0x78563412));
    EXPECT(p101_bswap64(NULL, value64) == UINT64_C(0xefcdab8967452301));
    EXPECT(p101_le16toh(NULL, p101_htole16(NULL, value16)) == value16);
    EXPECT(p101_be32toh(NULL, p101_htobe32(NULL, value32)) == value32);
    EXPECT(p101_le64toh(NULL, p101_htole64(NULL, value64)) == value64);
    EXPECT(p101_is_little_endian(NULL) == native_is_little_endian());
    status = failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
    return status;
}

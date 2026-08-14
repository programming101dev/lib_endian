#include <p101_endian/endian.h>
#include <p101_env/env.h>
#include <p101_error/error.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static int failures;

#define EXPECT(expression)                                                                                                                                                                                                                                         \
    do                                                                                                                                                                                                                                                             \
    {                                                                                                                                                                                                                                                              \
        if(!(expression))                                                                                                                                                                                                                                          \
        {                                                                                                                                                                                                                                                          \
            fprintf(stderr, "%s:%d: error: %s\n", __FILE__, __LINE__, #expression);                                                                                                                                                                                \
            failures++;                                                                                                                                                                                                                                            \
        }                                                                                                                                                                                                                                                          \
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
    struct p101_error *err;
    struct p101_env   *env;
    const uint16_t     value16 = UINT16_C(0x1234);
    const uint32_t     value32 = UINT32_C(0x12345678);
    const uint64_t     value64 = UINT64_C(0x0123456789abcdef);
    uint16_t           converted16;
    uint16_t           restored16;
    uint32_t           converted32;
    uint32_t           restored32;
    uint64_t           converted64;
    uint64_t           restored64;
    bool               detected_little_endian;
    bool               expected_little_endian;
    int                status;

    err = p101_error_create(false);
    env = p101_env_create(err, NULL);
    EXPECT(err != NULL);
    EXPECT(env != NULL);

    converted16 = p101_bswap16(env, value16);
    EXPECT(converted16 == UINT16_C(0x3412));
    converted32 = p101_bswap32(env, value32);
    EXPECT(converted32 == UINT32_C(0x78563412));
    converted64 = p101_bswap64(env, value64);
    EXPECT(converted64 == UINT64_C(0xefcdab8967452301));

    converted16 = p101_htole16(env, value16);
    restored16  = p101_le16toh(env, converted16);
    EXPECT(restored16 == value16);
    converted16 = p101_htobe16(env, value16);
    restored16  = p101_be16toh(env, converted16);
    EXPECT(restored16 == value16);

    converted32 = p101_htole32(env, value32);
    restored32  = p101_le32toh(env, converted32);
    EXPECT(restored32 == value32);
    converted32 = p101_htobe32(env, value32);
    restored32  = p101_be32toh(env, converted32);
    EXPECT(restored32 == value32);

    converted64 = p101_htole64(env, value64);
    restored64  = p101_le64toh(env, converted64);
    EXPECT(restored64 == value64);
    converted64 = p101_htobe64(env, value64);
    restored64  = p101_be64toh(env, converted64);
    EXPECT(restored64 == value64);

    detected_little_endian = p101_is_little_endian(env);
    expected_little_endian = native_is_little_endian();
    EXPECT(detected_little_endian == expected_little_endian);
    p101_env_destroy(env);
    p101_error_destroy(err);
    status = failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
    return status;
}

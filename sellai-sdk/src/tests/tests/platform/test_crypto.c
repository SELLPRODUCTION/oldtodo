// test_crypto.c — SHA1/HMAC known vectors / відомі вектори SHA1/HMAC
// Libraries
#include <stdio.h>
#include <string.h>
// Scripts
#include "tests/framework/assert.h"
#include "platform/crypto/crypto.h"
static void hex20(const unsigned char mac[20], char out[41]) {
    for (int i = 0; i < 20; i++) snprintf(out + i * 2, 3, "%02x", mac[i]);
}
TEST(sha1_vectors) {
    unsigned char mac[20];
    char hex[41];
    sha1("abc", 3, mac);
    hex20(mac, hex);
    ASSERT_STR_EQ(hex, "a9993e364706816aba3e25717850c26c9cd0d89d");
    sha1("", 0, mac);
    hex20(mac, hex);
    ASSERT_STR_EQ(hex, "da39a3ee5e6b4b0d3255bfef95601890afd80709");
    const char *longmsg = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
    sha1(longmsg, strlen(longmsg), mac);
    hex20(mac, hex);
    ASSERT_STR_EQ(hex, "84983e441c3bd26ebaae4aa1f95129e5e54670f1");
}
TEST(hmac_sha1_vectors) {
    unsigned char mac[20];
    char hex[41];
    unsigned char key1[20];
    memset(key1, 0x0b, sizeof key1);
    hmac_sha1(key1, sizeof key1, "Hi There", 8, mac);
    hex20(mac, hex);
    ASSERT_STR_EQ(hex, "b617318655057264e28bc0b6fb378c8ef146be00");
    const char *msg2 = "what do ya want for nothing?";
    hmac_sha1("Jefe", 4, msg2, strlen(msg2), mac);
    hex20(mac, hex);
    ASSERT_STR_EQ(hex, "effcdf6ae5eb2fa2d27416d5f184df9c259a7c79");
    unsigned char key6[80];
    memset(key6, 0xaa, sizeof key6);
    const char *msg6 = "Test Using Larger Than Block-Size Key - Hash Key First";
    hmac_sha1(key6, sizeof key6, msg6, strlen(msg6), mac);
    hex20(mac, hex);
    ASSERT_STR_EQ(hex, "aa4ae5e15272d00e95705637ce8a3b55ed402112");
    const char *msg7 = "Test Using Larger Than Block-Size Key and Larger Than One Block-Size Data";
    hmac_sha1(key6, sizeof key6, msg7, strlen(msg7), mac);
    hex20(mac, hex);
    ASSERT_STR_EQ(hex, "e8e99d0f45237d786d6bbaa7965c7808bbff1a91");
}
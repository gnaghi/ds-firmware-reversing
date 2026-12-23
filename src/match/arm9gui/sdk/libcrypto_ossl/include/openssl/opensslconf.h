/* nioufw: configuration of the NitroCrypto build (32-bit words, no long long, no FILE API) */
#define THIRTY_TWO_BIT
#undef BN_LLONG
#undef SIXTY_FOUR_BIT
#undef SIXTY_FOUR_BIT_LONG
#define NO_FP_API
#define OPENSSL_NO_FP_API
/* NitroCrypto changes to OpenSSL 0.9.6, rebuilt from the firmware code */
#define NIOUFW_NITROCRYPTO

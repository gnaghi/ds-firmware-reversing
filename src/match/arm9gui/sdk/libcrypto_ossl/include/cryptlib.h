/* nioufw: minimal stand-in for OpenSSL cryptlib.h (allocation, errors, locks) */
#include <stdlib.h>
#include <string.h>
#define BNerr(f, r)             ((void)0)
#define OPENSSL_malloc(n)       malloc(n)
#define OPENSSL_free(p)         free(p)
#define OPENSSL_realloc(p, n)   realloc(p, n)
#define Malloc(n)               malloc(n)
#define Free(p)                 free(p)
#define Realloc(p, n)           realloc(p, n)
#define CRYPTO_LOCK_BN          0
#define CRYPTO_w_lock(x)
#define CRYPTO_w_unlock(x)
#define CRYPTO_r_lock(x)
#define CRYPTO_r_unlock(x)
#define OPENSSL_VERSION_PTEXT   " part of OpenSSL"
#define MS_STATIC               static
#define NOPROTO_DISABLED
void   *malloc(unsigned long size);
void    free(void *p);
void   *realloc(void *p, unsigned long size);
int     sprintf(char *s, const char *format, ...);
void    OPENSSL_cleanse(void *p, unsigned long len);

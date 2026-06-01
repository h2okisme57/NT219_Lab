#include <openssl/evp.h>
#include <cstring>
#include <iostream>

#ifdef _WIN32
    #define EXPORT_API extern "C" __declspec(dllexport)
#else
    #define EXPORT_API extern "C"
#endif

EXPORT_API int get_digest_length(const char* algo) {
    OpenSSL_add_all_digests();
    const EVP_MD* md = EVP_get_digestbyname(algo);
    return md ? EVP_MD_size(md) : -1;
}

EXPORT_API int hash_text(const char* algo, const unsigned char* data, size_t len, unsigned char* out, unsigned int* out_len) {
    const EVP_MD* md = EVP_get_digestbyname(algo);
    if (!md) return 0;
    
    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    if (!ctx) return 0;
    
    if (EVP_DigestInit_ex(ctx, md, nullptr) &&
        EVP_DigestUpdate(ctx, data, len) &&
        EVP_DigestFinal_ex(ctx, out, out_len)) {
        EVP_MD_CTX_free(ctx);
        return 1;
    }
    
    EVP_MD_CTX_free(ctx);
    return 0;
}
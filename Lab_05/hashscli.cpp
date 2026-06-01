#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
#include <openssl/evp.h>

class Hasher {
private:
    const EVP_MD* md;

public:
    Hasher(const std::string& algo) {
        OpenSSL_add_all_digests();
        md = EVP_get_digestbyname(algo.c_str());
        if (!md) throw std::runtime_error("Unsupported algorithm: " + algo);
    }

    std::vector<unsigned char> hash_data(const unsigned char* data, size_t len) {
        EVP_MD_CTX* ctx = EVP_MD_CTX_new();
        std::vector<unsigned char> digest(EVP_MAX_MD_SIZE);
        unsigned int digest_len = 0;

        EVP_DigestInit_ex(ctx, md, nullptr);
        EVP_DigestUpdate(ctx, data, len);
        EVP_DigestFinal_ex(ctx, digest.data(), &digest_len);
        EVP_MD_CTX_free(ctx);

        digest.resize(digest_len);
        return digest;
    }

    std::vector<unsigned char> hash_file(const std::string& filepath) {
        std::ifstream file(filepath, std::ios::binary);
        if (!file.is_open()) throw std::runtime_error("Cannot open file: " + filepath);

        EVP_MD_CTX* ctx = EVP_MD_CTX_new();
        EVP_DigestInit_ex(ctx, md, nullptr);

        char buffer[4096];
        while (file.read(buffer, sizeof(buffer))) {
            EVP_DigestUpdate(ctx, buffer, file.gcount());
        }
        EVP_DigestUpdate(ctx, buffer, file.gcount());

        std::vector<unsigned char> digest(EVP_MAX_MD_SIZE);
        unsigned int digest_len = 0;
        EVP_DigestFinal_ex(ctx, digest.data(), &digest_len);
        EVP_MD_CTX_free(ctx);
        file.close();

        digest.resize(digest_len);
        return digest;
    }
};

void print_hex(const unsigned char* data, unsigned int len) {
    for (unsigned int i = 0; i < len; ++i) printf("%02x", data[i]);
    std::printf("\n");
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cout << "Usage: hash_cli [algo] [-s text / -f path]\n";
        return 1;
    }
    std::string algorithm = argv[1];
    std::string mode = argv[2];
    try {
        Hasher hasher(algorithm);
        if (mode == "-s") {
            std::cout << "Input (text): " << argv[3] << "\nAlgorithm: " << algorithm << "\nDigest: ";
            auto digest = hasher.hash_data((const unsigned char*)argv[3], strlen(argv[3]));
            print_hex(digest.data(), digest.size());
        } else if (mode == "-f") {
            std::cout << "Input (file): " << argv[3] << "\nAlgorithm: " << algorithm << "\nDigest: ";
            auto digest = hasher.hash_file(argv[3]);
            print_hex(digest.data(), digest.size());
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    return 0;
}
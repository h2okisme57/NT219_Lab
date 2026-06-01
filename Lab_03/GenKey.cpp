#include <cryptopp/rsa.h>
#include <cryptopp/osrng.h>
#include <cryptopp/queue.h>
#include <cryptopp/files.h>
#include <iostream>

using namespace CryptoPP;

#ifdef _WIN32
    #define EXPORT_API extern "C" __declspec(dllexport)
#else
    #define EXPORT_API extern "C"
#endif

template<class KEY>
void SaveKeyToDER(const KEY& key, const char* filename) {
    ByteQueue queue;
    key.Save(queue);
    FileSink file(filename);
    queue.CopyTo(file);
    file.MessageEnd();
}

EXPORT_API void RSA_GenKey(unsigned int keySize, const char* privateKeyPath, const char* publicKeyPath, bool derFormat, bool pemFormat) {
    try {
        AutoSeededRandomPool rng;
        
        RSA::PrivateKey privateKey;
        privateKey.GenerateRandomWithKeySize(rng, keySize);
        
        RSA::PublicKey publicKey;
        publicKey.AssignFrom(privateKey);
        
        if (derFormat) {
            std::string privStr = std::string(privateKeyPath) + ".der";
            std::string pubStr = std::string(publicKeyPath) + ".der";
            SaveKeyToDER(privateKey, privStr.c_str());
            SaveKeyToDER(publicKey, pubStr.c_str());
        }
        
        if (pemFormat) {
            std::string privStr = std::string(privateKeyPath) + ".pem";
            std::string pubStr = std::string(publicKeyPath) + ".pem";
            SaveKeyToDER(privateKey, privStr.c_str());
            SaveKeyToDER(publicKey, pubStr.c_str());
        }
    } catch (...) {
        std::cerr << "Error occurred inside DLL during key generation.\n";
    }
}
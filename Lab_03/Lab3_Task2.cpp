#include <iostream>
#include <fstream>
#include <vector>
#include <cryptopp/rsa.h>
#include <cryptopp/osrng.h>
#include <cryptopp/queue.h>
#include <cryptopp/files.h>
#include <cryptopp/base64.h>
#include <cryptopp/filters.h>

using namespace CryptoPP;

// Hàm lưu Key xuống định dạng DER
template<class KEY>
void SaveKeyToDERFile(const KEY& key, const std::string& filename) {
    ByteQueue queue;
    key.Save(queue);
    FileSink file(filename.c_str());
    queue.CopyTo(file);
    file.MessageEnd();
}

// Hàm chuyển đổi thủ công từ DER sang PEM
void DERToPEM(const std::string& derFilename, const std::string& pemFilename, 
              const std::string& header, const std::string& footer) {
    std::ifstream derFile(derFilename, std::ios::binary);
    std::vector<char> derData((std::istreambuf_iterator<char>(derFile)),
                               std::istreambuf_iterator<char>());
    derFile.close();
    
    std::string base64Data;
    StringSource ss(reinterpret_cast<const byte*>(derData.data()), derData.size(), true,
        new Base64Encoder(
            new StringSink(base64Data), true, 64
        )
    );
    
    std::ofstream pemFile(pemFilename);
    pemFile << header << std::endl;
    pemFile << base64Data;
    pemFile << footer << std::endl;
    pemFile.close();
}

int main() {
    try {
        AutoSeededRandomPool rng; 
        
        // 1. Sinh khóa RSA 3072-bit
        RSA::PrivateKey privateKey; 
        privateKey.GenerateRandomWithKeySize(rng, 3072);
        
        RSA::PublicKey publicKey;
        publicKey.AssignFrom(privateKey);
        
        // 2. Lưu định dạng DER
        SaveKeyToDERFile(privateKey, "private_key.der");
        SaveKeyToDERFile(publicKey, "public_key.der");
        
        // 3. Đóng gói sang PEM bằng hàm tự cấu hình
        DERToPEM("private_key.der", "private_key.pem", 
                 "-----BEGIN PRIVATE KEY-----", "-----END PRIVATE KEY-----");
        DERToPEM("public_key.der", "public_key.pem", 
                 "-----BEGIN PUBLIC KEY-----", "-----END PUBLIC KEY-----");
        
        std::cout << "Keys generated and saved in both DER and PEM formats successfully.\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
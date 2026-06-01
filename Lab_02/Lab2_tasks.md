# Lab 2 – Tasks

1. **Documentation**
   - Generate a guide document for the **Crypto++ library**.

2. **Crypto++ Library Concepts**
   - Explore the **pipeline and source–sink structure**: inputs <---> processess <---> outputs
     - String-based sources/sinks  
     - File-based sources/sinks  
     - Array-based sources/sinks  
     - Other supported data streams  

3. **AES Implementation**
3.1 **AES Modes of Operation**
**Submits (inclass): (E)AES-256-* with text/file input, text/bibary output**
Detail in <https://www.cryptopp.com/wiki/Modes_of_Operation>

- **Basic Block Cipher Mode**
  - ECB (Electronic Codebook)

- **Chaining Modes**
  - CBC (Cipher Block Chaining)
  - CFB (Cipher Feedback)
  - OFB (Output Feedback)
  - CTR (Counter Mode)

- **Authenticated Encryption (AE/AEAD)**
  - CCM (Counter with CBC-MAC)
  - EAX (Encrypt-Authenticate-Translate)
  - GCM (Galois/Counter Mode)
  - OCB (Offset Codebook Mode)

- **Stream Cipher Compatibility**
  - XTS (XEX Tweakable Block Cipher with Ciphertext Stealing)

3.2 **Key generation**
**Submits (inclass): CLI text/binary output**
3.3 **Encryption**
**Submits (inclass): CLI text/binary input/output for 2 modes**
3.3 **Decryption**
**Submits (inclass): CLI text/binary input/output for 2 modes**
3.4 **Compile full keygen/E/D AES_(128, 192, 256)_* (2 modes) using multiple toolchains**:  
     - **g++/gcc**  
     - **clang/clang++**  
     - **msvc/cl.exe**  

4. **AES Command-Line Tool**
**Submits (inclass): CLI text/binary input/output for 2 modes**
   - Implement a simple CLI supporting:  
     - **K**: Key generation  
     - **E**: Encryption  
     - **D**: Decryption  

5. **Library Export**
   - Export AES functionality as a **DLL (Windows)** or **.so (Linux)** shared library.

6. **Interoperability**
   - Import and use the AES library in:  
     - **C#**  
     - **Python**  
     - **Java**  

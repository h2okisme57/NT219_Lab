

# Lab 3, 4 – RSA (Crypto++ & OpenSSL) – Task Summary

---

## **1. Key Format & Representation**

* Compare and demonstrate:

  * PEM vs DER
  * PKCS#1 vs PKCS#8
* Load/save RSA keys using:

  * Crypto++
  * OpenSSL
* Validate cross-library compatibility

---

## **2. RSA Key Generation (Library Module)**

* Implement using:

  * Crypto++
  * OpenSSL
* Build as:

  * `.dll`, `.lib` (Windows)
  * `.so`, `.a` (Linux)

### **Binary & API Validation (REQUIRED)**

* Verify exported symbols:

  * Windows: `dumpbin /exports` or Dependency Walker
  * Linux: `nm -D`, `objdump -T`
* Confirm:

  * Function names exported correctly
  * No name mangling issues (extern "C" if needed)
* Validate dynamic loading:

  * Load library at runtime
  * Resolve API symbols successfully

### API Requirements

* Key generation function
* Key export (PEM/DER)

### Functional Validation

* Key correctness
* Crypto++ ↔ OpenSSL compatibility

### Integration

* Import library into Python and call API

---

## **3. RSA Encryption (OAEP)**

* Implement RSA-OAEP (SHA-256)
* Build shared/static libraries

### **Binary & API Validation (REQUIRED)**

* Verify exported encryption API exists and callable
* Test dynamic linking (load + call)

### API Requirements

* Public key input
* Plaintext → Ciphertext

### Functional Validation

* Crypto++ encrypt ↔ OpenSSL decrypt
* OpenSSL encrypt ↔ Crypto++ decrypt

### Integration

* Python calls encryption API

---

## **4. RSA Decryption (OAEP)**

* Implement RSA-OAEP decryption
* Build shared/static libraries

### **Binary & API Validation (REQUIRED)**

* Verify exported decryption API
* Confirm runtime symbol resolution

### API Requirements

* Private key input
* Ciphertext → Plaintext

### Functional Validation

* Round-trip correctness
* Cross-library interoperability

### Integration

* Python calls decryption API

---

## **5. Full RSA-OAEP System**

* Combine:

  * KeyGen + Encrypt + Decrypt

### **System-Level Validation**

* End-to-end execution via shared library
* All APIs callable from external program

---

## **6. Cross-Language Integration**

* Use compiled libraries in:

  * Python
  * C#
  * Java

### **Interop Validation**

* Successful loading of `.dll` / `.so`
* Correct API invocation across languages
* Consistent results across environments

---

## **7. Validation & Testing**

* Functional:

  * Encrypt → Decrypt correctness
* Interoperability:

  * Crypto++ ↔ OpenSSL
* Binary:

  * Exported symbols verified
  * Dynamic linking successful
* Edge cases:

  * Invalid keys
  * Size limits
* Security:

  * Enforce OAEP only

---

## **8. Deliverables**

* Source code (Crypto++ & OpenSSL)
* Compiled libraries:

  * `.dll`, `.so`, `.a`, `.lib`
* Symbol verification evidence:

  * `dumpbin` / `nm` outputs
* Integration demos:

  * Python + (Java or C#)
* Test cases:

  * Cross-library validation
* Report:

  * Key formats
  * OAEP
  * API/export validation
  * Interoperability results

---

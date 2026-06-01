# RSA Private Key Analysis (PKCS#8 → PKCS#1)

## Input
ASN.1
hexdump -X private.der
DER-encoded RSA Private Key (hex dump)
30 --> 00 1 10000
          1: contructed
             10000 =16 --> SEQUENCE (of elements)
             https://en.wikipedia.org/wiki/X.690
             *version
            82 = 80 + 02 = Long --> 2 bytes
                 06  fc = 1788 bytes = 14304 bit (n, e, p, q, dp, dq, qinv)
                         02 01 00
                         02--> integer
                            01 = 1 byte (short) 00
Sequnce
0000000  30  82  06  fc  Version
                         02  01  00  AlgorithmIdentifier 
                                     30  0d
                                     OBJECT IDENTIFIER
                                     06  09 
                                                     2a  86  48  86  f7
                                                         0d  01  01  01  
                                                           Nulltags  NULL
                                                         05         00
                                 OCTA 2 
                                 04  82  06  e6 
                                         06  e6 = 1766 bytes
                                                 30  82  06  e2 --> 1762
                                                                 02  01 version
0000020                                                              00
             02  82  01  81 (385)
n=
00  e5  c2  60  00  f4  5d  de  1e  48  84
01  be  0f  f4  16  b0  52  fb  69  2b  21  ee  f3  8b  cf  22
ae  ce  a0  7e  77  0d  ef  e8  d3  c5  b3  80  a7  95  d1  08
eb  19  13  1a  60  22  34  38  70  99  eb  57  7b  db  7e  6a
7c  3b  e6  23  4e  7c  8c  c6  39  a6  8c  e6  13  95  ca  30
5d  fa  b2  3a  a6  94  e3  c7  f3  c8  67  17  3b  38  2f  9e
0b  27  9c  a9  50  bc  07  34  b4  27  bf  fd  f1  f9  e8  a5
cd  60  a8  d5  50  2b  cf  ea  9a  c9  a1  7e  20  cd  a1  b4
2b  7d  ac  85  26  77  21  e1  34  51  32  1f  55  22  32  20
21  46  13  e6  55  24  a8  cd  5e  ea  31  62  66  a6  f2  32
3d  b0  0d  38  2c  8b  95  98  42  ca  eb  1f  20  c3  ce  36
e1  7a  13  3c  b8  7e  db  92  17  96  84  e3  e3  d7  94  a6
22  f9  9a  99  e8  b0  da  0a  09  96  20  f0  1c  58  dd  bf
83  b3  7c  d9  96  6a  7f  2a  49  33  ce  e0  6e  e9  82  1d
c9  dd  62  0a  a1  61  be  29  8d  e3  a0  61  25  5e  f1  30
7a  47  26  37  fb  2c  bc  a7  d5  ae  25  5c  6e  1e  d7  e5
43  2a  54  37  ef  2f  5f  81  f4  4f  9f  2b  04  f9  ee  77
22  84  cd  cf  54  f0  14  11  d9  f1  ff  4d  c6  51  12  18
29  dc  4b  f6  40  02  06  5e  b3  98  99  00  2b  ff  0b  76
ac  de  9b  06  e7  c5  f9  1e  5d  dd  64  4e  4e  53  81  21
90  91  73  25  a2  95  97  00  48  28  c4  bb  62  62  17  91
ac  6b  e8  75  a7  18  f5  72  21  90  b1  cb  a6  ef  5e  b1
87  53  22  47  95  32  9c  f5  dd  17  d6  90  4b  b9  12  b3
04  35  d5  ae  1e  1a  88  13  22  ee  a9  2b  8e  d0  f1  d0
79  65  8b  45  43  33  
                                 02  03  01  00  01  02  82  01  80  0d

00001b0  b0  ac  49  c2  45  c9  93  62  5c  c3  41  d0  ef  89  5e  8e
00001c0  43  3e  bb  fc  34  a1  bc  65  e6  3a  26  43  b7  e5  5e  26
00001d0  3a  68  4b  f2  6b  2b  11  29  38  6f  d1  b9  aa  ab  a9  be
00001e0  14  d2  d8  c9  06  18  72  36  b1  1f  9f  ee  11  92  7e  a7
00001f0  60  b4  54  b1  36  90  5a  2f  86  fc  42  90  d6  1f  d0  e5
0000200  55  a7  b7  fc  34  8d  29  c6  e4  92  e3  94  59  1e  5f  65
0000210  ca  85  25  8d  32  13  76  01  9f  c7  82  07  ed  55  ee  96
0000220  5f  f3  43  2a  65  3a  8d  26  22  77  28  f0  db  aa  34  15
0000230  07  b7  37  53  56  3c  9b  62  03  3a  18  53  dd  38  9b  8b
0000240  97  59  1d  79  3d  d4  c2  03  d2  6c  8c  8d  ed  17  f2  65
0000250  42  82  50  56  fc  2e  d6  9b  f5  f7  2f  6f  f0  01  4a  45
0000260  c9  09  b0  c5  50  52  e6  28  8c  51  af  2f  c0  15  f6  3e
0000270  cf  a8  ca  b6  a3  37  a7  c2  e8  61  f2  22  fc  3b  9d  e4
0000280  cf  d1  73  76  38  02  d2  22  c6  ec  62  27  03  5e  d5  9d
0000290  25  ce  df  c7  ca  af  23  26  f7  68  e4  2d  82  27  95  30
00002a0  4f  07  f1  be  63  63  55  a1  7c  ee  88  63  9b  c6  cc  1c
00002b0  54  c1  a5  60  49  36  96  75  b4  cf  cd  19  08  3e  55  04
00002c0  a3  d6  6f  ab  18  20  de  83  ed  a5  1a  4e  be  30  72  e0
00002d0  a4  25  05  ad  2c  69  68  04  9c  cd  31  06  4f  60  ae  eb
00002e0  11  fe  75  25  54  a3  1f  36  c8  a2  ef  eb  5d  eb  da  40
00002f0  e7  49  db  82  de  4c  8e  72  31  b0  18  57  69  13  4b  07
0000300  08  b6  ef  e2  90  8a  a9  75  c5  90  1e  4b  53  dc  38  71
0000310  f1  4b  1e  a7  24  c3  92  d0  d0  66  f7  ed  00  df  08  fc
0000320  d7  21  5c  53  09  0a  4f  44  c3  2d  c1  83  57  83  59  02
0000330  81  c1  00  f6  d0  cd  56  c4  89  e4  fe  7a  02  1e  fd  36
0000340  15  14  e4  38  fd  a1  7f  93  2e  79  81  78  00  55  40  10
0000350  f5  9b  4f  66  3b  f4  6c  06  87  47  6a  c9  58  42  10  84
0000360  3b  66  0e  99  25  aa  e7  35  5c  01  de  e8  3f  c3  1d  25
0000370  f4  6f  b1  36  af  3c  48  d2  a9  98  8f  06  2c  41  85  6d
0000380  85  73  58  4f  9f  9d  98  c8  dc  44  7a  0e  20  d8  af  dd
0000390  4e  48  a5  a0  e4  77  78  48  28  d0  e9  a3  d4  4b  92  95
00003a0  97  6a  b2  4b  0e  8c  90  96  4b  6c  ff  4b  98  15  68  55
00003b0  7c  9d  1d  0b  d8  31  fc  57  21  36  67  d9  68  78  4e  4a
00003c0  c0  e1  9c  e4  98  63  f1  08  da  cd  f5  8a  f7  58  e5  c0
00003d0  84  fb  4a  1a  9e  39  a1  c8  4d  88  86  70  18  77  c9  52
00003e0  ae  b1  5d  19  26  13  e5  9b  27  b8  52  1b  46  8d  23  2c
00003f0  78  ef  05  02  81  c1  00  ee  4f  17  82  db  41  ae  89  7c
0000400  f8  45  ee  87  61  ef  31  6a  50  b1  b7  45  3c  47  ff  a2
0000410  34  0f  e9  fe  0d  7e  a1  c8  87  00  5a  62  6c  c8  eb  b1
0000420  26  4e  a9  33  3d  37  37  b6  89  d2  17  e0  ea  37  9b  33
0000430  fc  4b  d8  db  63  87  5d  f6  6b  23  ec  b6  2d  74  0b  2c
0000440  c8  20  00  f5  de  04  1f  cc  c8  0b  79  b1  b4  2e  57  fa
0000450  b6  48  53  94  73  2e  29  84  ae  5f  ee  9c  5b  6a  43  c0
0000460  9b  60  d9  75  d6  df  53  cf  91  31  44  2a  43  9e  ed  f2
0000470  49  0e  8f  d2  de  c3  82  53  db  44  fe  8e  64  a6  42  0b
0000480  47  ab  2a  4d  0b  31  e8  bc  e3  93  7f  2d  24  29  f0  4a
0000490  f9  51  e7  28  52  76  7c  c9  d1  0b  c4  0d  1e  76  64  7f
00004a0  a5  c5  e5  55  c6  d8  b8  b8  ab  7d  13  63  04  bb  a9  93
00004b0  93  65  09  11  2d  4e  d7  02  81  c0  47  77  e4  cd  a8  31
00004c0  89  c6  8a  4b  cc  ef  63  56  ad  6a  fc  79  ac  e7  05  16
00004d0  63  06  b3  59  dd  55  a4  d3  89  ba  6f  0f  13  52  a8  7d
00004e0  49  97  c9  5f  ae  19  9c  40  9a  e7  c5  3e  dc  03  01  37
00004f0  78  2f  34  af  29  ef  69  cb  23  00  7c  a6  37  5d  9a  ea
0000500  93  0b  6f  2d  27  77  dc  63  d5  27  90  3e  d6  e2  a3  de
0000510  ec  51  2f  80  21  5e  a3  45  84  d1  b9  0a  0e  f2  1c  6a
0000520  fd  3b  7a  3e  01  f8  1b  2a  f2  31  58  7c  89  05  61  0f
0000530  cc  2b  0c  97  a8  33  42  f5  c7  84  de  a6  26  ab  3c  0b
0000540  98  f6  6f  44  c9  f9  59  ba  0a  5a  64  f3  1f  95  6f  0b
0000550  f4  b1  92  20  d7  74  07  d0  39  f7  96  47  94  c6  9c  fa
0000560  9e  7a  d7  40  ae  86  f4  53  33  76  92  ce  ac  da  42  98
0000570  38  ce  45  a9  a3  3a  b9  28  f7  85  02  81  c0  0c  c5  40
0000580  45  4a  ea  a2  27  cc  02  a1  fc  be  54  89  34  e4  b5  9e
0000590  50  6b  ed  67  0e  53  ea  e6  4f  6b  c5  dd  5b  5e  1b  9d
00005a0  f1  3a  05  0a  5f  57  06  ee  80  32  b6  bd  16  c7  39  6b
00005b0  80  cc  14  c1  16  18  1b  15  15  71  ec  4b  7c  c5  8f  c8
00005c0  45  0f  1e  30  71  c8  dc  90  9a  7c  92  81  36  13  0b  45
00005d0  52  28  2b  b7  b0  0f  47  65  68  d5  33  b6  ed  92  a6  a5
00005e0  8d  6b  e3  9a  36  37  44  1c  54  8a  f4  10  d3  b4  f3  da
00005f0  e8  04  3b  cb  70  84  e3  55  5c  6f  b8  70  51  b3  9c  b4
0000600  7d  cf  b3  a5  15  34  f5  8a  3e  a2  12  4f  82  61  5c  f0
0000610  b2  88  00  c0  1e  98  65  f3  f5  a7  3b  84  0d  fb  e2  af
0000620  f6  b9  9d  40  4a  f2  6c  37  c6  aa  6a  15  83  10  a2  5f
0000630  f9  81  fc  e6  f1  97  6e  f6  a3  1d  c0  87  d1  02  81  c0
0000640  0e  5b  a1  7d  75  20  64  3b  3d  42  e4  8e  e3  5a  35  17
0000650  14  6d  13  ad  2a  cb  92  80  88  94  91  83  37  f9  11  e1
0000660  1d  0a  37  42  95  bd  01  b3  4c  8a  30  0c  98  64  93  49
0000670  a2  30  6a  96  9e  c6  87  4a  e5  d6  7c  56  7a  bd  fe  d8
0000680  81  fd  5f  36  45  69  f4  ba  a9  28  da  c7  c0  0c  bd  39
0000690  20  ea  c4  d4  8e  85  13  c8  1d  38  46  07  dc  93  e7  89
00006a0  35  47  cb  c3  b7  0d  8c  cf  1b  73  c3  db  46  04  c9  0c
00006b0  8f  64  57  5b  a3  64  fe  54  7f  f1  67  34  3b  ca  e4  c5
00006c0  83  d8  8c  e2  74  f2  95  ed  53  ab  6a  c0  c1  cc  33  e0
00006d0  c9  05  bb  a8  46  c8  a9  ca  7d  ad  e4  40  a8  f6  e1  a3
00006e0  a2  0b  29  97  4c  b3  e0  5e  9a  28  14  3b  95  ac  01  6c
00006f0  f6  0e  df  0f  87  46  a2  75  52  1e  8e  0d  6b  66  a5  5e
---

# 1. PKCS#8 Structure

```
30 82 06 fc
30 = 
| Class | P/C | Tag Number |
| 00    | 1   | 10000      |
0x30 = UNIVERSAL + CONSTRUCTED + SEQUENCE

SEQUENCE (len = 0x06fc)
├── version
├── AlgorithmIdentifier
└── OCTET STRING (PrivateKey)
```

---

## Version

```
02 01 00
```

* INTEGER = `0`

---

## AlgorithmIdentifier

```
30 0d
   06 09 2a 86 48 86 f7 0d 01 01 01   (OID: rsaEncryption)
   05 00                               (NULL)
```

---

## PrivateKey (OCTET STRING)

```
04 82 06 e6
```

Contains: **RSAPrivateKey (PKCS#1)**

---

# 2. RSAPrivateKey Structure

```
SEQUENCE (len = 0x06e2)
├── version
├── n  (modulus) ~ 3072
├── e  (public exponent) ~ 17
├── d  (private exponent) ~ 3072 
├── p ~ 1536
├── q ~ 1536
├── dP ~ 1536
├── dQ ~ 1536
└── qInv ~ 1536
```

---

## Version

```
02 01 00
```

---

## Modulus (n)

```
02 82 01 81  (385 bytes)

00 e5 c2 60 00 f4 5d de 1e 48 84 01 be 0f f4 16
b0 52 fb 69 2b 21 ee f3 8b cf 22 ae ce a0 7e 77
0d ef e8 d3 c5 b3 80 a7 95 d1 08 eb 19 13 1a 60
22 34 38 70 99 eb 57 7b db 7e 6a 7c 3b e6 23 4e
7c 8c c6 39 a6 8c e6 13 95 ca 30 5d fa b2 3a a6
94 e3 c7 f3 c8 67 17 3b 38 2f 9e 0b 27 9c a9 50
bc 07 34 b4 27 bf fd f1 f9 e8 a5 cd 60 a8 d5 50
2b cf ea 9a c9 a1 7e 20 cd a1 b4 2b 7d ac 85 26
77 21 e1 34 51 32 1f 55 22 32 20 21 46 13 e6 55
24 a8 cd 5e ea 31 62 66 a6 f2 32 3d b0 0d 38 2c
8b 95 98 42 ca eb 1f 20 c3 ce 36 e1 7a 13 3c b8
7e db 92 17 96 84 e3 e3 d7 94 a6 22 f9 9a 99 e8
b0 da 0a 09 96 20 f0 1c 58 dd bf 83 b3 7c d9 96
6a 7f 2a 49 33 ce e0 6e e9 82 1d c9 dd 62 0a a1
61 be 29 8d e3 a0 61 25 5e f1 30 7a 47 26 37 fb
2c bc a7 d5 ae 25 5c 6e 1e d7 e5 43 2a 54 37 ef
2f 5f 81 f4 4f 9f 2b 04 f9 ee 77 22 84 cd cf 54
f0 14 11 d9 f1 ff 4d c6 51 12 18 29 dc 4b f6 40
02 06 5e b3 98 99 00 2b ff 0b 76 ac de 9b 06 e7
c5 f9 1e 5d dd 64 4e 4e 53 81 21 90 91 73 25 a2
95 97 00 48 28 c4 bb 62 62 17 91 ac 6b e8 75 a7
18 f5 72 21 90 b1 cb a6 ef 5e b1 87 53 22 47 95
32 9c f5 dd 17 d6 90 4b b9 12 b3 04 35 d5 ae 1e
1a 88 13 22 ee a9 2b 8e d0 f1 d0 79 65 8b 45 43 33
```

---

## Public Exponent (e)

```
02 03 01 00 01
```

Value:

```
65537
```

---

## Private Exponent (d)

```
02 82 01 80  (384 bytes)

0d b0 ac 49 c2 45 c9 93 62 5c c3 41 d0 ef 89 5e ...
```

---

## Prime 1 (p)

```
02 81 c1

f6 d0 cd 56 c4 89 e4 fe 7a 02 1e fd 36 ...
```

---

## Prime 2 (q)

```
02 81 c1

ee 4f 17 82 db 41 ae 89 7c f8 45 ee 87 ...
```

---

## Exponent1 (dP)

```
02 81 c0

47 77 e4 cd a8 31 89 c6 8a 4b cc ef 63 ...
```

---

## Exponent2 (dQ)

```
02 81 c0

0c c5 40 45 4a ea a2 27 cc 02 a1 fc be ...
```

---

## Coefficient (qInv)

```
02 81 c0

0e 5b a1 7d 75 20 64 3b 3d 42 e4 8e e3 ...
```

---

# 3. Summary

| Parameter | Length    | Description      |
| --------- | --------- | ---------------- |
| version   | 1 byte    | always 0         |
| n         | 385 bytes | modulus          |
| e         | 3 bytes   | 65537            |
| d         | 384 bytes | private exponent |
| p         | 193 bytes | prime1           |
| q         | 193 bytes | prime2           |
| dP        | 192 bytes | d mod (p−1)      |
| dQ        | 192 bytes | d mod (q−1)      |
| qInv      | 192 bytes | q⁻¹ mod p        |

---

# Notes

* Key size: **3072-bit RSA**
* Leading `00` in `n` ensures positive ASN.1 INTEGER
* Full CRT parameters present → optimized RSA operations

---

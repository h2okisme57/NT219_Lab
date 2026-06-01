import hashlib
secret = b"ABCDEFGH"
message_ext = b"user=guest" + b"\x80" + (b"\x00" * 44) + b"\x90" + b"&user=admin"
print(hashlib.sha256(secret + message_ext).hexdigest())
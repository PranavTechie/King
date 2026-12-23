#!/usr/bin/env python3
"""Generate a self-signed lab TLS certificate + key (OpenSSL or cryptography fallback)."""
import os
import subprocess
import sys

CERT = "lab_cert.pem"
KEY = "lab_key.pem"


def main():
    if os.path.exists(CERT) and os.path.exists(KEY):
        print(f"[+] {CERT} and {KEY} already exist — skipping")
        return 0

    try:
        subprocess.run(
            [
                "openssl", "req", "-x509", "-newkey", "rsa:2048",
                "-keyout", KEY, "-out", CERT,
                "-days", "365", "-nodes",
                "-subj", "/CN=lab-c2.local/O=Authorized Lab/C=XX",
            ],
            check=True,
            capture_output=True,
        )
        print(f"[+] Generated {CERT} + {KEY} via openssl")
        return 0
    except (FileNotFoundError, subprocess.CalledProcessError):
        pass

    try:
        from cryptography import x509
        from cryptography.x509.oid import NameOID
        from cryptography.hazmat.primitives import hashes, serialization
        from cryptography.hazmat.primitives.asymmetric import rsa
        import datetime

        key = rsa.generate_private_key(public_exponent=65537, key_size=2048)
        subject = issuer = x509.Name([
            x509.NameAttribute(NameOID.COMMON_NAME, "lab-c2.local"),
            x509.NameAttribute(NameOID.ORGANIZATION_NAME, "Authorized Lab"),
        ])
        cert = (
            x509.CertificateBuilder()
            .subject_name(subject)
            .issuer_name(issuer)
            .public_key(key.public_key())
            .serial_number(x509.random_serial_number())
            .not_valid_before(datetime.datetime.utcnow())
            .not_valid_after(datetime.datetime.utcnow() + datetime.timedelta(days=365))
            .sign(key, hashes.SHA256())
        )
        with open(KEY, "wb") as f:
            f.write(key.private_bytes(
                encoding=serialization.Encoding.PEM,
                format=serialization.PrivateFormat.TraditionalOpenSSL,
                encryption_algorithm=serialization.NoEncryption(),
            ))
        with open(CERT, "wb") as f:
            f.write(cert.public_bytes(serialization.Encoding.PEM))
        print(f"[+] Generated {CERT} + {KEY} via cryptography")
        return 0
    except ImportError:
        print("[!] Need openssl or: pip install cryptography")
        return 1


if __name__ == "__main__":
    sys.exit(main())

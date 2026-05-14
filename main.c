#include <stdio.h>
#include <string.h>
#include "qp_index.h"

int main() {
    printf("--- QP-INDEX Verification Suite ---\n");

    // TEST 1: Check Pi Accuracy (Hex digits of Pi: 24 3F 6A 88...)
    uint8_t b0 = qp_bellard_byte(0);
    printf("Pi Byte 0: Expected 0x24, Got 0x%02X\n", b0);

    // TEST 2: Encryption/Decryption Round-trip
    QP_Context dev;
    qp_init(&dev, 500, 101); // Secret Index 500k, Nonce 101
    
    uint8_t msg[] = "HELLO_SPACE";
    uint32_t msg_len = strlen((char*)msg);

    printf("Original: %s\n", msg);
    
    qp_process(&dev, msg, msg_len); // Encrypt
    printf("Encrypted: (hex noise generated)\n");
    
    qp_process(&dev, msg, msg_len); // Decrypt (Symmetric!)
    printf("Decrypted: %s\n", msg);

    return 0;
}
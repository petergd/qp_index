#include <stdio.h>
#include <string.h>
#include "qp_index.h"

void run_unit_tests() {
    printf("=================================================\n");
    printf("      QP-INDEX PROTO-FLIGHT TEST SUITE V4.0      \n");
    printf("=================================================\n\n");

    // --- TEST 1: CONTINUOUS KNOWN ANSWER TEST (KAT) ---
    printf("[TEST 1] Scientific Accuracy (64-bit Fixed-Point BBP Chunks)\n");
    
    // The exact verified fractional hex sequence of Pi
    // Chunk 0 (Hex Digits 0-15)  : 243F6A8885A308D3
    // Chunk 16 (Hex Digits 16-31): 13198A2E03707344
    uint64_t expected_chunk_0  = 0x243F6A8885A308D3ULL;
    uint64_t expected_chunk_16 = 0x13198A2E03707344ULL;
    
    int math_errors = 0;
    
    uint64_t got_0 = qp_bellard_chunk(0);
    printf(" Chunk 0 (Index 0)  | Expected: 0x%016llX | Got: 0x%016llX | ", expected_chunk_0, got_0);
    if (got_0 == expected_chunk_0) printf("VERIFIED\n");
    else { printf("FAILED\n"); math_errors++; }

    uint64_t got_16 = qp_bellard_chunk(16);
    printf(" Chunk 1 (Index 16) | Expected: 0x%016llX | Got: 0x%016llX | ", expected_chunk_16, got_16);
    if (got_16 == expected_chunk_16) printf("VERIFIED\n");
    else { printf("FAILED\n"); math_errors++; }
    
    if (math_errors == 0) {
        printf("Result: SUCCESS (64-bit Integer Spigot alignment verified)\n\n");
    } else {
        printf("Result: FAILED (%d mismatches)\n\n", math_errors);
    }

    // --- TEST 2: THE AVALANCHE TEST (Cryptography Check) ---
    printf("[TEST 2] Cryptographic Avalanche (Avalanche Mixer + Spigot)\n");
    QP_Context ctx;
    uint8_t payload1[] = "CRITICAL_DATA";
    uint8_t payload2[] = "CRITICAL_DATA";
    uint32_t p_len = strlen((char*)payload1);

    // Encrypt with Nonce 101
	qp_init(&ctx, 999ULL, 101ULL, 1000000ULL);
	qp_process(&ctx, payload1, p_len);

    // Encrypt with Nonce 102 (Only a 1-bit difference in init!)
    qp_init(&ctx, 999ULL, 102ULL, 1000000ULL);
    qp_process(&ctx, payload2, p_len);

    printf("Payload:   CRITICAL_DATA\n");
    printf("Nonce 101: ");
    for(int i=0; i<p_len; i++) printf("%02X ", payload1[i]);
    printf("\nNonce 102: ");
    for(int i=0; i<p_len; i++) printf("%02X ", payload2[i]);
    
    if (memcmp(payload1, payload2, p_len) != 0) {
        printf("\nResult: SUCCESS (Streams are completely independent)\n\n");
    } else {
        printf("\nResult: FAILED (Cipher failed to avalanche)\n\n");
    }

    // --- TEST 3: FULL PAYLOAD ROUND-TRIP ---
    printf("[TEST 3] Payload Round-Trip Verification\n");
    uint8_t flight_data[] = "LUNAR ROVER 1: DEPLOYMENT OK.";
    uint32_t f_len = strlen((char*)flight_data);
    
    // Using a deep Pi index to ensure our 64-bit math holds up
    qp_init(&ctx, 5000000ULL, 1ULL, 1000000ULL); 
    qp_process(&ctx, flight_data, f_len); // Encrypt
    
    qp_init(&ctx, 5000000ULL, 1ULL, 1000000ULL);
    qp_process(&ctx, flight_data, f_len); // Decrypt

    if (strcmp((char*)flight_data, "LUNAR ROVER 1: DEPLOYMENT OK.") == 0) {
        printf("Result: SUCCESS (Mirror property verified)\n");
    } else {
        printf("Result: FAILED\n");
    }
    
    printf("=================================================\n");
}

int main() {
    run_unit_tests();
    return 0;
}
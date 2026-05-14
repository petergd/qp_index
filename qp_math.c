#include "qp_index.h"

// Deterministic Integer Modular Exponentiation 
static uint64_t mod_exp(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t res = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) {
            res = (uint64_t)(((__uint128_t)res * base) % mod);
        }
        base = (uint64_t)(((__uint128_t)base * base) % mod);
        exp /= 2;
    }
    return res;
}

// Fixed-Point Integer BBP Summation returning FULL 128-bit precision
static __uint128_t bbp_sum(uint64_t n, uint64_t j) {
    __uint128_t sum_fraction = 0; 
    
    // Part 1: The finite modular sum
    for (uint64_t k = 0; k <= n; k++) {
        uint64_t d = 8 * k + j;
        uint64_t num = mod_exp(16, n - k, d);
        
        // Step 1: Get the top 64 bits of the fraction
        __uint128_t A = (__uint128_t)num << 64;
        uint64_t hi_frac = (uint64_t)(A / d);
        uint64_t rem = (uint64_t)(A % d);
        
        // Step 2: Shift the remainder to get the bottom 64 bits
        uint64_t lo_frac = (uint64_t)(((__uint128_t)rem << 64) / d);
        
        __uint128_t term = ((__uint128_t)hi_frac << 64) | lo_frac;
        sum_fraction += term; 
    }
    
    // Part 2: The infinite converging tail
    for (uint64_t k = n + 1; ; k++) {
        uint64_t d = 8 * k + j;
        int shift = 128 - 4 * (k - n); 
        if (shift < 0) break; 
        
        __uint128_t term = ((__uint128_t)1 << shift) / d;
        if (term == 0) break;
        sum_fraction += term;
    }
    
    // RETURN THE FULL 128-BIT FRACTION (Do not shift here!)
    return sum_fraction;
}

// Returns a full 64-bit (8-byte) chunk of Pi
uint64_t qp_bellard_chunk(uint64_t n) {
    // Collect the 128-bit precise fractions
    __uint128_t s1 = bbp_sum(n, 1);
    __uint128_t s4 = bbp_sum(n, 4);
    __uint128_t s5 = bbp_sum(n, 5);
    __uint128_t s6 = bbp_sum(n, 6);
    
    // Pi = 4*S1 - 2*S4 - S5 - S6
    // Perform the linear combination in 128-bit space so the error doesn't multiply
    __uint128_t pi_128 = (4 * s1) - (2 * s4) - s5 - s6;
    
    // NOW discard the 64 bits of noise/truncation error
    return (uint64_t)(pi_128 >> 64);
}
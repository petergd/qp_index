#include "qp_index.h"

// High-grade integer mixer
static uint64_t avalanche_mix(uint64_t z) {
    z ^= (z >> 33);
    z *= 0xff51afd7ed558ccdULL;
    z ^= (z >> 33);
    z *= 0xc4ceb9fe1a85ec53ULL;
    z ^= (z >> 33);
    return z;
}

void qp_init(QP_Context *ctx, uint64_t secret_idx, uint64_t start_nonce, uint64_t depth_cap) {
    ctx->factory_index = secret_idx;
    ctx->nonce = start_nonce;
    uint64_t raw_mix = avalanche_mix(secret_idx ^ start_nonce);
    ctx->stream_start = raw_mix % depth_cap;
    
    // 1. SETUP THE KDF ANCHOR ONCE
    uint64_t pi_anchor = qp_bellard_chunk(ctx->stream_start);
    ctx->running_state = avalanche_mix(pi_anchor ^ ctx->factory_index ^ ctx->nonce);
    
    // 2. INITIALIZE THE CONTINUOUS STREAM
    ctx->block_counter = 0;
    ctx->key_avail = 0; // No bytes generated yet
}

void qp_process(QP_Context *ctx, uint8_t *data, uint32_t len) {
    for (uint32_t i = 0; i < len; i++) {
        // If we run out of keystream bytes, generate the next 8-byte block
        if (ctx->key_avail == 0) {
            ctx->running_state = avalanche_mix(ctx->running_state ^ ctx->block_counter);
            
            // Copy the 64-bit state into our 8-byte buffer
            uint8_t *state_bytes = (uint8_t*)&ctx->running_state;
            for(int b = 0; b < 8; b++) {
                ctx->key_buffer[b] = state_bytes[b];
            }
            
            ctx->key_avail = 8;
            ctx->block_counter++;
        }
        
        // XOR the data with the oldest available keystream byte
        data[i] ^= ctx->key_buffer[8 - ctx->key_avail];
        ctx->key_avail--; // Decrement available bytes
    }
}
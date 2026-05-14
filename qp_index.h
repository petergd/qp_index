#ifndef QP_INDEX_H
#define QP_INDEX_H

#include <stdint.h>

typedef struct {
    uint64_t factory_index;
    uint64_t nonce;
    uint64_t stream_start;
    
    // --- NEW STREAMING STATE ---
    uint64_t running_state; // The current KDF state
    uint64_t block_counter; // How many 8-byte blocks we've generated
    uint8_t  key_buffer[8]; // Holds leftover keystream bytes between calls
    uint32_t key_avail;     // How many bytes are left in the buffer (0 to 8)
} QP_Context;

void qp_init(QP_Context *ctx, uint64_t secret_idx, uint64_t start_nonce, uint64_t depth_cap);
void qp_process(QP_Context *ctx, uint8_t *data, uint32_t len);
uint64_t qp_bellard_chunk(uint64_t n);

#endif
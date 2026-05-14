import QPIndex from './qp_index.js'

export class QPCipher {
	constructor(secret_idx, nonce, depth_cap) {
        // UPDATED: Allocate 56 bytes for the new continuous state struct
        this.ctxPtr = QPIndex._malloc(56);
        QPIndex._qp_init(this.ctxPtr, secret_idx, nonce, depth_cap);
    }
	process(jsDataArray) {
        const len = jsDataArray.length;
        const dataPtr = QPIndex._malloc(len);
        QPIndex.HEAPU8.set(jsDataArray, dataPtr);
        
        QPIndex._qp_process(this.ctxPtr, dataPtr, len);
        
        const resultView = new Uint8Array(QPIndex.HEAPU8.buffer, dataPtr, len);
        const result = new Uint8Array(resultView);
        QPIndex._free(dataPtr);
        return result;
    }
    destroy() {
        if (this.ctxPtr) { QPIndex._free(this.ctxPtr); this.ctxPtr = null; }
    }
}

// --- NEW FILE STREAMING FUNCTION ---
export async function processFile(file, secret, nonce) {
    const BROWSER_SAFE_CAP = 2000n;
    const cipher = new QPCipher(secret, nonce, BROWSER_SAFE_CAP);
    
    const CHUNK_SIZE = 1024 * 1024; // Process in 1MB chunks to save memory
    const totalChunks = Math.ceil(file.size / CHUNK_SIZE);
    
    let processedChunks = []; // Store the encrypted/decrypted chunks
    
    for (let i = 0; i < totalChunks; i++) {
        // Read the file chunk
        const start = i * CHUNK_SIZE;
        const end = Math.min(start + CHUNK_SIZE, file.size);
        const chunkBlob = file.slice(start, end);
        
        // Convert Blob to ArrayBuffer to Uint8Array
        const arrayBuffer = await chunkBlob.arrayBuffer();
        const uint8Chunk = new Uint8Array(arrayBuffer);
        
        // Process through the WASM cipher 
        // (Because of our C refactor, the cipher seamlessly remembers its state!)
        const processedChunk = cipher.process(uint8Chunk);
        processedChunks.push(processedChunk);
        
        console.log(`Processed chunk ${i + 1} of ${totalChunks}...`);
    }
    
    cipher.destroy(); // Free WASM memory
    
    // Assemble the chunks into a new file and trigger download
    const finalBlob = new Blob(processedChunks, { type: "application/octet-stream" });
    const downloadUrl = URL.createObjectURL(finalBlob);
    
    const a = document.createElement("a");
    a.href = downloadUrl;
    // Simple toggle: if it ends in .qp, remove it (decrypt). Otherwise, add it (encrypt).
    a.download = file.name.endsWith(".qp") ? file.name.replace(".qp", "") : file.name + ".qp";
    document.body.appendChild(a);
    a.click();
    
    // Cleanup
    document.body.removeChild(a);
    URL.revokeObjectURL(downloadUrl);
}
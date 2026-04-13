#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 8

// Kunci dan IV
unsigned char key[BLOCK_SIZE]; 
unsigned char initial_iv[BLOCK_SIZE] = {0x1A, 0x2B, 0x3C, 0x4D, 0x5E, 0x6F, 0x7A, 0x8B};

// --- 5 FUNGSI KRIPTOGRAFI DASAR ---
void func1_xor(unsigned char* block, unsigned char* k) {
    for(int i = 0; i < BLOCK_SIZE; i++) block[i] ^= k[i];
}
void func2_not(unsigned char* block) {
    for(int i = 0; i < BLOCK_SIZE; i++) block[i] = ~block[i];
}
void func3_shift_left(unsigned char* block) {
    for(int i = 0; i < BLOCK_SIZE; i++) block[i] = (block[i] << 1) | (block[i] >> 7);
}
void func3_shift_right(unsigned char* block) {
    for(int i = 0; i < BLOCK_SIZE; i++) block[i] = (block[i] >> 1) | (block[i] << 7);
}
void func4_add(unsigned char* block, unsigned char* k) {
    for(int i = 0; i < BLOCK_SIZE; i++) block[i] = (block[i] + k[i]) & 0xFF;
}
void func4_sub(unsigned char* block, unsigned char* k) {
    for(int i = 0; i < BLOCK_SIZE; i++) block[i] = (block[i] - k[i]) & 0xFF;
}
void func5_reverse(unsigned char* block) {
    for(int i = 0; i < BLOCK_SIZE / 2; i++) {
        unsigned char temp = block[i];
        block[i] = block[BLOCK_SIZE - 1 - i];
        block[BLOCK_SIZE - 1 - i] = temp;
    }
}

// --- PROSES 1 BLOK ---
void encrypt_block(unsigned char* block) {
    func1_xor(block, key);
    func2_not(block);
    func3_shift_left(block);
    func4_add(block, key);
    func5_reverse(block);
}

void decrypt_block(unsigned char* block) {
    func5_reverse(block);
    func4_sub(block, key);
    func3_shift_right(block);
    func2_not(block);
    func1_xor(block, key);
}

// --- FILE I/O & MODE CBC ---
void process_file(const char* mode, const char* in_file, const char* out_file) {
    FILE *fin = fopen(in_file, "rb");
    FILE *fout = fopen(out_file, "wb");

    if (!fin || !fout) {
        printf("Error: Gagal membuka file!\n");
        if (fin) fclose(fin);
        if (fout) fclose(fout);
        return;
    }

    unsigned char iv[BLOCK_SIZE];
    memcpy(iv, initial_iv, BLOCK_SIZE);
    unsigned char buffer[BLOCK_SIZE];

    if (strcmp(mode, "enc") == 0) {
        int bytes_read;
        while (1) {
            bytes_read = fread(buffer, 1, BLOCK_SIZE, fin);
            if (bytes_read < BLOCK_SIZE) {
                unsigned char pad_val = BLOCK_SIZE - bytes_read;
                for (int i = bytes_read; i < BLOCK_SIZE; i++) buffer[i] = pad_val;
                for (int i = 0; i < BLOCK_SIZE; i++) buffer[i] ^= iv[i];
                encrypt_block(buffer);
                fwrite(buffer, 1, BLOCK_SIZE, fout);
                break;
            } else {
                for (int i = 0; i < BLOCK_SIZE; i++) buffer[i] ^= iv[i];
                encrypt_block(buffer);
                memcpy(iv, buffer, BLOCK_SIZE); 
                fwrite(buffer, 1, BLOCK_SIZE, fout);
            }
        }
    } 
    else if (strcmp(mode, "dec") == 0) {
        unsigned char current_block[BLOCK_SIZE], next_block[BLOCK_SIZE];
        int read_len = fread(current_block, 1, BLOCK_SIZE, fin);
        if (read_len == 0) { fclose(fin); fclose(fout); return; }

        while (1) {
            int next_read_len = fread(next_block, 1, BLOCK_SIZE, fin);
            unsigned char temp_cipher[BLOCK_SIZE];
            memcpy(temp_cipher, current_block, BLOCK_SIZE);
            
            decrypt_block(current_block);
            for (int i = 0; i < BLOCK_SIZE; i++) current_block[i] ^= iv[i]; 
            memcpy(iv, temp_cipher, BLOCK_SIZE); 
            
            if (next_read_len == 0) {
                int pad_val = current_block[BLOCK_SIZE - 1];
                if(pad_val > 0 && pad_val <= BLOCK_SIZE) {
                    fwrite(current_block, 1, BLOCK_SIZE - pad_val, fout);
                } else {
                    fwrite(current_block, 1, BLOCK_SIZE, fout);
                }
                break;
            } else {
                fwrite(current_block, 1, BLOCK_SIZE, fout);
                memcpy(current_block, next_block, BLOCK_SIZE);
            }
        }
    }
    fclose(fin);
    fclose(fout);
}

int main(int argc, char *argv[]) {
    if (argc != 5) return 1;

    char *password = argv[4];
    int pass_len = strlen(password);
    for(int i = 0; i < BLOCK_SIZE; i++) {
        key[i] = (i < pass_len) ? password[i] : (i + 10);
    }

    process_file(argv[1], argv[2], argv[3]);
    return 0;
}

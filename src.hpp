#ifndef ALLOCATOR_HPP
#define ALLOCATOR_HPP

#include <vector>
#include <cstddef>

// Forward declarations
int* getNewBlock(int n);
void freeBlock(const int* block, int n);

class Allocator {
private:
    struct Block {
        int* base;           // Base address of the block
        int blockCount;      // Number of 4096-byte blocks
        int capacity;        // Total capacity in ints
        int used;            // Current watermark (highest allocated position + 1)

        Block(int* b, int bc) : base(b), blockCount(bc),
                                capacity(bc * 4096 / sizeof(int)), used(0) {}
    };

    std::vector<Block*> blocks;

public:
    Allocator() {
        // Constructor - no pre-allocation
    }

    ~Allocator() {
        // Free all blocks
        for (Block* block : blocks) {
            freeBlock(block->base, block->blockCount);
            delete block;
        }
    }

    int* allocate(int n) {
        if (n <= 0) return nullptr;

        // Try to use space from existing blocks
        for (Block* block : blocks) {
            if (block->capacity - block->used >= n) {
                int* ptr = block->base + block->used;
                block->used += n;
                return ptr;
            }
        }

        // Need to allocate a new block
        int intsNeeded = n;
        int bytesNeeded = intsNeeded * sizeof(int);
        int blocksNeeded = (bytesNeeded + 4095) / 4096;  // Round up

        int* base = getNewBlock(blocksNeeded);
        Block* block = new Block(base, blocksNeeded);
        blocks.push_back(block);

        int* ptr = base;
        block->used = n;

        return ptr;
    }

    void deallocate(int* pointer, int n) {
        if (pointer == nullptr || n <= 0) return;

        // Find which block this pointer belongs to
        Block* targetBlock = nullptr;
        int offset = -1;

        for (Block* block : blocks) {
            int ptrOffset = pointer - block->base;
            if (ptrOffset >= 0 && ptrOffset < block->capacity) {
                targetBlock = block;
                offset = ptrOffset;
                break;
            }
        }

        if (targetBlock == nullptr) return;

        // If deallocating from the end of the block (the last allocation)
        if (offset + n == targetBlock->used) {
            targetBlock->used = offset;
        }
        // For deallocations in the middle, we don't reclaim space
        // (simple implementation)
    }
};

#endif // ALLOCATOR_HPP

#include "src.hpp"
#include <iostream>

int usedBlocks = 0;

int* getNewBlock(int n) {
    if (n <= 0) return nullptr;
    usedBlocks += n;
    std::cout << "getNewBlock(" << n << ") called" << std::endl;
    return new int[n * 4096 / sizeof(int)];
}

void freeBlock(const int* block, int n) {
    if (block == nullptr || n <= 0) return;
    std::cout << "freeBlock(" << n << ") called" << std::endl;
    delete[] block;
}

void test_multiple_small_allocations() {
    std::cout << "\n=== Test: Multiple small allocations ===" << std::endl;
    usedBlocks = 0;
    Allocator allocator;

    // Should all fit in one block (1024 ints)
    int* ptrs[10];
    for (int i = 0; i < 10; ++i) {
        ptrs[i] = allocator.allocate(50);
        for (int j = 0; j < 50; ++j) {
            ptrs[i][j] = i * 100 + j;
        }
    }

    // Verify data
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 50; ++j) {
            if (ptrs[i][j] != i * 100 + j) {
                std::cout << "FAILED: Data corruption" << std::endl;
                return;
            }
        }
    }

    if (usedBlocks == 1) {
        std::cout << "PASSED" << std::endl;
    } else {
        std::cout << "FAILED: Used " << usedBlocks << " blocks, expected 1" << std::endl;
    }
}

void test_large_allocation() {
    std::cout << "\n=== Test: Large allocation (> 4096 bytes) ===" << std::endl;
    usedBlocks = 0;
    Allocator allocator;

    // Allocate 5000 ints (20000 bytes = 5 blocks)
    int* ptr = allocator.allocate(5000);
    for (int i = 0; i < 5000; ++i) {
        ptr[i] = i;
    }

    for (int i = 0; i < 5000; ++i) {
        if (ptr[i] != i) {
            std::cout << "FAILED: Data corruption" << std::endl;
            return;
        }
    }

    if (usedBlocks == 5) {
        std::cout << "PASSED" << std::endl;
    } else {
        std::cout << "FAILED: Used " << usedBlocks << " blocks, expected 5" << std::endl;
    }
}

void test_reuse_after_deallocate() {
    std::cout << "\n=== Test: Reuse after deallocate ===" << std::endl;
    usedBlocks = 0;
    Allocator allocator;

    int* a = allocator.allocate(100);
    int* b = allocator.allocate(200);

    // Deallocate b (last allocation)
    allocator.deallocate(b, 200);

    // Allocate again - should reuse space
    int* c = allocator.allocate(150);

    // Set data
    for (int i = 0; i < 100; ++i) a[i] = i;
    for (int i = 0; i < 150; ++i) c[i] = i + 1000;

    // Verify
    for (int i = 0; i < 100; ++i) {
        if (a[i] != i) {
            std::cout << "FAILED: Data corruption in a" << std::endl;
            return;
        }
    }
    for (int i = 0; i < 150; ++i) {
        if (c[i] != i + 1000) {
            std::cout << "FAILED: Data corruption in c" << std::endl;
            return;
        }
    }

    if (usedBlocks == 1) {
        std::cout << "PASSED" << std::endl;
    } else {
        std::cout << "FAILED: Used " << usedBlocks << " blocks, expected 1" << std::endl;
    }
}

int main() {
    test_multiple_small_allocations();
    test_large_allocation();
    test_reuse_after_deallocate();

    std::cout << "\n=== All tests completed ===" << std::endl;
    return 0;
}

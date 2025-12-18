#include "../include/fixed_block_memory_resource.h"
#include <cstdlib>
#include <iostream>
#include <algorithm>

fixed_block_memory_resource::fixed_block_memory_resource(std::size_t total_size) : total_size_(total_size){
    
    buffer_ = std::aligned_alloc(alignof(std::max_align_t), total_size);
    if (!buffer_) {
        throw std::bad_alloc();
    }
    
    free_blocks_.emplace_back(buffer_, total_size);
    
    std::cout << "Memory resource created with " << total_size << " bytes\n";
}

fixed_block_memory_resource::~fixed_block_memory_resource(){
    if (!allocated_blocks_.empty()) {
        for (const auto& [ptr, size] : allocated_blocks_) {
            std::cout << "Warning: Block at " << ptr << " of size " << size 
                      << " not deallocated\n";
        }
    }
    std::free(buffer_);
    std::cout << "Memory resource destroyed\n";
}

void* fixed_block_memory_resource::do_allocate(std::size_t bytes, std::size_t alignment) {
    for (auto it = free_blocks_.begin(); it != free_blocks_.end(); ++it){
        void* block_ptr = it->ptr;
        std::size_t block_size = it->size;
        std::uintptr_t block_addr = reinterpret_cast<std::uintptr_t>(block_ptr);
        std::uintptr_t aligned_addr = block_addr;
        
        if (aligned_addr % alignment != 0) {
            aligned_addr += alignment - (aligned_addr % alignment);
        }
        
        std::size_t alignment_padding = aligned_addr - block_addr;
        std::size_t required_size = alignment_padding + bytes;
        
        if (required_size <= block_size) {
            void* aligned_ptr = reinterpret_cast<void*>(aligned_addr);
            free_blocks_.erase(it);
        
            if (alignment_padding > 0) {
                free_blocks_.emplace_back(block_ptr, alignment_padding);
            }
            
            if (block_size > required_size) {
                void* remaining_ptr = static_cast<char*>(aligned_ptr) + bytes;
                std::size_t remaining_size = block_size - required_size;
                free_blocks_.emplace_back(remaining_ptr, remaining_size);
            }
            allocated_blocks_[aligned_ptr] = bytes;
            
            std::cout << "Allocated " << bytes << " bytes at " << aligned_ptr 
                      << " (alignment: " << alignment << ")\n";
            
            return aligned_ptr;
        }
    }
    
    throw std::bad_alloc();
}

void fixed_block_memory_resource::do_deallocate(void* ptr, std::size_t bytes, std::size_t){
    if (!ptr) return;
    
    auto it = allocated_blocks_.find(ptr);
    if (it != allocated_blocks_.end()){
        if (it->second != bytes) {
            std::cout << "Warning: deallocating with size " << bytes 
                      << " but allocated size was " << it->second << "\n";
        }
        
        std::cout << "Deallocated " << it->second << " bytes at " << ptr << "\n";
        free_blocks_.emplace_back(ptr, bytes);
        allocated_blocks_.erase(it);
        
        merge_free_blocks();
    } else {
        throw std::logic_error("Trying to deallocate non-allocated memory");
    }
}

bool fixed_block_memory_resource::do_is_equal(const std::pmr::memory_resource& other) const noexcept{
    return this == &other;
}

void fixed_block_memory_resource::merge_free_blocks(){
    if (free_blocks_.size() < 2) return;
    
    free_blocks_.sort([](const MemoryBlock& a, const MemoryBlock& b) {
        return a.ptr < b.ptr;
    });
    
    auto current = free_blocks_.begin();
    while (current != free_blocks_.end()){
        auto next = std::next(current);
        if (next != free_blocks_.end()) {
            void* current_end = static_cast<char*>(current->ptr) + current->size;
            if (current_end == next->ptr) {
                current->size += next->size;
                free_blocks_.erase(next);
            } else {
                ++current;
            }
        } else {
            ++current;
        }
    }
}
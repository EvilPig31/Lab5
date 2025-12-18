#ifndef FIXED_BLOCK_MEMORY_RESOURCE_H
#define FIXED_BLOCK_MEMORY_RESOURCE_H

#include <memory_resource>
#include <map>
#include <list>
#include <cstddef>
#include <stdexcept>
#include <iostream>

class fixed_block_memory_resource : public std::pmr::memory_resource {
private:
    struct MemoryBlock {
        void* ptr;
        std::size_t size;
        
        MemoryBlock(void* p = nullptr, std::size_t s = 0) : ptr(p), size(s) {}
    };
    
    void* buffer_;
    std::size_t total_size_;
    std::map<void*, std::size_t> allocated_blocks_;
    std::list<MemoryBlock> free_blocks_;
    
public:
    explicit fixed_block_memory_resource(std::size_t total_size);
    ~fixed_block_memory_resource() override;
    
    fixed_block_memory_resource(const fixed_block_memory_resource&) = delete;
    fixed_block_memory_resource& operator=(const fixed_block_memory_resource&) = delete;
    
protected:
    void* do_allocate(std::size_t bytes, std::size_t alignment) override;
    void do_deallocate(void* ptr, std::size_t bytes, std::size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;
    
private:
    void merge_free_blocks();
};

#endif
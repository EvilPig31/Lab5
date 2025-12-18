#ifndef FIXED_BLOCK_MEMORY_RESOURCE_H
#define FIXED_BLOCK_MEMORY_RESOURCE_H

#include <memory_resource>
#include <map>
#include <cstdlib>
#include <stdexcept>
#include <iostream>
#include <memory>

class fixed_block_memory_resource : public std::pmr::memory_resource {
    std::byte* buffer_;
    std::size_t total_size_;
    std::size_t offset_;
    std::map<void*, std::size_t> allocated_blocks_;
    
public:
    explicit fixed_block_memory_resource(std::size_t total_size);
    ~fixed_block_memory_resource() override;
    
    fixed_block_memory_resource(const fixed_block_memory_resource&) = delete;
    fixed_block_memory_resource& operator=(const fixed_block_memory_resource&) = delete;
    
protected:
    void* do_allocate(std::size_t bytes, std::size_t alignment) override;
    void do_deallocate(void* ptr, std::size_t bytes, std::size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;
};

#endif // FIXED_BLOCK_MEMORY_RESOURCE_H

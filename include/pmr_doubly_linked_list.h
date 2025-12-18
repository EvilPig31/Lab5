#ifndef PMR_DOUBLY_LINKED_LIST_H
#define PMR_DOUBLY_LINKED_LIST_H

#include "fixed_block_memory_resource.h"
#include <memory_resource>
#include <iterator>
#include <memory>

template<typename T>
class pmr_doubly_linked_list{
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        
        template<typename... Args>
        Node(Args&&... args) 
            : data(std::forward<Args>(args)...), prev(nullptr), next(nullptr) {}
    };
    
    Node* head_;
    Node* tail_;
    std::size_t size_;
    std::pmr::polymorphic_allocator<Node> alloc_;
    
public:
    using value_type = T;
    
    class iterator{
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
        
        iterator(Node* node = nullptr) : current_(node) {}
        
        reference operator*() const { return current_->data; }
        pointer operator->() const { return &current_->data; }
        
        iterator& operator++() {
            current_ = current_->next;
            return *this;
        }
        
        iterator operator++(int){
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        
        bool operator==(const iterator& other) const { return current_ == other.current_; }
        bool operator!=(const iterator& other) const { return current_ != other.current_; }
        
    private:
        Node* current_;
    };
    
    pmr_doubly_linked_list(std::pmr::memory_resource* mr = nullptr) 
        : head_(nullptr), tail_(nullptr), size_(0), alloc_(mr) {}
    
    ~pmr_doubly_linked_list(){ 
        Node* current = head_;
        while (current) {
            Node* next = current->next;
            std::allocator_traits<decltype(alloc_)>::destroy(alloc_, current);
            alloc_.deallocate(current, 1);
            current = next;
        }
    }
    
    void push_back(const T& value){
        Node* new_node = alloc_.allocate(1);
        try {
            std::allocator_traits<decltype(alloc_)>::construct(alloc_, new_node, value);
        } catch (...) {
            alloc_.deallocate(new_node, 1);
            throw;
        }
        
        new_node->prev = tail_;
        new_node->next = nullptr;
        
        if (tail_) {
            tail_->next = new_node;
        } else {
            head_ = new_node;
        }
        tail_ = new_node;
        size_++;
    }
    
    void push_front(const T& value){
        Node* new_node = alloc_.allocate(1);
        try {
            std::allocator_traits<decltype(alloc_)>::construct(alloc_, new_node, value);
        } catch (...) {
            alloc_.deallocate(new_node, 1);
            throw;
        }
        
        new_node->prev = nullptr;
        new_node->next = head_;
        
        if (head_) {
            head_->prev = new_node;
        } else {
            tail_ = new_node;
        }
        head_ = new_node;
        size_++;
    }
    
    void pop_back(){
        if (!tail_) return;
        
        Node* to_delete = tail_;
        tail_ = tail_->prev;
        
        if (tail_){
            tail_->next = nullptr;
        } else{
            head_ = nullptr;
        }
        
        std::allocator_traits<decltype(alloc_)>::destroy(alloc_, to_delete);
        alloc_.deallocate(to_delete, 1);
        size_--;
    }
    
    void pop_front(){
        if (!head_) return;
        
        Node* to_delete = head_;
        head_ = head_->next;
        
        if (head_) {
            head_->prev = nullptr;
        } else {
            tail_ = nullptr;
        }
        
        std::allocator_traits<decltype(alloc_)>::destroy(alloc_, to_delete);
        alloc_.deallocate(to_delete, 1);
        size_--;
    }
    
    void clear(){
        while (head_) {
            pop_front();
        }
    }
    
    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    
    iterator begin() { return iterator(head_); }
    iterator end() { return iterator(nullptr); }
    
    T& front() { 
        if (!head_) throw std::out_of_range("List is empty");
        return head_->data; 
    }
    
    const T& front() const { 
        if (!head_) throw std::out_of_range("List is empty");
        return head_->data; 
    }
    
    T& back() { 
        if (!tail_) throw std::out_of_range("List is empty");
        return tail_->data; 
    }
    
    const T& back() const { 
        if (!tail_) throw std::out_of_range("List is empty");
        return tail_->data; 
    }
};

#endif
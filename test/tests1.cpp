#include <gtest/gtest.h>
#include "../include/pmr_doubly_linked_list.h"
#include <string>
#include <vector>
#include <algorithm>


TEST(FixedBlockMemoryResourceTest, BasicAllocationDeallocation){
    fixed_block_memory_resource mr(1024);
    
    void* ptr1 = mr.allocate(64, 8);
    ASSERT_NE(ptr1, nullptr);
    
    void* ptr2 = mr.allocate(128, 16);
    ASSERT_NE(ptr2, nullptr);

    EXPECT_NO_THROW(mr.deallocate(ptr1, 64, 8));
    EXPECT_NO_THROW(mr.deallocate(ptr2, 128, 16));
}

TEST(FixedBlockMemoryResourceTest, MemoryReuse){
    fixed_block_memory_resource mr(512);
    
    void* pointers[10];
    for (int i = 0; i < 10; ++i) {
        pointers[i] = mr.allocate(32, 8);
        ASSERT_NE(pointers[i], nullptr);
    }
    
    for (int i = 0; i < 10; ++i) {
        EXPECT_NO_THROW(mr.deallocate(pointers[i], 32, 8));
    }

    void* large_ptr = mr.allocate(256, 8);
    ASSERT_NE(large_ptr, nullptr);
    void* another_ptr = mr.allocate(128, 8);
    ASSERT_NE(another_ptr, nullptr);
    
    mr.deallocate(large_ptr, 256, 8);
    mr.deallocate(another_ptr, 128, 8);
}

TEST(FixedBlockMemoryResourceTest, Alignment){
    fixed_block_memory_resource mr(1024);
    
    void* ptr1 = mr.allocate(1, 1);
    void* ptr2 = mr.allocate(32, 32);
    void* ptr3 = mr.allocate(64, 64);
    
    ASSERT_NE(ptr1, nullptr);
    ASSERT_NE(ptr2, nullptr);
    ASSERT_NE(ptr3, nullptr);
    
    EXPECT_EQ(reinterpret_cast<uintptr_t>(ptr1) % 1, 0);
    EXPECT_EQ(reinterpret_cast<uintptr_t>(ptr2) % 32, 0);
    EXPECT_EQ(reinterpret_cast<uintptr_t>(ptr3) % 64, 0);
    
    mr.deallocate(ptr1, 1, 1);
    mr.deallocate(ptr2, 32, 32);
    mr.deallocate(ptr3, 64, 64);
}

TEST(FixedBlockMemoryResourceTest, DoIsEqual){
    fixed_block_memory_resource mr1(1024);
    fixed_block_memory_resource mr2(1024);
    
    EXPECT_TRUE(mr1.is_equal(mr1));
    EXPECT_TRUE(mr2.is_equal(mr2));
    EXPECT_FALSE(mr1.is_equal(mr2));
}

TEST(DoublyLinkedListTest, DefaultConstructor){
    fixed_block_memory_resource mr(1024);
    pmr_doubly_linked_list<int> list(&mr);
    
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);
}

TEST(DoublyLinkedListTest, PushBackAndSize){
    fixed_block_memory_resource mr(1024);
    pmr_doubly_linked_list<int> list(&mr);
    
    list.push_back(1);
    EXPECT_EQ(list.size(), 1);
    EXPECT_FALSE(list.empty());
    
    list.push_back(2);
    EXPECT_EQ(list.size(), 2);
    
    list.push_back(3);
    EXPECT_EQ(list.size(), 3);
}

TEST(DoublyLinkedListTest, PushFrontAndSize){
    fixed_block_memory_resource mr(1024);
    pmr_doubly_linked_list<int> list(&mr);
    
    list.push_front(1);
    EXPECT_EQ(list.size(), 1);
    
    list.push_front(2);
    EXPECT_EQ(list.size(), 2);
    
    list.push_front(3);
    EXPECT_EQ(list.size(), 3);
}

TEST(DoublyLinkedListTest, FrontAndBack) {
    fixed_block_memory_resource mr(1024);
    pmr_doubly_linked_list<int> list(&mr);
    
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    
    EXPECT_EQ(list.front(), 10);
    EXPECT_EQ(list.back(), 30);
    
    const auto& const_list = list;
    EXPECT_EQ(const_list.front(), 10);
    EXPECT_EQ(const_list.back(), 30);
}

TEST(DoublyLinkedListTest, PopBack) {
    fixed_block_memory_resource mr(1024);
    pmr_doubly_linked_list<int> list(&mr);
    
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    
    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(list.back(), 30);
    
    list.pop_back();
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(list.back(), 20);
    
    list.pop_back();
    EXPECT_EQ(list.size(), 1);
    EXPECT_EQ(list.back(), 10);
    
    list.pop_back();
    EXPECT_TRUE(list.empty());
}

TEST(DoublyLinkedListTest, PopFront) {
    fixed_block_memory_resource mr(1024);
    pmr_doubly_linked_list<int> list(&mr);
    
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    
    EXPECT_EQ(list.size(), 3);
    EXPECT_EQ(list.front(), 10);
    
    list.pop_front();
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(list.front(), 20);
    
    list.pop_front();
    EXPECT_EQ(list.size(), 1);
    EXPECT_EQ(list.front(), 30);
    
    list.pop_front();
    EXPECT_TRUE(list.empty());
}

TEST(DoublyLinkedListTest, Clear) {
    fixed_block_memory_resource mr(1024);
    pmr_doubly_linked_list<int> list(&mr);
    
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }
    
    EXPECT_EQ(list.size(), 10);
    list.clear();
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);
}

TEST(DoublyLinkedListTest, IteratorBasic) {
    fixed_block_memory_resource mr(1024);
    pmr_doubly_linked_list<int> list(&mr);
    
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    
    auto it = list.begin();
    ASSERT_NE(it, list.end());
    EXPECT_EQ(*it, 10);
    
    ++it;
    EXPECT_EQ(*it, 20);
    
    ++it;
    EXPECT_EQ(*it, 30);
    
    ++it;
    EXPECT_EQ(it, list.end());
}

TEST(DoublyLinkedListTest, IteratorPostIncrement) {
    fixed_block_memory_resource mr(1024);
    pmr_doubly_linked_list<int> list(&mr);
    
    list.push_back(10);
    list.push_back(20);
    
    auto it = list.begin();
    auto old_it = it++;
    
    EXPECT_EQ(*old_it, 10);
    EXPECT_EQ(*it, 20);
}

TEST(DoublyLinkedListTest, IteratorRangeBasedFor) {
    fixed_block_memory_resource mr(1024);
    pmr_doubly_linked_list<int> list(&mr);
    
    std::vector<int> expected = {1, 2, 3, 4, 5};
    for (int val : expected) {
        list.push_back(val);
    }
    
    std::vector<int> actual;
    for (int val : list) {
        actual.push_back(val);
    }
    
    EXPECT_EQ(actual, expected);
}

TEST(DoublyLinkedListTest, IteratorForwardIteratorTag) {
    // Проверяем, что итератор имеет правильный тип
    using iterator = pmr_doubly_linked_list<int>::iterator;
    using iterator_category = typename std::iterator_traits<iterator>::iterator_category;
    
    EXPECT_TRUE((std::is_same<iterator_category, std::forward_iterator_tag>::value));
}

TEST(DoublyLinkedListTest, ComplexType) {
    fixed_block_memory_resource mr(2048);
    pmr_doubly_linked_list<std::string> list(&mr);
    
    list.push_back("Hello");
    list.push_back("World");
    list.push_back("!");
    
    EXPECT_EQ(list.size(), 3);
    
    std::vector<std::string> expected = {"Hello", "World", "!"};
    std::vector<std::string> actual;
    
    for (const auto& str : list) {
        actual.push_back(str);
    }
    
    EXPECT_EQ(actual, expected);
}


TEST(DoublyLinkedListTest, MixedOperations) {
    fixed_block_memory_resource mr(2048);
    pmr_doubly_linked_list<int> list(&mr);
    list.push_back(10);
    list.push_front(5);
    list.push_back(15);
    list.push_front(0);

    EXPECT_EQ(list.size(), 4);
    
    auto it = list.begin();
    EXPECT_EQ(*it++, 0);
    EXPECT_EQ(*it++, 5);
    EXPECT_EQ(*it++, 10);
    EXPECT_EQ(*it++, 15);
    
    list.pop_front();
    list.pop_back();
    
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(list.front(), 5);
    EXPECT_EQ(list.back(), 10);
    
    list.clear();
    EXPECT_TRUE(list.empty());
    
    list.push_back(100);
    list.push_back(200);
    EXPECT_EQ(list.size(), 2);
}

TEST(DoublyLinkedListTest, MemoryResourceIntegration) {
    fixed_block_memory_resource mr(4096);
    
    pmr_doubly_linked_list<int> list1(&mr);
    pmr_doubly_linked_list<std::string> list2(&mr);
    pmr_doubly_linked_list<double> list3(&mr);
    
    for (int i = 0; i < 10; ++i) {
        list1.push_back(i);
        list2.push_back("String_" + std::to_string(i));
        list3.push_back(i * 1.5);
    }
    
    EXPECT_EQ(list1.size(), 10);
    EXPECT_EQ(list2.size(), 10);
    EXPECT_EQ(list3.size(), 10);

    int expected_sum = 0;
    for (int i = 0; i < 10; ++i) expected_sum += i;
    
    int actual_sum = 0;
    for (int val : list1) {
        actual_sum += val;
    }
    
    EXPECT_EQ(actual_sum, expected_sum);
    
    list1.clear();
    list2.clear();
    list3.clear();
    
    EXPECT_TRUE(list1.empty());
    EXPECT_TRUE(list2.empty());
    EXPECT_TRUE(list3.empty());
}

TEST(DoublyLinkedListTest, ExceptionSafety) {
    fixed_block_memory_resource mr(1024);
    pmr_doubly_linked_list<int> list(&mr);
    
    for (int i = 0; i < 5; ++i) {
        list.push_back(i);
    }
    
    EXPECT_EQ(list.size(), 5);

    list.clear();
    EXPECT_THROW(list.front(), std::out_of_range);
    EXPECT_THROW(list.back(), std::out_of_range);
}

TEST(AssignmentRequirementsTest, MemoryResourceCleansUpOnDestruction) {
    {
        fixed_block_memory_resource mr(512);
        
        void* ptr = mr.allocate(64, 8);
        EXPECT_NE(ptr, nullptr);
    }
    // Здесь memory resource должен быть уничтожен с варнингом, без явного уничтожения
}

TEST(AssignmentRequirementsTest, ContainerUsesPolymorphicAllocator) {
    fixed_block_memory_resource mr(1024);
    
    pmr_doubly_linked_list<int> list(&mr);
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }
    
    EXPECT_EQ(list.size(), 10);
    
    int sum = 0;
    for (auto it = list.begin(); it != list.end(); ++it) {
        sum += *it;
    }
    
    EXPECT_EQ(sum, 45);
}

TEST(AssignmentRequirementsTest, ForwardIteratorCompatibility) {
    fixed_block_memory_resource mr(1024);
    pmr_doubly_linked_list<int> list(&mr);
    
    for (int i = 0; i < 5; ++i) {
        list.push_back(i * 10);
    }
    
    auto it = std::find(list.begin(), list.end(), 30);
    ASSERT_NE(it, list.end());
    EXPECT_EQ(*it, 30);
    
    // Подсчет элементов
    size_t count = std::distance(list.begin(), list.end());
    EXPECT_EQ(count, 5);
}

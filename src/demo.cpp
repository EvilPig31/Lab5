#include "../include/pmr_doubly_linked_list.h"
#include <iostream>
#include <string>

struct Person{
    int id;
    std::string name;
    int age;
    
    Person(int i = 0, std::string n = "", int a = 0) : id(i), name(std::move(n)), age(a) {}
    
    friend std::ostream& operator<<(std::ostream& os, const Person& p){
        os << "Person{id=" << p.id << ", name=\"" << p.name << "\", age=" << p.age << "}";
        return os;
    }
};

int main(){
    std::cout << "PMR Doubly Linked List Demo\n";
    
    try{
        std::cout << "\nInt list demo\n";
        fixed_block_memory_resource mr(1024);
        pmr_doubly_linked_list<int> int_list(&mr);
        
        for (int i = 1; i <= 5; ++i){
            int_list.push_back(i * 10);
        }
        
        int_list.push_front(999);
        
        std::cout << "Int list elements (" << int_list.size() << "): ";
        for (const auto& val : int_list) {
            std::cout << val << " ";
        }
        std::cout << "\n";
        
        std::cout << "\nComplexType list\n";
        fixed_block_memory_resource mr2(2048);
        pmr_doubly_linked_list<Person> people(&mr2);
        
        people.push_back(Person(1, "Alice", 25));
        people.push_back(Person(2, "Bob", 30));
        people.push_front(Person(0, "First", 99));
        
        std::cout << "Complex list elements:\n";
        for (const auto& item : people){
            std::cout << "  " << item << "\n";
        }
        
        std::cout << "\nAll demos completed successfully!\n";
        
    } catch (const std::exception& e){
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}
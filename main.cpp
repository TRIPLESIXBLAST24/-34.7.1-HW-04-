#include <concepts>
#include <string>
#include <type_traits>

template<typename T>
concept ComplexConcept = 
    requires(T t) {
        { t.hash() } -> std::convertible_to<long>;
        { t.toString() } -> std::same_as<std::string>;
    } &&
    !std::has_virtual_destructor_v<T>;

class ValidClass {
public:
    long hash() const {
        return 42;
    }
    
    std::string toString() const {
        return "ValidClass";
    }
    
    ~ValidClass() = default;
};

class InvalidClass1 {
public:
    long hash() const {
        return 42;
    }
    
    std::string toString() const {
        return "InvalidClass1";
    }
    
    virtual ~InvalidClass1() = default;
};

class InvalidClass2 {
public:
    
    std::string toString() const {
        return "InvalidClass2";
    }
    
    ~InvalidClass2() = default;
};

class InvalidClass3 {
public:
    long hash() const {
        return 42;
    }
    
    const char* toString() const {
        return "InvalidClass3";
    }
    
    ~InvalidClass3() = default;
};

static_assert(ComplexConcept<ValidClass>);
static_assert(!ComplexConcept<InvalidClass1>);    
static_assert(!ComplexConcept<InvalidClass2>);    
static_assert(!ComplexConcept<InvalidClass3>);    

#include <iostream>

int main() {
    ValidClass obj;
    std::cout << "Hash: " << obj.hash() << std::endl;
    std::cout << "String: " << obj.toString() << std::endl;
    std::cout << "ValidClass удовлетворяет ComplexConcept!" << std::endl;
    
    return 0;
}


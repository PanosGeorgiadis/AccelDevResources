
# C++ language fast-track

_with empasis on OOP and C++_

This document serves as an all-inclusive guide to development with modern C++, covering up to C++20. It may contain information based on, or copied from, internet resources.
Information may need to be revised to keep up-to-date as the language evolves.

## Core Guidelines

http://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines

## Obect-Oriented Programming core principles

_a.k.a. the four pillars:_

- Abstraction
- Encapsulation
- Inheritance
- Polymorphism

### Other principles

- Information hiding: _organizing code so that it is accessible only to the code that needs it_
- Dynamic dispatch: _invoking a method so that it is selected at runtime instead of compile time_
- Open recursion: _an object's methods can access the object's data_

## static vs dynamic polymorphism

### **static**

- inlining
- compile-time
- less run-timme overhead
- early error detection
- example: method overloading
- static binding
- same class
- Curiously recurring template pattern (CRTP)

_example_

```cpp
// duckTyping.cpp

#include <chrono>
#include <iostream>

auto start = std::chrono::steady_clock::now();

void writeElapsedTime(){
    auto now = std::chrono::steady_clock::now();
    std::chrono::duration<double> diff = now - start;
  
    std::cerr << diff.count() << " sec. elapsed: ";
}

struct MessageSeverity{
  void writeMessage() const {
      std::cerr << "unexpected" << '\n';
  }
};

struct MessageInformation {
  void writeMessage() const {              
    std::cerr << "information" << '\n';
  }
};

struct MessageWarning {
  void writeMessage() const {               
    std::cerr << "warning" << '\n';
  }
};

struct MessageFatal: MessageSeverity{};     

template <typename T>
void writeMessage(T& messServer){    // (1)                   
	
	writeElapsedTime();                                   
	messServer.writeMessage();                            
	
}

int main(){
	// writeMessage() will fail at compile-time if the argument doesn't support writeMessage()
    std::cout << '\n';
  
    MessageInformation messInfo;
    writeMessage(messInfo);
    
    MessageWarning messWarn;
    writeMessage(messWarn);

    MessageFatal messFatal;
    writeMessage(messFatal);
  
    std::cout << '\n';

}
```

### **dynamic**

- run-time: performed using virtual functions


## GoF Design Patterns

**Creational**

create objects, rather than having to instantiate objects directly. This gives the program more flexibility in deciding which objects need to be created for a given case.

- Abstract factory:&emsp; groups object factories that have a common theme.
- Builder:&emsp; constructs complex objects by separating construction and representation.
- Factory:&emsp; method creates objects without specifying the exact class to create.
- Prototype:&emsp; creates objects by cloning an existing object.
- Singleton:&emsp; restricts object creation for a class to only one instance. (example: logger)

**Structural**

concern class and object composition. They use inheritance to compose interfaces and define ways to compose objects to obtain new functionality.

- Adapter:&emsp; allows classes with incompatible interfaces to work together by wrapping its own interface around that of an already existing class.
- Bridge:&emsp; decouples an abstraction from its implementation so that the two can vary independently.
- Composite:&emsp; composes zero-or-more similar objects so that they can be manipulated as one object.
- Decorator:&emsp; dynamically adds/overrides behavior in an existing method of an object.
- Facade:&emsp; provides a simplified interface to a large body of code.
- Flyweight:&emsp; reduces the cost of creating and manipulating a large number of similar objects.
- Proxy:&emsp; provides a placeholder for another object to control access, reduce cost, and reduce complexity.

**Behavioral**

concerned with communication between objects

- Chain of responsibility:&emsp; delegates commands to a chain of processing objects.
- Command:&emsp; creates objects that encapsulate actions and parameters.
- Interpreter:&emsp; implements a specialized language.
- Iterator:&emsp; accesses the elements of an object sequentially without exposing its underlying representation.
- Mediator:&emsp; allows loose coupling between classes by being the only class that has detailed knowledge of their methods.
- Memento:&emsp; provides the ability to restore an object to its previous state (undo).
- Observer:&emsp; is a publish/subscribe pattern, which allows a number of observer objects to see an event.
- State:&emsp; allows an object to alter its behavior when its internal state changes.
- Strategy:&emsp; allows one of a family of algorithms to be selected on-the-fly at runtime.
- Template method:&emsp; defines the skeleton of an algorithm as an abstract class, allowing its subclasses to provide concrete behavior.
- Visitor:&emsp; separates an algorithm from an object structure by moving the hierarchy of methods into one object. (example: double dispatch)


## Rule of three/five/zero

Why:

- ensures exception-free code
- formalizes resource management rules
- the smartest thing is for a class to provide none (zero); but probably unavoidable if writing a custom container, smart pointer, or RAII wrapper around a resource.

Rule of 3:
- _"if a class defines any of: destructor, copy constructor, copy assignment operator, then it should probably explicitly define all three"_

Rule of 0:
- _"If you can avoid defining default operations, do"_


## Dependency injection

A software design pattern where an object receives its dependencies from an external source rather than creating them internally, promoting loose coupling and inversion of control (closely related to RAII).<br/>
Among other advantages: makes code more testable (dependencies can be mocked)


## GRASP patterns/principles (General Responsibility Assignment Software Principles)

- information expert

	related: information hiding

Assign responsibility to the class with the necessary information to fulfill it.
Example: If a User class needs to calculate a user's age, the responsibility should remain within the User class.

```python
class User:
    def __init__(self, birthdate):
        self.birthdate = birthdate
    
    def calculate_age(self):
        today = datetime.date.today()
        return today.year - self.birthdate.year
```

- creator

	related: factory pattern, low coupling

- controller

	related: command, facade, layers, pure fabrication

- indirection

- low coupling

	related: loose coupling, service-oriented architecture, dynamic binding

- high cohesion

- polymorphism

- protected variations

	related: open/closed principle, interfacing

- pure fabrication

	related: low coupling, high cohesion

## RAII (Resource Acquisition Is Initialization)

- objects should take care of the allocation of resources they use with respect to their own lifetime
- holding a resource is a class invariant
- allocate during creation, deallocate (release) during destruction
- accomplised in STL with `std::unique_ptr` (i.e. smart pointers)
- other languages (eg CPython) manage lifetime by _reference counting_ in combination with _garbage collection_


## SFINAE

_"Substitution Failure Is Not An Error"_

A rule that applies to function templates


## templates vs inheritance(polymorphism)

- inheritance offers "vertical" extensibility; from abstract to concrete; run-time abstraction
- class/function templates offer "horizontal" extensibility; they are code generation tools

since they are orthogonal, they can be used together; see [type erasure idiom](https://en.wikibooks.org/wiki/More_C%2B%2B_Idioms/Type_Erasure), std::any (C++17), std::function (C++11), std::variant (C++17)

## composition over inheritance (composite reuse principle)

inheritance:
- "is-a" relationships
- tight coupling
- confusing when overused

composition:
- "has-a" relationships
- favors code reuse
- easier to manage
- high flexibility
- easier to unit test, eg with mocks (maintainability)

### always use auto

[herb sutter gotw94](https://herbsutter.com/2013/08/12/gotw-94-solution-aaa-style-almost-always-auto/)

### inline namespaces

- usage: allows API versioning

## embedded systems

[Embedded Template Library](https://www.etlcpp.com/)

## explicit keyword

```cpp
struct A
{
    A(int) {}      // converting constructor
    A(int, int) {} // converting constructor (C++11)
    operator bool() const { return true; }
};
 
struct B
{
    explicit B(int) {}
    explicit B(int, int) {}
    explicit operator bool() const { return true; }
};
 
int main()
{
    A a1 = 1;      // OK: copy-initialization selects A::A(int)
    A a2(2);       // OK: direct-initialization selects A::A(int)
    A a3 {4, 5};   // OK: direct-list-initialization selects A::A(int, int)
    A a4 = {4, 5}; // OK: copy-list-initialization selects A::A(int, int)
    A a5 = (A)1;   // OK: explicit cast performs static_cast
    if (a1) { }    // OK: A::operator bool()
    bool na1 = a1; // OK: copy-initialization selects A::operator bool()
    bool na2 = static_cast<bool>(a1); // OK: static_cast performs direct-initialization
 
//  B b1 = 1;      // error: copy-initialization does not consider B::B(int)
    B b2(2);       // OK: direct-initialization selects B::B(int)
    B b3 {4, 5};   // OK: direct-list-initialization selects B::B(int, int)
//  B b4 = {4, 5}; // error: copy-list-initialization does not consider B::B(int, int)
    B b5 = (B)1;   // OK: explicit cast performs static_cast
    if (b2) { }    // OK: B::operator bool()
//  bool nb1 = b2; // error: copy-initialization does not consider B::operator bool()
    bool nb2 = static_cast<bool>(b2); // OK: static_cast performs direct-initialization
 
    [](...){}(a4, a5, na1, na2, b5, nb2); // suppresses “unused variable” warnings
}
```

## virtual keyword

A _virtual functions/method_ is an inheritable and overridable function that is dispatched dynamically;<br/>
they are important part of runtime polymorphism in OOP

## virtual destructors

Virtual destructors are useful when you might potentially delete an instance of a derived class through a pointer to base class.<br/>
Deleting an object through pointer to base invokes undefined behavior unless the destructor in the base class is virtual:<br/>

```cpp
class Base
{
public:
    virtual ~Base() {}
};
 
class Derived : public Base {};

// ...

Base* b = new Derived;
delete b; // safe
```

A common guideline is that a destructor for a base class must be [either public and virtual or protected and nonvirtual.](http://www.gotw.ca/publications/mill18.htm)

## covariance and contravariance

[wikipedia](https://en.wikipedia.org/wiki/Covariance_and_contravariance_(computer_science))

[example](https://quuxplusone.github.io/blog/2019/01/20/covariance-and-contravariance/)

## thread-safe singleton (C++11)

```cpp
Foo& getInstance()
{
    static Foo _instance(...);
    return _instance;
}
```

## Types of object initialization

- default initialization

This is the initialization performed when an object is constructed with no initializer.

```cpp
T object;
new T
```

- direct initialization

Initializes an object from explicit set of constructor arguments.

```T object ( arg );```

- direct list initialization (C++11)

Initializes an object from a brace-enclosed initializer list.

```T object { arg1, arg2, ... };```

- Copy-list-initialization

```T object = { arg1, arg2, ... };```

- value initialization

This is the initialization performed when an object is constructed with an empty initializer.

```cpp
T ()
new T ()
T object {};
T {}
new T {}
```

- copy initialization

Initializes an object from another object.

```cpp
T object = other;
```

## How to write class constructors

_Because the constructor body can pretty much do anything, it’s better to separate initialization into the member initializer list (technically a part of the constructor body), i.e. use 1st example:_

```cpp
// 1: With a constructor and a member initializer list:

struct A
{
    A() : i(0) {}
    int i;
};

// 2: Within the body of the constructor:

struct A
{
    A() { i = 0; }
    int i;
};
```


## Component Object Model & Active Template Library (Microsoft-specific)

example of a COM object:

```cpp
class ATL_NO_VTABLE CMyCircle :
   public CComObjectRootEx<CComSingleThreadModel>,
   public CComCoClass<CMyCircle, &CLSID_MyCircle>,
   public IDispatchImpl<IMyCircle, &IID_IMyCircle, &LIBID_NVC_ATL_COMLib, /*wMajor =*/ 1, /*wMinor =*/ 0>
{
public:
   CMyCircle()
   {
   }

DECLARE_REGISTRY_RESOURCEID(IDR_MYCIRCLE)

DECLARE_NOT_AGGREGATABLE(CMyCircle)

BEGIN_COM_MAP(CMyCircle)
   COM_INTERFACE_ENTRY(IMyCircle)
   COM_INTERFACE_ENTRY(IDispatch)
END_COM_MAP()



   DECLARE_PROTECT_FINAL_CONSTRUCT()

   HRESULT FinalConstruct()
   {
      return S_OK;
   }

   void FinalRelease()
   {
   }

public:

public:
   STDMETHOD(get_XCenter)(double* pVal);
};

//-------------------------------------------------------------------
//-------------------------------------------------------------------

// Create a local instance of COM object CMyCircle.
double x;
CComObject<CMyCircle>* pCircle;
HRESULT hRes = CComObject<CMyCircle>::CreateInstance(&pCircle);
ATLASSERT(SUCCEEDED(hRes));

// Increment reference count immediately
pCircle->AddRef();

// Access method of COM object
hRes = pCircle->get_XCenter(&x);

// Decrement reference count when done
pCircle->Release();
pCircle = NULL;
```

## Virtual destructors

_When should I use virtual destructors?_

Virtual destructors are useful when you might potentially delete an instance of a derived class through a pointer to a base class

```cpp
//header
class Base { /*declaration*/ };
class Derived : public Base { public: ~Derived() { } };
// end header
//
// implementation (cpp)
Base* b = new Derived();
// use b
delete b;
// end implementation
```

In the above example, if the Base destructor is not virtual, and b is Base* pointing to a Derived, `delete b` has undefined behavior

Answer: Always make base class destructors `virtual`. An abstract base class is an *interface*, typically used for implementing behavior on a derived class.


## Function pointers

C/C++ syntax

```cpp
void calculateDistance(int a, int b, int c)
{
    cout << a*a + b*b + c*c;
}
void (*MyFunctionPtr1)(int, int, int) = &calculateDistance;
void (*MyFunctionPtr2)(int, int, int) = calculateDistance; // same as MyFunctionPtr1 because of function-to-pointer implicit conversion
```

Using add_pointer (C++11)

```cpp
#include <type_traits>
#include <iostream>
using namespace std;

using MyFunctionPtr = std::add_pointer<long(int, int)>::type;
MyFunctionPtr fptr = calculateDistance;
cout << fptr(1, 2) << endl;
```

This is equivalent to:

```cpp
using MyFunctionPtr = void (*) (int, int, int);
```

## unique_ptr

```cpp
unique_ptr<int> factory(int i)
{
    return unique_ptr<int>(new int(i));
}

void client(unique_ptr<int> p)
{
    // Ownership transferred into client
}   // int* deleted here

void test()
{
    unique_ptr<int> p = factory(2);
    // *p == 2
    p.reset(new int(3));
    // *p == 3
    client(factory(4));
}
```

Note in the example above that every time `unique_ptr` is copied, the source of the copy is an rvalue or temporary.
One can make a copy of an rvalue `unique_ptr`, but one can not make a copy of an lvalue `unique_ptr`. If you try, the compiler will issue a diagnostic:

```cpp
unique_ptr<int> factory(int i)
{
    return unique_ptr<int>(new int(i));
}

void client(unique_ptr<int> p)
{
    // Ownership transferred into client
}   // int* deleted here

void test()
{
    unique_ptr<int> p = factory(2);
    // *p == 2
    p.reset(new int(3));
    // *p == 3
    client(p);  // error: call to deleted constructor of unique_ptr<int>
}
```

In principle, `unique_ptr` is used to define *ownership*. While several `shared_ptr` objects may own the same object, a `unique_ptr` may not own an object also used by another `unique_ptr`.
It should not be confused with the singleton pattern which is used to assert there is only one instance of a type within a specific context.

```cpp
class Resources {/*...defined elsewhere*/}
class CpuProcess
{
    /*
    public interface
    */
private:
    unique_ptr<Resources> m_pResources;
};
```

## Linking together binaries of different C++ standards

Example:

- A was compiled with the C++11 standard
- B was compiled with the C++14 standard
- C was compiled with the C++17 standard
- header files use constructs with semantics common to all standards

Q: Can I link these into the same binary?

A: For **GCC**, if all are compiled with the same GCC version they are ABI compatible; the standard (`-std` option) does not make a difference.<br/>
Where you have problems is if you link together objects compiled with different versions of GCC and you have used unstable features from a new C++ standard before GCC's support for that standard is complete. For example, if you compile an object using GCC 4.9 and -std=c++11 and another object with GCC 5 and -std=c++11 you will have problems. The C++11 support was experimental in GCC 4.x, and so there were incompatible changes between the GCC 4.9 and 5 versions of C++11 features. 

Answered in [this thread](https://stackoverflow.com/questions/46746878/is-it-safe-to-link-c17-c14-and-c11-objects)

## Value categories

[see reference](https://en.cppreference.com/w/cpp/language/value_category.html)

[A prvalue is not a temporary](https://blog.knatten.org/2025/10/31/a-prvalue-is-not-a-temporary/)

## Pointer to implementation (pImpl Idiom)

```cpp
//widget.h
class widget
{
private:
    struct widget_impl;

    std::unique_ptr<widget_impl> _pImpl;
};

//widget.cpp
struct widget::widget_impl
{
//...implementation details
};
```


## **C++11 lambdas**

lambda expression
(function) closure: lexically scoped name binding, where functions are first-class

### Syntax

1. `[captures]<template_param_list> (params) specifiers exception attr -> ret requires`
2. `[captures](param_list) -> ReturnType { body }`
3. `[captures](param_list) { body }`
4. `[captures] { body }`
5. `[=, &captures] { body }` *(special case)*




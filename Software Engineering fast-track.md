
# Software Engineering fast-track

_with empasis on OOP and C++_

## S.O.L.I.D. principles

_are guidelines, not rules_

* Single responsibility principle
* Open-Closed principle
* Liskov substitution
* Interface segregation
* Dependency inversion

## DRY principle

_Don't Repeat Yourself_

- Reduce repetitive patterns;
- Don't duplicate logic/code
- prefer modularity

## YAGNI princile

_You Ain't Gonna Neet It_

- comes from Extreme Programming
- Don't add functionality, until deemed necessary
- "architecting for future requirements rarely turns out net-positive"
- "The best code is no code at all"

## KISS principle

_Keep It Simple, Stupid_

- Similar to YAGNI, Occam's Razor
- design for simplicity
- stupid = ways that things break vs the sofistication available to repair them

## Stack vs Heap

**STACK**

- data for a single thread
- local vars & bookkeeping
- LIFO
- fixed-size (if not enough => stack overflow)
- faster than HEAP
- auto-dealloc when out of scope
- size needed can be calculated at compile time, thus no overhead
- can be faster to access at runtime (no indirection)

**HEAP**

- dynamic data (i.e. raw pointers: a shared_ptr is stored in the stack, the thing it points to is in the heap)
- need to manually dealloc/delete (unless there is garbage collection)
- fragmentation possible
- one per application
- can grow as needed

## Clean Architecture

- separation of concerns
- consistent coding style, naming conventions
- modularity (reusability, independency, clear responsibility)
- small & focused functions
- comments/documentation
- no code duplication (more general: apply code metrics)
- version control
- testability
- other non-functional requirements (extensibility, reliability, etc.)

## OOP key components

- composition
- encapsulation
- inheritance
- polymorphism


## 3 types of errors in programming

- syntax errors: fastest to catch (compile-time)
- runtime errors: occur when program is running, can be (mostly) tested against
- logical errors: the most difficult to trace; program runs ok, but outcome is not the desired one 

## Dependency injection

- Object receives the components it requires instead of creating them
- Easier to test object's behavior in isolation (mock dependencies) 

## Design patterns

- Design patterns are not the goal of software creation.
- They define a common language to help communicate efficiently.
- They are a toolkit of solutions to common problems.


## GRASP patterns/principles (General Responsibility Assignment Software Patterns)

1. information expert

related: information hiding

2. creator

related: factory pattern, low coupling

3. controller

related: command, facade, layers, pure fabrication

4. indirection

5. low coupling

related: loose coupling, service-oriented architecture, dynamic binding

6. high cohesion

7. polymorphism

8. protected variations

related: open/closed principle, interfacing

9. pure fabrication

related: low coupling, high cohesion

## KISS principle

_"Keep it simple and stupid"_

## YAGNI principle

_"You ain't gonna need it"_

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

## Stages of compilation

1. pre-processing

(`cc - E hello_world.c`)

Invokes the preprocessor, which parses eg the `#include` statements<br/>
The preprocessor is phase 4 of C++ source code translation.

2. compilation

generates assembly instructions (`cc -S hello_world.c` --> hello_world.s) <br/>
sometimes generates machine code directly (if a compiler uses an integrated assembler)

3. assembly

an assembler is used to translate the assembly instructions to object code (`cc -c hello_world.c` -> hello_world.o);<br/>
object code is binary format

4. linking

To produce an executable program, the existing pieces in object code have to be rearranged and the missing ones filled in (e.g. instructions from libraries being used). This process is called linking.<br/>
`cc -o hello_world hello_world.c`<br/>

_NOTE:_

ABI vs API versioning:<br/>
In C, API changes have almost 1:1 correspondence to ABI changes<br/>
If the API new version is backwards compatible no need to re-complile, just re-link one's project<br/>

In C++ not so; adding a private data member to a class is an ABI breaking change, but the API isn’t modified at all!<br/>
Consider a library with a new version (new ABI) and an application using this library; if the new library version is recompiled and relinked, but the application is _not_ recompiled, then this may break the application.<br/>
This is an [example](https://www.foonathan.net/2018/11/inline-namespaces/) where inline namespaces can be used.


## Terminology

- ADR: Architecture Decision Record
- Feature creep: the tendency to continuously add unnecessary or excessive features to a product
- dogfooding: the practice of using (a company's) own product/service internally just like a real customer would, in order to find bugs, usability issues, and areas of improvement before an actual product release.
- memoization: a computer programming optimization technique that speeds up a program by storing the results of expensive function calls and returning the cached results when the same inputs reoccur

## Architecture

General software architecture notes

## Edge Computing vs Cloud computing

These two terms represent opposing paradigms

* Edge computing

Distributed architecture; moves data _processing and storage_ close to where data is generated (i.e. network "edge"); reduces latency, bandwidth requirements; applicable for real-time applications (IoT, automotive, medical wearables, etc.)

* Cloud Computing

Distributed architecture; data processing is done _on remote, centralized data centers_; scalable, cost-effective. Examples: AWS, Azure, Google Cloud

## Quotes

> program testing can be a very effective way to show the presence of bugs, but it is hopelessly inadequate for showing their absence

- Dijkstra

## Bits, Bytes, and Representation — Integers, Floats, Characters

[Article](https://moderndev.eu/courses/back-to-basics/fundamentals/bits-bytes-and-representation/)

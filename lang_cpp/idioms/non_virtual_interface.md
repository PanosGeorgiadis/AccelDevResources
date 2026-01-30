
## Intent:

To modularize/refactor common before and after code fragments (e.g., invariant checking, acquiring/releasing locks) for an entire class hierarchy at one location.
Achieves making the interface stable and non-virtual

## a.k.a:

Template Method - a more generic pattern, from the Gang of Four's Design Patterns book.

generalization:

```cpp
class SomeInterface
{
private:
    // private data (aka physical state)

public:
    // the public (non-virtual) interface
    void read_items()
    {
        // some actions ...
        read_items_impl(); // invoke interface implementation (invoked on derived classes using dynamic dispatch)
        // ...
    }
    virtual ~SomeInterface() {} // virtual because intended as polymorphic base class

private:

    virtual void read_items_impl() = 0;

};

class SomeImplementer : public SomeInterface
{
// note: derived class cannot extend the public interface of its base 'SomeInterface'
private:
    virtual void read_items_impl()
    {
        // actual interface implementation
    }
};


// example usage
void main()
{
    std::shared_ptr<SomeInterface> itf = std::make_shared<SomeImplementer>();
    itf->read_items(); // will eventually call SomeImplementer::read_items_impl()
}
```

## read more at:

[More C++ Idioms/Non-Virtual Interface](https://en.wikibooks.org/wiki/More_C%2B%2B_Idioms/Non-Virtual_Interface)

Herb Sutter's article named ["Virtuality"](http://www.gotw.ca/publications/mill18.htm)

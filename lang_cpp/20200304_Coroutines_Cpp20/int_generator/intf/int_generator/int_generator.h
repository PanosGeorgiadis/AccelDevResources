#ifndef INTF_INT_GENERATOR__INT_GENERATOR_H
#define INTF_INT_GENERATOR__INT_GENERATOR_H

#include <experimental/resumable>

namespace int_generator {

struct int_generator_t
{
    struct promise_type
    {
        using coro_handle_t = std::experimental::coroutine_handle<promise_type>;
        int_generator_t get_return_object()
        {
            return int_generator_t(coro_handle_t::from_promise(*this));
        }
        void return_void() {}
        std::experimental::suspend_always initial_suspend()
        {
            return std::experimental::suspend_always();
        }
        std::experimental::suspend_always yield_value(int v)
        {
            m_v = v;
            return std::experimental::suspend_always();
        }
        std::experimental::suspend_always final_suspend()
        {
            return std::experimental::suspend_always();
        }
        bool resume()
        {
            coro_handle_t coro_handle(coro_handle_t::from_promise(*this));
            coro_handle.resume();
            if (m_eptr)
            {
                std::rethrow_exception(m_eptr);
            }
            return !coro_handle.done();
        }
        void unhandled_exception()
        {
            m_eptr = std::current_exception();
        }
        int m_v;
        std::exception_ptr m_eptr{};
    };
    struct iterator
    {
        iterator(promise_type& promise) : m_promise(promise) {}
        bool operator!=(int) const { return m_promise.resume(); }
        int operator*()      const { return m_promise.m_v; }
        iterator operator++() { return *this; }
        promise_type& m_promise;
    };
    int_generator_t(promise_type::coro_handle_t coro_handle)
        : m_coro_handle(coro_handle)
    {}
    bool get(int& v)
    {
        m_coro_handle.resume();
        v = m_coro_handle.promise().m_v;
        return !m_coro_handle.done();
    }
    iterator begin() { return iterator(m_coro_handle.promise()); }
    int end() { return 0; }
    promise_type::coro_handle_t m_coro_handle;
};

}; // namespace int_generator

#endif // INTF_INT_GENERATOR__INT_GENERATOR_H
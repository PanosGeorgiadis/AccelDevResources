#ifndef INTF_TEST__TEST_H
#define INTF_TEST__TEST_H

#include "exception/exception.h"

#define DLSO_EXPORT __declspec(dllexport)
#define DLSO_IMPORT __declspec(dllimport)

namespace test {

class error_t
    : public std::logic_error
{
public:
    explicit error_t(const std::string& message)
        : std::logic_error(message.c_str())
    {}
    explicit error_t(const char* message)
        : std::logic_error(message)
    {}
};

}; // namespace test

#define TEST_FUNCTION_ARGUEMENTS std::ostream& os1, std::ostream& os2, int& count
#define TEST_PASS_ARGUEMENTS os1, os2, count
#define TEST_OS os1

#define ASSERT_FALSE(V)       if(  V )                  THROW( test::error_t,                       "ASSERT_FALSE failed: ['" << #V << "'] => ['" << (V) << "']" )
#define EXPECT_FALSE(V)       if(  V )                  do { ++count; os1 << FILE_LINE(continue) << "EXPECT_FALSE failed: ['" << #V << "'] => ['" << (V) << "']" << std::endl; } while(false)
#define ASSERT_TRUE(V)        if(!(V))                  THROW( test::error_t,                       "ASSERT_TRUE failed: ['" << #V << "'] => ['" << (V) << "']" )
#define EXPECT_TRUE(V)        if(!(V))                  do { ++count; os1 << FILE_LINE(continue) << "EXPECT_TRUE failed: ['" << #V << "'] => ['" << (V) << "']" << std::endl; } while(false)
#define ASSERT_COMP(LHS, REL, RHS) if(!((LHS)REL(RHS))) THROW( test::error_t,                       "ASSERT_COMP failed: ['" << #LHS << "' " << #REL <<" '" << #RHS << "'] => ['" << (LHS) << "' " << #REL <<" '" << (RHS) << "']")
#define EXPECT_COMP(LHS, REL, RHS) if(!((LHS)REL(RHS))) do { ++count; os1 << FILE_LINE(continue) << "EXPECT_COMP failed: ['" << #LHS << "' " << #REL <<" '" << #RHS << "'] => ['" << (LHS) << "' " << #REL <<" '" << (RHS) << "']" << std::endl; } while(false)
#define TEST_TRY do { try
#define ASSERT_CATCH(E) catch(E&) { break; } catch(...){ THROW( test::error_t,                      "ASSERT_CATCH failed: Expected '" << #E << "', but received other exception.");               break; }   \
                                                         THROW( test::error_t,                      "ASSERT_CATCH failed: Expected '" << #E << "', but received no exception."); }                while(false)
#define EXPECT_CATCH(E) catch(E&) { break; } catch(...){     ++count; os1 << FILE_LINE(continue) << "EXPECT_CATCH failed: Expected '" << #E << "', but received other exception." << std::endl;   break; }   \
                                                             ++count; os1 << FILE_LINE(continue) << "EXPECT_CATCH failed: Expected '" << #E << "', but received no exception."    << std::endl; } while(false)

#define TAG    os2 << "  TAG "
#define GIVEN  os2 << "  GIVEN "
#define WHEN   os2 << "  WHEN "
#define THEN   os2 << "  THEN "
#define AND    os2 << "  AND "
#define PERIOD '.' << std::endl

#endif // INTF_TEST__TEST_H
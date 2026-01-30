#ifndef INTF_EXCEPTION__EXCEPTION_H
#define INTF_EXCEPTION__EXCEPTION_H
#include <sstream>
#include <stdexcept>

#ifdef _WIN32
#define FILE_LINE( E ) __FILE__ << '(' << __LINE__ << "): error " #E ": "
#else
// unsupported compiler -> microsoft output
#define FILE_LINE( E ) __FILE__ << '(' << __LINE__ << "): error " #E ": "
#endif
#define THROW( E, T ) do { std::stringstream ss; ss << FILE_LINE(exception) << T; throw std::logic_error(ss.str()); } while(false)
#define THROW_INVALID_ENUM( E, T ) THROW( E, "Invalide enum value for '" << #T << "'" )

#endif // INTF_EXCEPTION__EXCEPTION_H
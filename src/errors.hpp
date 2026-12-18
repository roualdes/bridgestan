#ifndef BRIDGESTAN_ERRORS_HPP
#define BRIDGESTAN_ERRORS_HPP

#include <stan/io/json/json_error.hpp>

#include <sstream>

#include "bridgestan_types.h"
#include "util.hpp"

class bs_error {
 public:
  bs_error(const std::string& msg,
           BridgeStanErrorType type = BridgeStanErrorType::generic)
      : msg_(bridgestan::make_unique_cstr(msg)), type_(type) {};

  bridgestan::unique_cstr msg_;
  BridgeStanErrorType type_;
};

namespace bridgestan {
/**
 * Convert exception-style error handling into our C output parameter
 * style. F is always a lambda, so this code gets inlined and the function
 * call overhead is optimized away.
 */
template <typename F>
[[gnu::always_inline]] [[msvc::forceinline]]
inline auto handle_errors(const char* name, bs_error** err, F f) {
  try {
    return f();
  } catch (const std::domain_error& e) {
    if (err) {
      std::stringstream error;
      error << name << "() failed with exception: " << e.what() << std::endl;
      *err = new bs_error(error.str(), BridgeStanErrorType::rejection);
    }

  } catch (const stan::json::json_error& e) {
    if (err) {
      std::stringstream error;
      error << name << "() failed with exception: " << e.what() << std::endl;
      *err = new bs_error(error.str(), BridgeStanErrorType::config);
    }
  } catch (const std::exception& e) {
    if (err) {
      std::stringstream error;
      error << name << "() failed with exception: " << e.what() << std::endl;
      *err = new bs_error(error.str());
    }
  } catch (...) {
    if (err) {
      std::stringstream error;
      error << name << "() failed with unknown exception" << std::endl;
      *err = new bs_error(error.str());
    }
  }

  // Handle the return value in the failure case, generically
  using Result = std::invoke_result_t<F>;
  if constexpr (std::is_same_v<Result, int>) {
    return -1;
  } else if constexpr (std::is_pointer_v<Result>) {
    return static_cast<Result>(nullptr);
  } else {
    // if you end up here as a developer, you need to add a
    // new case for the return type of your function
    static_assert(std::is_same_v<Result, void>, "Unexpected return type");
  }
}

}  // namespace bridgestan
#endif

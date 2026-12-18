#ifndef BRIDGESTAN_UTIL_HPP
#define BRIDGESTAN_UTIL_HPP

#include <string>
#include <memory>
#include <vector>
#include <cstring>
#include <sstream>

namespace bridgestan {

struct free_deleter {
  template <typename T>
  void operator()(T* p) const {
    std::free(const_cast<std::remove_const_t<T>*>(p));
  }
};

using unique_cstr = std::unique_ptr<const char, free_deleter>;

inline unique_cstr make_unique_cstr(const std::string& str) {
  return unique_cstr(strdup(str.c_str()));
}

/**
 * Convert the specified sequence of names to comma-separated value
 * format.  This does a heap allocation, so the resulting string
 * must be freed to prevent a memory leak.  The CSV is output
 * without additional space around the commas.
 *
 * @param names sequence of names to convert
 * @return CSV formatted sequence of names
 */
inline unique_cstr to_csv(const std::vector<std::string>& names) {
  std::stringstream ss;
  for (size_t i = 0; i < names.size(); ++i) {
    if (i > 0)
      ss << ',';
    ss << names[i];
  }
  return make_unique_cstr(ss.str());
}

}  // namespace bridgestan
#endif

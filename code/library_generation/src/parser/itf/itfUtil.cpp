#include "itfUtil.h"

#include "string.h"

namespace itf {

bool itfStrCmp(const char* s1, const char* s2) {
  if (s1 && s2) {
    return strcmp(s1, s2) == 0;
  } else if (!s1 && !s2) {
    return true;
  } else
    return false;
}

}  // namespace itf

#pragma once

#include <cstdint>

namespace batch_uplink {

// millis() は約49.7日で一周するので、時刻同士の大小は差の符号で比べる。
// a と b の間隔が2^31ms(約24.8日)未満であることが前提。
inline bool millisBefore(uint32_t a, uint32_t b) {
  return static_cast<int32_t>(a - b) < 0;
}

}  // namespace batch_uplink

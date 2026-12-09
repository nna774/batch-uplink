#pragma once

#include <cstdint>

namespace batch_uplink {

// WiFiClientSecure::setHandshakeTimeout() は秒を取る(内部で1000倍する)ので、
// ミリ秒指定を切り上げて秒に直す。0秒は即時タイムアウトになるため最低1秒。
inline unsigned long handshakeTimeoutSeconds(uint32_t ms) {
  uint32_t s = ms / 1000 + (ms % 1000 ? 1 : 0);
  return s ? s : 1;
}

}  // namespace batch_uplink

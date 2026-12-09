// setHandshakeTimeout() へ渡す秒数変換のテスト。

#include <cstdint>
#include <cstdio>

#include "HandshakeTimeout.h"

using batch_uplink::handshakeTimeoutSeconds;

static int gFailures = 0;

static void check(const char* name, bool ok) {
  printf("%s %s\n", ok ? "ok  " : "FAIL", name);
  if (!ok) ++gFailures;
}

int main() {
  check("既定3000msは3秒", handshakeTimeoutSeconds(3000) == 3);
  check("端数は切り上げ", handshakeTimeoutSeconds(3001) == 4);
  check("1秒未満は1秒", handshakeTimeoutSeconds(1) == 1);
  check("0msでも即時タイムアウトにしない", handshakeTimeoutSeconds(0) == 1);
  check("上限付近で溢れない", handshakeTimeoutSeconds(UINT32_MAX) == 4294968);

  printf("\n%s (%d failure%s)\n", gFailures ? "FAILED" : "PASSED", gFailures,
         gFailures == 1 ? "" : "s");
  return gFailures ? 1 : 0;
}

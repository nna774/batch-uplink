// millis() の一周をまたぐ時刻比較のテスト。

#include <cstdint>
#include <cstdio>

#include "MillisClock.h"

using batch_uplink::millisBefore;

static int gFailures = 0;

static void check(const char* name, bool ok) {
  printf("%s %s\n", ok ? "ok  " : "FAIL", name);
  if (!ok) ++gFailures;
}

int main() {
  check("期限前", millisBefore(1000, 2000));
  check("期限後", !millisBefore(2000, 1000));
  check("期限ちょうどは到達扱い", !millisBefore(1000, 1000));

  // 成功直後に一周直前の now が期限に入り、その後 millis() が0付近へ戻った状態。
  check("期限が一周直前・nowが一周後なら到達", !millisBefore(0x00000010u, 0xFFFFFF00u));

  // 一周直前に now + backoff が溢れて期限が小さな値になった状態。
  check("期限だけ一周済みならまだ期限前", millisBefore(0xFFFFFF00u, 0x0000EA00u));
  check("両方一周済みでも期限前", millisBefore(0x00001000u, 0x0000EA00u));

  // バックオフ上限60秒が一周をまたぐ場合。
  check("60秒バックオフが一周をまたいで期限前", millisBefore(0xFFFFFFFFu, 0xFFFFFFFFu + 60000u));
  check("60秒バックオフが一周をまたいで到達", !millisBefore(0xFFFFFFFFu + 60000u, 0xFFFFFFFFu + 60000u));

  printf("\n%s (%d failure%s)\n", gFailures ? "FAILED" : "PASSED", gFailures,
         gFailures == 1 ? "" : "s");
  return gFailures ? 1 : 0;
}

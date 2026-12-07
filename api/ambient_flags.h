/*
 *  Copyright 2026 Ambient.ai. All Rights Reserved.
 */

#ifndef API_AMBIENT_FLAGS_H_
#define API_AMBIENT_FLAGS_H_

#include <atomic>

namespace webrtc {

// Process-wide switches set by the embedding application before any
// PeerConnection exists. Header-only so no build file changes are needed.
struct AmbientFlags {
  // Transceiver pruning at stable, no legacy stats sweeps, and the
  // same-thread fast path for zero-argument proxy calls.
  static void SetMessageExecutionOptimization(bool enabled) {
    Flag().store(enabled, std::memory_order_relaxed);
  }
  static bool MessageExecutionOptimization() {
    return Flag().load(std::memory_order_relaxed);
  }

  // ICE, Invoke and proxy-call handlers clear only their own thread's queue
  // when destroyed instead of locking every thread's queue, and Send waits on
  // an Event. Off by default; independent of MessageExecutionOptimization.
  static void SetLocalQueueClear(bool enabled) {
    LocalQueueClearFlag().store(enabled, std::memory_order_relaxed);
  }
  static bool LocalQueueClear() {
    return LocalQueueClearFlag().load(std::memory_order_relaxed);
  }

 private:
  static std::atomic<bool>& Flag() {
    static std::atomic<bool> f{false};
    return f;
  }
  static std::atomic<bool>& LocalQueueClearFlag() {
    static std::atomic<bool> f{false};
    return f;
  }
};

}  // namespace webrtc

#endif  // API_AMBIENT_FLAGS_H_

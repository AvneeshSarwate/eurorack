// Browser port of Plaits: mono resampler from the engine's fixed 48 kHz to the
// host rate. Windowed-sinc (Kaiser), 32 taps, 1024-phase table with linear
// interpolation between phases. At 48 kHz it is a plain FIFO.

#ifndef PLAITS_BROWSER_RESAMPLER_H_
#define PLAITS_BROWSER_RESAMPLER_H_

#include <math.h>
#include <stddef.h>

#include <vector>

namespace plaits_browser {

class Resampler {
 public:
  static const int kHalfTaps = 16;
  static const int kTaps = 2 * kHalfTaps;
  static const int kPhases = 1024;

  void Init(double in_rate, double out_rate) {
    passthrough_ = fabs(in_rate - out_rate) < 1e-6;
    step_ = in_rate / out_rate;
    buffer_.assign(passthrough_ ? 0 : kTaps, 0.0f);
    // The first output sits kHalfTaps samples into the history so that the
    // kernel never reads before the start of the buffer.
    position_ = passthrough_ ? 0.0 : kHalfTaps - 1;
    if (passthrough_) return;

    // Cutoff relative to the input Nyquist: below the output Nyquist when
    // downsampling, a little under the input Nyquist when upsampling.
    const double cutoff = 0.92 * (out_rate < in_rate ? out_rate / in_rate : 1.0);
    const double beta = 8.0;
    table_.assign((kPhases + 1) * kTaps, 0.0f);
    for (int phase = 0; phase <= kPhases; ++phase) {
      const double frac = static_cast<double>(phase) / kPhases;
      double sum = 0.0;
      for (int t = 0; t < kTaps; ++t) {
        // Tap t multiplies input sample (floor(pos) - kHalfTaps + 1 + t).
        const double x = (t - kHalfTaps + 1) - frac;
        const double w = Kaiser(x / kHalfTaps, beta);
        const double arg = M_PI * cutoff * x;
        const double sinc = fabs(arg) < 1e-9 ? 1.0 : sin(arg) / arg;
        const double h = cutoff * sinc * w;
        table_[phase * kTaps + t] = static_cast<float>(h);
        sum += h;
      }
      // Unity DC gain for every phase.
      for (int t = 0; t < kTaps; ++t) {
        table_[phase * kTaps + t] = static_cast<float>(table_[phase * kTaps + t] / sum);
      }
    }
  }

  bool NeedsInput() const {
    const double last_needed = passthrough_ ? position_
        : floor(position_) + kHalfTaps;
    return last_needed >= static_cast<double>(buffer_.size());
  }

  void Push(const float* in, size_t size) {
    buffer_.insert(buffer_.end(), in, in + size);
  }

  float Pop() {
    float y;
    if (passthrough_) {
      y = buffer_[static_cast<size_t>(position_)];
      position_ += 1.0;
    } else {
      const double base = floor(position_);
      const double frac = position_ - base;
      const double phase_f = frac * kPhases;
      const int phase = static_cast<int>(phase_f);
      const float mix = static_cast<float>(phase_f - phase);
      const float* a = &table_[phase * kTaps];
      const float* b = a + kTaps;
      const float* x = &buffer_[static_cast<size_t>(base) - kHalfTaps + 1];
      float acc = 0.0f;
      for (int t = 0; t < kTaps; ++t) {
        acc += x[t] * (a[t] + (b[t] - a[t]) * mix);
      }
      y = acc;
      position_ += step_;
    }
    Compact();
    return y;
  }

 private:
  static double Bessel0(double x) {
    double sum = 1.0, term = 1.0;
    for (int k = 1; k < 30; ++k) {
      term *= (x / (2.0 * k)) * (x / (2.0 * k));
      sum += term;
    }
    return sum;
  }

  static double Kaiser(double x, double beta) {
    if (x <= -1.0 || x >= 1.0) return 0.0;
    return Bessel0(beta * sqrt(1.0 - x * x)) / Bessel0(beta);
  }

  // Drop consumed history once it grows, keeping what the kernel still reads.
  void Compact() {
    const size_t keep_from = passthrough_
        ? static_cast<size_t>(position_)
        : static_cast<size_t>(floor(position_)) + 1 - kHalfTaps;
    if (keep_from >= 2048) {
      buffer_.erase(buffer_.begin(), buffer_.begin() + keep_from);
      position_ -= static_cast<double>(keep_from);
    }
  }

  bool passthrough_ = true;
  double step_ = 1.0;
  double position_ = 0.0;
  std::vector<float> buffer_;
  std::vector<float> table_;
};

}  // namespace plaits_browser

#endif  // PLAITS_BROWSER_RESAMPLER_H_

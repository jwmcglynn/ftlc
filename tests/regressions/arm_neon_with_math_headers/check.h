// arm_neon.h declares float32_t as float; std::float32_t of <stdfloat> stays a type of its own.
#include <arm_neon.h>

template <class T, class U> constexpr bool same = false;
template <class T> constexpr bool same<T, T> = true;

static_assert(same<float32_t, float> && same<::float64_t, double> && same<::float16_t, _Float16>);
static_assert(same<decltype(vgetq_lane_f32(float32x4_t{}, 0)), float>);

inline float32_t sum(float32x4_t v) { return vaddvq_f32(v); }

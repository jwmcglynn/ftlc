// Calls through addresses that dlsym and the system gave, passing and returning classes by value as Apple's arm64 does.
#if defined(__APPLE__)
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
extern "C" __attribute__((import_module("/usr/lib/libSystem.B.dylib"), import_name("dlsym"))) void* system_dlsym(void*, const char*);
static void* const everywhere = (void*)-2;
struct Range { unsigned long at, length; };
struct Point { double x, y; };
struct Rect { Point origin, size; };
struct Floats { float r, g, b; };
struct Small { short a; char b, c; };
struct Empty {};
struct Based : Empty { double x, y, z; };
struct Assigned {
  double x, y;
  Assigned& operator=(const Assigned& o) { x = o.x, y = o.y; return *this; }
};
struct Owner {
  int* count;
  Owner(int* c) : count(c) { ++*count; }
  Owner(const Owner& o) : count(o.count) { ++*count; }
  ~Owner() { --*count; }
};
static int failed;
#define CHECK(x) ((x) ? (void)0 : (void)(printf("line %d: %s\n", __LINE__, #x), failed = 1))
template <class F> static F* find(const char* name) { return reinterpret_cast<F*>(system_dlsym(everywhere, name)); }
extern "C" __attribute__((import_module("/System/Library/Frameworks/CoreGraphics.framework/CoreGraphics"), import_name("CGMainDisplayID"))) unsigned CGMainDisplayID();
struct Transform { double a, b, c, d, tx, ty; };
struct DivResult { int quot, rem; };
struct LongDivResult { long quot, rem; };
int main(int argc, char**) {
  if (argc > 5) CGMainDisplayID();
  // through a pointer to a function of another type, as Apple's metal-cpp sends messages
  auto plain = reinterpret_cast<void (*)()>(system_dlsym(everywhere, "labs"));
  CHECK(reinterpret_cast<long (*)(long)>(plain)(-5) == 5);
  plain = reinterpret_cast<void (*)()>(system_dlsym(everywhere, "CGAffineTransformMakeTranslation"));
  CHECK(reinterpret_cast<Transform (*)(double, double)>(plain)(3, 4).ty == 4);
  // two general registers in and out
  CHECK(find<LongDivResult(long, long)>("ldiv")(47, 10).rem == 7);
  CHECK(find<DivResult(int, int)>("div")(-47, 10).quot == -4);
  // four doubles as an argument and as a result, and two after another
  auto inset = find<Rect(Rect, double, double)>("CGRectInset");
  Rect r = inset({{1, 2}, {30, 40}}, 5, 6);
  CHECK(r.origin.x == 6 && r.origin.y == 8 && r.size.x == 20 && r.size.y == 28);
  auto both = find<Rect(Rect, Rect)>("CGRectUnion");
  r = both({{0, 0}, {2, 3}}, {{10, 20}, {1, 2}});
  CHECK(r.origin.x == 0 && r.size.x == 11 && r.size.y == 22);
  CHECK(find<bool(Rect, Point)>("CGRectContainsPoint")({{0, 0}, {2, 3}}, {1, 1}));
  CHECK(!find<bool(Rect, Point)>("CGRectContainsPoint")({{0, 0}, {2, 3}}, {5, 1}));
  // six doubles: by address in, through x8 out
  Transform t = find<Transform(double, double)>("CGAffineTransformMakeScale")(2, 3);
  CHECK(t.a == 2 && t.d == 3 && t.tx == 0);
  t = find<Transform(Transform, double, double)>("CGAffineTransformTranslate")(t, 10, 20);
  CHECK(t.tx == 20 && t.ty == 60);
  Point p = find<Point(Point, Transform)>("CGPointApplyAffineTransform")({1, 1}, t);
  CHECK(p.x == 22 && p.y == 63);
  // the two halves of a class behind other arguments
  using Data = const void*;
  Data d = find<Data(Data, const char*, long)>("CFDataCreate")(nullptr, "hello world", 11);
  char out[8] = {};
  find<void(Data, Range, char*)>("CFDataGetBytes")(d, {6, 5}, out);
  CHECK(out[0] == 'w' && out[4] == 'd' && out[5] == 0);
  find<void(Data)>("CFRelease")(d);
  // one floating-point register per part, also of three floats, behind an empty base and with an operator= of its own
  CHECK(find<float(Floats)>("fmaf")({2, 3, 4}) == 10);
  Based based;
  based.x = 2, based.y = 3, based.z = 5;
  CHECK(find<double(Based)>("fma")(based) == 11);
  CHECK(find<double(Assigned)>("pow")({2, 5}) == 32);
  // small members in one general register
  CHECK(find<int(Small)>("abs")({1, 2, 0}) == 0x20001);
  // a class with a copy constructor goes as the address of a copy, which the caller destroys
  int count = 0, *held = nullptr;
  {
    Owner owner(&count);
    find<void*(void*, Owner, unsigned long)>("memcpy")(&held, owner, sizeof held);
    CHECK(count == 1);
  }
  CHECK(held == &count && count == 0);
  // more arguments than registers: Apple packs the small ones on the stack
  static const unsigned char pixels[4] = {};
  using Ref = const void*;
  Ref from = find<Ref(void*, const void*, unsigned long, void*)>("CGDataProviderCreateWithData")(nullptr, pixels, 4, nullptr);
  Ref space = find<Ref()>("CGColorSpaceCreateDeviceGray")();
  auto make = find<Ref(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, Ref, unsigned, Ref, const double*, bool, int)>("CGImageCreate");
  Ref image = make(2, 2, 8, 8, 2, space, 0, from, nullptr, true, 3);
  CHECK(image && find<bool(Ref)>("CGImageGetShouldInterpolate")(image) && find<int(Ref)>("CGImageGetRenderingIntent")(image) == 3);
  return failed;
}
#else
int main() { return 0; }
#endif

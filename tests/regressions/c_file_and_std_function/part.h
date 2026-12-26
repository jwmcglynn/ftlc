#ifdef __cplusplus
extern "C" {
#endif
enum Color { Red, Green };
struct Point { int x; };
int c_color(enum Color c);
int c_read(const struct Point* p);
typedef int (*color_fn)(enum Color);
color_fn c_get(void);
#ifdef __cplusplus
}
#endif

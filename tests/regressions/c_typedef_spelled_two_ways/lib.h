// One C file spells "Byte" in another way. The files that read this header took "Conf" as their own because of that, but
// "Library", which has no declaration before its definition, from the first file.
typedef struct Conf Conf;
typedef struct Win Win;
typedef unsigned char Byte;
typedef const Byte* (*GetString)(unsigned);
struct Conf { int major; Win* share; };
struct Win { Conf conf; GetString get; };
struct Library { struct { Conf conf; } hints; Win* first; };
extern struct Library lib;
void init(void);

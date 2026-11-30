/* Instantiates the stb single-header implementations for texpack:
   stb_image (PNG decode) and stb_image_write (PNG encode). Both are
   used in no-stdio mode — texpack feeds bytes in and out itself. */

#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_NO_STDIO
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STBI_WRITE_NO_STDIO
#include "stb_image_write.h"

/* Prototype guard for `src/stb.zig`. Zig 0.17 removed `@cImport`, so
   texpack declares the stb entry points it calls by hand. Each assignment
   below restates one of those declarations in C: if a vendored-header
   bump changes a signature, this file stops compiling instead of the Zig
   side calling through a stale prototype. Keep in step with src/stb.zig. */
typedef void labelle_stb_write_fn(void *context, void *data, int size);
static unsigned char *(*const labelle_stb_check_load)(unsigned char const *, int, int *, int *, int *, int) = stbi_load_from_memory;
static void (*const labelle_stb_check_free)(void *) = stbi_image_free;
static int (*const labelle_stb_check_png)(labelle_stb_write_fn *, void *, int, int, int, const void *, int) = stbi_write_png_to_func;
void labelle_texpack_stb_prototype_guard(void) {
    (void)labelle_stb_check_load;
    (void)labelle_stb_check_free;
    (void)labelle_stb_check_png;
}

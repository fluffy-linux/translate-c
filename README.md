# Translate-C

A Zig package for translating C code into Zig code, intended to replace
`@cImport` and `zig translate-c`.

**This is the main branch, which tracks master branch of Zig. Other branches
track other versions of Zig.**

## Usage

### Build system

Add `translate-c` to your `build.zig.zon` with this command:

```
$ zig fetch --save git+https://codeberg.org/ziglang/translate-c
info: resolved to commit 1aa9ec052415feeaa0494190ae35a94849a24399
```

Then, within your `build.zig`, write something like this:

```zig
// An abstraction to make using translate-c as simple as possible.
const Translator = @import("translate_c").Translator;

const translate_c = b.dependency("translate_c", .{});

const t: Translator = .init(translate_c, .{
    .c_source_file = b.path("to_translate.h"),
    .target = target,
    // This is the optimization mode of the C code being translated and
    // the resulting Zig code.
    .optimize = optimize,
    // more options go here (see below)
});
// If you want, you can now call methods on `Translator` to add include paths (etc).

// Depend on the translated C code as a Zig module.
some_module.addImport("translated", t.mod);
// ...or, if you want to, just use the output file directly.
const translated_to_zig: LazyPath = t.output_file;
```

For a more complete usage, take a look at the `examples/` directory.

#### Options

```zig
/// If this name is given, the output file and the `Build.Step.Run` will be named after it.
name: ?[]const u8 = null,
/// The C source file being translated. This is typically either a header file (".h") from the
/// library in question, or a "stub" source file (perhaps from `Build.Step.WriteFiles`) which
/// contains only preprocessor directives (e.g. `#define` and `#include`).
link_libc: bool = true,
libc_file: ?std.Build.LazyPath = null,
/// Makes the translated module link to the provided system libraries, and
/// includes any corresponding library headers during translation.
link_system_libs: []const LinkSystemLib = &.{},
warnings: enum { ignore, show, @"error" } = .ignore,

/// Should libraries be imported as modules or installed.
module_libs: bool = true,
/// Should static functions be translated as pub.
pub_static: ?bool = null,
/// Should function bodies be translated.
func_bodies: ?bool = null,
/// Should literals that were expanded from macros be translated as uses of those macros.
keep_macro_literals: ?bool = null,
/// Should struct fields be default initialized.
default_init: ?bool = null,
/// Control when to treat a trailing array as a flexible array member (default: 2).
/// 0: any trailing array, 1: size [0]/[1]/[], 2: size [0]/[] (default), 3: [] only.
strict_flex_arrays: ?enum { @"0", @"1", @"2", @"3" } = null,
/// Override `char` signedness both in the C frontend and in translate-c.
char_signedness: ?std.builtin.Signedness = .unsigned,
/// Should accessors be generated for bitfields and fields of anonymous records.
accessors: ?bool = null,
/// Extra arguments passed to Aro
extra_args: []const []const u8 = &.{},
```

`char_signedness` defaults to `unsigned` for better user experience when translating headers where
`char` is primarily used in relation to strings. When translating C programs it should be set to `null`
to use the system's default signedness since changing the sign can affect program logic.

### CLI

To build `translate-c` run `zig build`:

```console
$ zig build
$ zig-out/bin/translate-c --help
Usage zig-out/bin/translate-c: [options] -- file [CC options]

...
$ cat mylib.h
#define FOO 1

struct S {
    int a;
};
int bar(struct S);
$ translate-c -fdefault-init -- mylib.h -o mylib.zig
$ cat mylib.zig
const __root = @This();
pub const __builtin = @import("c_builtins.zig");
pub const __helpers = @import("helpers.zig");

pub const struct_S = extern struct {
    a: c_int = 0,
    pub const bar = __root.bar;
};
pub extern fn bar(struct_S) c_int;

...
pub const FOO = @as(c_int, 1);
pub const S = struct_S;
```

`zig-out` will also contain the C frontend's builtin headers in `include` and
translation helpers in `lib` which must be installed alongside `bin`.

## Using --target and CC options

**Important!** When translating C code with `translate-c`, you must use the same target triple that
you will use when compiling the translated code. In addition, you must ensure that the CC options used,
if any, match the cflags used by code on the target system. Using the incorrect target or CC options
could result in `translate-c` or Zig parse failures, or subtle ABI incompatibilities when linking with C code.

Using different target:

```console
$ cat varytarget.h
long FOO = __LONG_MAX__;
$ translate-c --target=thumb-freestanding-gnu -fno-keep-macro-literals -- varytarget.h | grep FOO
pub export var FOO: c_long = 2147483647;
$ translate-c --target=x86_64-linux-gnu -fno-keep-macro-literals -- varytarget.h | grep FOO
pub export var FOO: c_long = 9223372036854775807;
```

Using different CC options:

```console
$ cat varycflags.h
enum FOO { BAR };
int do_something(enum FOO foo);
$ translate-c -- varycflags.h | grep -B1 do_something
pub const enum_FOO = c_uint;
pub extern fn do_something(foo: enum_FOO) c_int;
$ translate-c -- varycflags.h -fshort-enums | grep -B1 do_something
pub const enum_FOO = u8;
pub extern fn do_something(foo: enum_FOO) c_int;
```

## Translation failures

Some C constructs like token-pasting macros cannot be translated to Zig and others like goto have not been implemented yet.
Translate-c employs demotion to allow translation to continue in the face of non-translatable entities.

Demotion comes in three varieties - `opaque`, `extern`, and `@compileError`. C structs and unions
that cannot be translated correctly will be translated as `opaque{}`. Functions that contain
opaque types or code constructs that cannot be translated will be demoted to extern declarations.
Thus, non-translatable types can still be used as pointers, and non-translatable functions can be
called so long as the linker is aware of the compiled function.

`@compileError` is used when top-level definitions (global variables, function prototypes, macros)
cannot be translated or demoted. Since Zig uses lazy analysis for top-level declarations,
untranslatable entities will not cause a compile error in your code unless you actually use them.

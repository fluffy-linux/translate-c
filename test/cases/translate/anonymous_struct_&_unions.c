typedef struct {
    union {
        char x;
        struct { int y; };
    };
} outer;
void foo(outer *x) { x->y = x->x; }

// translate
// args = -fdefault-init
//
// const struct_unnamed_2 = extern struct {
//     y: c_int = 0,
// };
// const union_unnamed_1 = extern union {
//     x: c_char,
//     __unnamed_0: struct_unnamed_2,
// };
// pub const outer = extern struct {
//     __unnamed_0: union_unnamed_1 = __helpers.zeroes(union_unnamed_1),
//     pub inline fn x(_self: anytype) @TypeOf(&_self.__unnamed_0.x) {
//         return &_self.__unnamed_0.x;
//     }
//     pub inline fn y(_self: anytype) @TypeOf(&_self.__unnamed_0.__unnamed_0.y) {
//         return &_self.__unnamed_0.__unnamed_0.y;
//     }
//     pub const foo = __root.foo;
// };
// pub export fn foo(arg_x: [*c]outer) void {
//     var x = arg_x;
//     _ = &x;
//     x.*.__unnamed_0.__unnamed_0.y = x.*.__unnamed_0.x;
// }

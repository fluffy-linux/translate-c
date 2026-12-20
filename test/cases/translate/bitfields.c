struct Foo {
    int a;
    int : 2;
    int : 2;
    int b: 2;
    struct {
        int aa;
        int : 2;
        int : 2;
        int bb: 2;
        struct {
            int aaa;
            int : 2;
            int : 2;
            int bbb: 2;
        };
    };
};
void foo(struct Foo *s) {
    int a = 6;
    s->a = 1;
    s->b = a;
    s->aa = 1;
    s->bb += a;
    s->aaa = 1;
    s->bbb = 1;
}
void bar(void) {
    struct Foo a = {};
}

// translate
// 
// const struct_unnamed_2 = extern struct {
//     aaa: c_int,
//     __bitfield_0: bitpack struct(u32) {
//         __padding_0: u2 = 0,
//         __padding_1: u2 = 0,
//         bbb: i2,
//         _: u30 = 0,
//     },
// };
// const struct_unnamed_1 = extern struct {
//     aa: c_int,
//     __bitfield_0: bitpack struct(u32) {
//         __padding_0: u2 = 0,
//         __padding_1: u2 = 0,
//         bb: i2,
//         _: u30 = 0,
//     },
//     __unnamed_0: struct_unnamed_2,
// };
// pub const struct_Foo = extern struct {
//     a: c_int,
//     __bitfield_0: bitpack struct(u32) {
//         __padding_0: u2 = 0,
//         __padding_1: u2 = 0,
//         b: i2,
//         _: u30 = 0,
//     },
//     __unnamed_0: struct_unnamed_1,
//     pub inline fn b(_self: anytype) @TypeOf(&_self.__bitfield_0.b) {
//         return &_self.__bitfield_0.b;
//     }
//     pub inline fn aa(_self: anytype) @TypeOf(&_self.__unnamed_0.aa) {
//         return &_self.__unnamed_0.aa;
//     }
//     pub inline fn bb(_self: anytype) @TypeOf(&_self.__unnamed_0.__bitfield_0.bb) {
//         return &_self.__unnamed_0.__bitfield_0.bb;
//     }
//     pub inline fn aaa(_self: anytype) @TypeOf(&_self.__unnamed_0.__unnamed_0.aaa) {
//         return &_self.__unnamed_0.__unnamed_0.aaa;
//     }
//     pub inline fn bbb(_self: anytype) @TypeOf(&_self.__unnamed_0.__unnamed_0.__bitfield_0.bbb) {
//         return &_self.__unnamed_0.__unnamed_0.__bitfield_0.bbb;
//     }
//     pub const foo = __root.foo;
// };
// pub export fn foo(arg_s: [*c]struct_Foo) void {
//     var s = arg_s;
//     _ = &s;
//     var a: c_int = 6;
//     _ = &a;
//     s.*.a = 1;
//     s.*.__bitfield_0.b = @truncate(a);
//     s.*.__unnamed_0.aa = 1;
//     {
//         const ref = &s.*.__unnamed_0.__bitfield_0.bb;
//         ref.* = @truncate(ref.* + a);
//     }
//     s.*.__unnamed_0.__unnamed_0.aaa = 1;
//     s.*.__unnamed_0.__unnamed_0.__bitfield_0.bbb = @truncate(1);
// }
//
// :29:20: warning: TODO bitfield init
// pub export fn bar() void {
//     const a = if (true) @compileError("unable to resolve var init expr");
//     _ = &a;
// }

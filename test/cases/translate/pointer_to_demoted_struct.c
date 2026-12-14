struct Foo {
    _Atomic int a;
};
struct Bar {
    struct Foo *foo;
};

// translate
//
// pub const struct_Foo = opaque {};
// 
// pub const struct_Bar = extern struct {
//     foo: ?*struct_Foo,
// };

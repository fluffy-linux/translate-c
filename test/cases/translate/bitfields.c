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

// translate
// 
// const struct_unnamed_2 = extern struct {
//     aaa: c_int,
//     bitfield_0: bitpack struct(u32) {
//         __padding_0: u2 = 0,
//         __padding_1: u2 = 0,
//         bbb: i2,
//         _: u30 = 0,
//     },
// };
// const struct_unnamed_1 = extern struct {
//     aa: c_int,
//     bitfield_0: bitpack struct(u32) {
//         __padding_0: u2 = 0,
//         __padding_1: u2 = 0,
//         bb: i2,
//         _: u30 = 0,
//     },
//     unnamed_0: struct_unnamed_2,
// };
// pub const struct_Foo = extern struct {
//     a: c_int,
//     bitfield_0: bitpack struct(u32) {
//         __padding_0: u2 = 0,
//         __padding_1: u2 = 0,
//         b: i2,
//         _: u30 = 0,
//     },
//     unnamed_0: struct_unnamed_1,
// };

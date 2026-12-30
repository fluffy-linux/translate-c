struct a {
    struct { int x; };
};
struct b {
    struct { int y; };
};

// translate
// args = -fdefault-init
//
// const struct_unnamed_1 = extern struct {
//     x: c_int = 0,
// };
// pub const struct_a = extern struct {
//     __unnamed_0: struct_unnamed_1 = __helpers.zeroes(struct_unnamed_1),
//     pub inline fn x(_self: anytype) @TypeOf(&_self.__unnamed_0.x) {
//         return &_self.__unnamed_0.x;
//     }
// };
// const struct_unnamed_2 = extern struct {
//     y: c_int = 0,
// };
// pub const struct_b = extern struct {
//     __unnamed_0: struct_unnamed_2 = __helpers.zeroes(struct_unnamed_2),
//     pub inline fn y(_self: anytype) @TypeOf(&_self.__unnamed_0.y) {
//         return &_self.__unnamed_0.y;
//     }
// };

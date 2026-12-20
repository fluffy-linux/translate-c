#define SUFFIXED(x) x##_suffix

struct my_struct {
  union {
    int SUFFIXED(internal);
    double d;
  };
};

int my_func(const struct my_struct* s) {
    return s->SUFFIXED(internal);
}

// translate
// args = -fdefault-init
//
// const union_unnamed_1 = extern union {
//     internal_suffix: c_int,
//     d: f64,
// };
// pub const struct_my_struct = extern struct {
//     __unnamed_0: union_unnamed_1 = __helpers.zeroes(union_unnamed_1),
//     pub inline fn internal_suffix(_self: anytype) @TypeOf(&_self.__unnamed_0.internal_suffix) {
//         return &_self.__unnamed_0.internal_suffix;
//     }
//     pub inline fn d(_self: anytype) @TypeOf(&_self.__unnamed_0.d) {
//         return &_self.__unnamed_0.d;
//     }
//     pub const my_func = __root.my_func;
//     pub const func = __root.my_func;
// };
// pub export fn my_func(arg_s: [*c]const struct_my_struct) c_int {
//     var s = arg_s;
//     _ = &s;
//     return s.*.__unnamed_0.internal_suffix;
// }

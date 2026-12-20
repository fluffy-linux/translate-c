typedef struct NAMED
{
    long name;
} NAMED;

typedef struct ONENAMEWITHSTRUCT
{
    NAMED;
    long b;
} ONENAMEWITHSTRUCT;

// translate
// target=native-windows-msvc
// args = -fdefault-init
//
// pub const struct_NAMED = extern struct {
//     name: c_long = 0,
// };
// pub const NAMED = struct_NAMED;
// pub const struct_ONENAMEWITHSTRUCT = extern struct {
//     __unnamed_0: NAMED = __helpers.zeroes(NAMED),
//     b: c_long = 0,
//     pub inline fn name(_self: anytype) @TypeOf(&_self.__unnamed_0.name) {
//         return &_self.__unnamed_0.name;
//     }
// };
// pub const ONENAMEWITHSTRUCT = struct_ONENAMEWITHSTRUCT;

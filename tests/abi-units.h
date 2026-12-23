struct abi_pair { long a; short b; unsigned char c; };
struct abi_bits { unsigned int a:3; unsigned int b:5; };
struct abi_pair abi_transform(struct abi_pair, long);
long abi_variadic(int count, ...);
unsigned abi_bits_value(struct abi_bits);

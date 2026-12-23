/* source: libs/petari/src/Runtime/__init_cpp_exceptions.cpp; it reads the small data base in r2 with one line of assembly */
extern "C" {
typedef struct __eti_init_info __eti_init_info;

extern __eti_init_info _eti_init_info[];
extern int fragmentID; /* -2 = not registered */

int __register_fragment(const __eti_init_info *info, char *toc);
void __unregister_fragment(int id);

void __init_cpp_exceptions(void) {
    if (fragmentID == -2) {
        register char *toc;
        asm {
            mr toc,r2
        }

        fragmentID = __register_fragment(_eti_init_info, (char *)toc);
    }
}

void __fini_cpp_exceptions(void) {
    if (fragmentID != -2) {
        __unregister_fragment(fragmentID);
        fragmentID = -2;
    }
}
}

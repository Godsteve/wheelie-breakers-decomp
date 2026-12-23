/* source: libs/petari/src/Runtime/__init_cpp_exceptions.cpp */
extern int fragmentID; /* -2 = not registered */

void __unregister_fragment(int id);

/* Removes the exception tables of the program again at its end. */
void __fini_cpp_exceptions(void) {
    if (fragmentID != -2) {
        __unregister_fragment(fragmentID);
        fragmentID = -2;
    }
}

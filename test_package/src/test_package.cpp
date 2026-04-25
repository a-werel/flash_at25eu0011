#include <ne/IExample.h>

template <typename T>
void ignore(const T&) {}   // suppresses "unused variable" warning

int main() {
    ne::IExample *p = nullptr;
    ignore(p);
    
    return 0;
}

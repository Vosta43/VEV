#include "vev.h"

int main() {
    auto instance = vev::createInstance();

    vkDestroyInstance(instance, nullptr);
    return 0;
}

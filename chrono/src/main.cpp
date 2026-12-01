#include <chrono>
#include <iostream>
#include <thread>
#include "chrono.hpp"


int main()
{
    chrono c = chrono();
    c._start();
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    c._end();
    c.showTime();
    std::cout << "helloworrld\n";
    return 0;
}

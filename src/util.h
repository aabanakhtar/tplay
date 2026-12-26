#ifndef UTIL_H
#define UTIL_H

#include <string>


namespace TPlayUtils {

    // upto 596,523 hours max supported (pls dont break)
void secToMMHHSS(std::int32_t seconds, int& h, int& m, int& s) {
    h = seconds / 3600;
    m = (seconds % 3600) / 60;
    s = (seconds) % 60; 
}


}


#endif
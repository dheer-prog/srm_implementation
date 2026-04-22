 // Instead of log(r.size / delta)
// = log(r.size * 6 * i * i)
// = log(r.size) + log(6) + 2*log(i)
// All terms are now normal sized numbers!
#include<math.h>
#include "datatypes.h"
#include<stdio.h> 
float delta_log(int out_h, int out_w) {
    float i = (float)out_h * (float)out_w;
    // log(1/denom) = -log(denom) = -(log(6) + 2*log(i))
    return -(logf(6.0f) + 2.0f * logf(i));
}

float br(int out_h, int out_w, struct region r, int Q) {
    // log(r.size / delta) = log(r.size) - log(delta)
    //                     = log(r. ) + log(1/delta)
    //                     = log(r.size) - delta_log  (since delta_log = log(delta))
    float log_term = logf((float)r.size) - delta_log(out_h, out_w);
    float denom = 2.0f * (float)Q * (float)r.size;
    return 256.0f * sqrtf(log_term / denom);
}
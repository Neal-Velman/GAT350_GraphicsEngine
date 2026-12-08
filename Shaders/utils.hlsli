#pragma once

// generate a pseudo-random value in the range [0, 1) from a 2D coordinate
float Random(float2 p)
{
    // expand the input to three components and scramble the values.
    float3 p3 = frac(float3(p.xyx) * 0.1031);
 
    // mix the components to reduce repeating patterns.
    p3 += dot(p3, p3.yzx + 33.33);
 
    // combine the components and return the fractional part.
    return frac((p3.x + p3.y) * p3.z);
}
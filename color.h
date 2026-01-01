#ifndef COLOUR_1233
#define COLOUR_1233

#include "vec3.h"
#include "interval.h"
using color = vector;
double gamma_inversr ( const double & col)
{
    if ( col > 0)
    {
        return std::sqrt(col);
    }
    return 0;
}
void write_color( const color& pixel_color) {
    double r = pixel_color.x();
    double g = pixel_color.y();
    double b = pixel_color.z();

    // Translate the [0,1] component values to the byte range [0,255].
    r = gamma_inversr(r);
    g = gamma_inversr(g);
    b = gamma_inversr(b);
    static interval intesiy( 0.0000 , 0.99999); 
    int rbyte = int(256 * intesiy.clamp(r));
    int gbyte = int(256 * intesiy.clamp(g));
    int bbyte = int(256 * intesiy.clamp(b));

    // Write out the pixel color components.
    std::cout << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';

}
#endif
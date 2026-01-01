#ifndef INTERVAL_12345
#define INTERVAL_12345

#include <cmath>
class interval
{
private:
public:
    double min , max;
    
    interval( double min = -INFINITY, double max = INFINITY) : min (min) , max (max){};


    double size () { return max - min;}
    
    bool contains ( double x) { return ( (min <= x) && (max >= x));}
    bool srround ( double x) { return ( (min < x) && (max > x));}

    double clamp (double x)
    {
        if  ( x < min ) return min;
        else if ( x > max) return max;
        return x;
    }

    static const interval empty, universe;

};


const interval interval :: empty = interval( );
const interval interval :: universe = interval( );

#endif
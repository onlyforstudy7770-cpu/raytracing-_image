#ifndef RAY_1234
#define RAY_1234

#include "vec3.h"

class rey
{
private:
    point3 ori;
    vector dir;
public:
    rey() {};
    rey( const point3& origin , const vector& direction) : ori(origin) , dir(direction) {}

    const point3 & origin() const
    { return ori;}
    const point3 & direction() const
    { return dir;}

    const point3 at ( const double t) const
    {
        return ori + dir * t ;
    }
};






#endif
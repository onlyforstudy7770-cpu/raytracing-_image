#ifndef HITTABLE_1234
#define HITTABLE_1234
#include "interval.h"
#include "rey.h"
// #include "metrial.h"
#include <memory>      

using std::shared_ptr;

class material;
class hit_record 
{
    public:

    point3 point;
    vector normal;
    shared_ptr < material> mat;
    double t;
    bool front_face ;
    void set_face_normal (const rey& r , const vector& outwards_normal)
    {
        front_face = dot(r.direction() , outwards_normal) < 0;
        normal = front_face == true ? outwards_normal : -1*(outwards_normal);
    }
};

class hittable {
  public:
    virtual ~hittable() = default;

    virtual bool hit(const rey& r, interval ray_t, hit_record& rec) const = 0;
};

#endif
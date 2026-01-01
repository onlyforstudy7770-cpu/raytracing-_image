#ifndef SPHERE_1234
#define SPHERE_1234

#include "hittable.h"
#include "vec3.h"
#include "rey.h"
#include "metrial.h"

class sphere : public hittable
{
    point3 center;
    double radius;
    shared_ptr< material> mat;
public:
    sphere(const point3 &center, const double radius , shared_ptr <material> mat) :
     center(center), radius(std::fmax(0 ,radius)) , mat(mat)
    {

    }

    bool hit (const rey &r, interval ray_t,hit_record &rec) const override
    {
        vector oc = center - r.origin();
        double b = -2 * dot(r.direction(), oc);
        double a = dot(r.direction(), r.direction());
        double c = dot(oc, oc) - radius * radius;
        double dicrmant = (b * b - 4 * a * c);
        
        if (dicrmant < 0)
        {
            return false;
        }

        double sqrd = std::sqrt(dicrmant);
        double root = (-b - std::sqrt(dicrmant)) / (2*a);
        if (!ray_t.srround(root))
        {
            root = (-b + std::sqrt(dicrmant)) / (2*a);
            if (!ray_t.srround(root))
            {return false;}
        }

        rec.t = root;
        rec.point =  r.at(root);
        vector outwards_normal = (rec.point - center) / radius;
        rec.set_face_normal( r , outwards_normal);
        rec.mat = mat;
        return true;
    }
};

#endif

#ifndef METRIAL_
#define METRIAL_

#include "rey.h"
#include "hittable_list.h"
#include "rtweekend.h"

class material
{
public:
    virtual ~material() {};

    virtual bool scatter(
        const rey &r_in, const hit_record &rec, color &attenuation, rey &scattered) const
    {
        return false;
    }
};

class lambertian : public material
{

    color albedo;

public:
    lambertian(const color &albedo) : albedo(albedo) {};

    bool scatter(const rey &r_in, const hit_record &rec, color &attenuation, rey &scattered)
        const override
    {
        vector scatter_direction = rec.normal + random_unit_vector();

        if (scatter_direction.vec_near_zero())
        {
            scatter_direction = rec.normal;
        }
        scattered = rey(rec.point, scatter_direction);
        attenuation = albedo;
        return true;
    }
};
class metal : public material
{
    color albedo;
    double fuzz;

public:
    metal(const color &albedo, double fuzz) : albedo(albedo), fuzz(fuzz < 1 ? fuzz : 1) {};

    bool scatter(const rey &r, const hit_record &rec, color &attrubute, rey &scattering)
        const override
    {
        vector reflected = reflected_vec(r.direction(), rec.normal);
        reflected = unit_vector(reflected) + fuzz * random_unit_vector();
        scattering = rey(rec.point, reflected);
        attrubute = albedo;
        return dot(rec.normal, scattering.direction());
    }
};

class dielectric : public material
{
    double refrective_index;

public:
    dielectric(const double &refractive_index) : refrective_index(refractive_index) {};
    bool scatter(const rey &r, const hit_record &rec, color &attrubute, rey &scattering)
        const override
    {
        attrubute = color(1, 1, 1);
        double r1 = rec.front_face ? (1.0 / refrective_index) : refrective_index;

        vector unit_dir = unit_vector(r.direction());
        vector reflected = refraction(unit_dir, rec.normal, r1);

        double cos_theta = std::fmin(dot(-unit_dir, rec.normal), 1.0);
        double sin_theta = std::sqrt(1.0 - cos_theta*cos_theta);
        bool cannot_refract = r1 * sin_theta > 1.0;
        vector direction;

        if (cannot_refract)
            direction = reflected_vec(unit_dir, rec.normal);
        else
            direction = refraction(unit_dir, rec.normal, r1);

        scattering = rey(rec.point, direction);
        return true;
    }
};
#endif
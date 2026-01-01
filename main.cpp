
#include <iostream>
#include "rtweekend.h"
#include <fstream>
#include "hittable.h"
#include "hittable_list.h"
#include "sphere.h"
#include "interval.h"
#include "camera.h"
#include "metrial.h"


int main()
{

    hittable_list world;

    auto material_ground = make_shared<lambertian>(color(0.8,0.8,0.0));
    auto material_center = make_shared<lambertian>(color(0.1,0.2,0.5));
    auto material_left = make_shared<dielectric>(1.50);
    auto material_right = make_shared<metal>(color(0.8,0.6,0.2) , 0.01);

    world.add(make_shared<sphere>(point3(0,-100.5,-2), 100  , material_ground));
    world.add(make_shared<sphere>(point3(0,0,-1), 0.5 , material_center));
    world.add(make_shared<sphere>(point3(1,0,-1), 0.5 , material_left));
    world.add(make_shared<sphere>(point3(-1,0,-1), 0.5 , material_right));

    // world.add(make_shared<sphere> (point3(0,0.4,-1) ,0.5));
    
    camera cam;

    cam.image_height = 225;
    cam.image_width = 400;
    cam.viewpoint_height = 2.0;
    cam.max_depth = 50;
    cam.sample_count = 100;
    cam.render(world);
}
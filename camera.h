#ifndef CAMERA_1234
#define CAMERA_1234
#include "interval.h"
#include "hittable_list.h"
#include "color.h"
#include "rey.h"
#include "vec3.h"
#include "metrial.h"

class camera
{
public:
    int image_width = 900;
    int image_height = 700;
    double viewpoint_height = 2.0;
    int sample_count = 10;

    int max_depth = 10;

private:
    point3 camera_center;
    point3 pixel00_loc;
    vector pixel_delta_x;
    vector pixel_delta_y;

    double pixel_sample_scale;

    void initlizer()
    {
        double aspect_ratio = double(image_width) / image_height;
        double viewpoint_width = viewpoint_height * aspect_ratio;
        double focal_lenght = 2;

        vector Viewport_y(0, -viewpoint_height, 0);
        vector Viewport_x(viewpoint_width, 0, 0);
        vector viewport_upper_left = camera_center - vector(0, 0, focal_lenght) - Viewport_x / 2 - Viewport_y / 2;
        
        pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_x + pixel_delta_y);
        camera_center = point3(0, 0, 2);


        pixel_delta_x = Viewport_x / image_width;
        pixel_delta_y = Viewport_y / image_height;

        pixel_sample_scale = 1 / sample_count;
    }

    color ray_color(const rey &r,  int depth ,const hittable &world)
    {
        if (depth <= 0)
        {
            return color(0,0,0);
        }
        hit_record rec;

        if (world.hit(r, interval(0.001, INFINITY), rec))
        {
            rey scattering;
            color atteribute;
            if ( rec.mat->scatter(r,rec , atteribute , scattering))
            return atteribute * ray_color(scattering , depth-1 , world);

            return color(0,0,0);
        }

        vector unit_vecto = unit_vector(r.direction());

        double a = 0.5 * (unit_vecto.y() + 1);

        return (1.0 - a) * color(1.0, 1.0, 1.0) + color(0.53, 0.81, 0.92)* a;
        // return (1.0-a) * color(1.0,1.0,1.0) + color(0,0,0) *a;
    }

    vector simple_square ()
    {
        return vector ( random_double() - 0.5 , random_double() - 0.5 , 0);
    }

    rey get_ray ( int i ,int j )
    {
        vector offset = simple_square();
        vector sample = pixel00_loc + ( i + offset.x())*pixel_delta_x + (j + offset.y())*pixel_delta_y;
        return  rey ( camera_center ,sample - camera_center) ;
    }
public:
    void render(const hittable &world)
    {
        initlizer();

        std::cout << "P3\n"
              << image_width << ' ' << image_height << "\n255\n";
        for (int j = 0; j < image_height; j++)
        {

            if ((image_height > 100) && (j % int((image_height) / 100)) == 0)
                std::clog << "\r" << (int(float(j) / (image_height - 1) * 100)) << '%' << std::flush;

            for (int i = 0; i < image_width; i++)
            {

                color pixel ( 0,0,0);
                for ( int sample {0} ; sample < sample_count ; sample++)
                {
                    rey r = get_ray( i ,j);
                    pixel = pixel + ray_color(r , max_depth,world);
                }

                write_color( pixel /sample_count);

                // vector pixel_center = pixel00_loc + (i * pixel_delta_x) + (j * pixel_delta_y);
                // vector ray_direction = pixel_center - camera_center;
                // rey r(camera_center, ray_direction);
                // color pixel_colour = ray_color(r, world);

                // write_color(pixel_colour / sample_count);
            }
        }
        std::clog << "\rDone.                                                  \n";
    }
};

#endif
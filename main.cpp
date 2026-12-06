#include "vec3.h"
#include "color.h"
#include "ray.h"
#include <iostream>

color ray_color(const ray& r){
    return color(0,0,0);
}

int main() {

    // Image

    auto aspect_ratio = 16.0/9.0;
    int image_width = 400;

    int image_height = int(image_width / aspect_ratio);
    image_height = (image_height < 1) ? 1 : image_height;

    // Camera 

    auto focal_length = 1.0;
    auto viewport_height = 2.0;
    auto viewport_width = viewport_height * (double(image_width)/image_height);
    auto camera_center = point3(0, 0, 0);

    // Render

    auto viewport_u = vec3(viewport_width, 0, 0);
    auto viewport_v = vec3(0, -viewport_height, 0);

    // Calculate the horizontal and vertical delta vectors from pixel to pixel. (granularity)
    auto pixel_delta_u = viewport_u / image_width;
    auto pixel_delta_v = viewport_v / image_height;

    // Calculate the location of the upper left pixel. (convert from image -> ray)
    auto viewport_upper_left = camera_center  - vec3(0, 0, focal_length) - viewport_u/2 - viewport_v/2;

    // top left pixel's center of the square
    auto pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);


    std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

    for (int j = 0; j < image_height; j++) {
        std::clog << "\rScanlines remaining: " << (image_height - j) << " " << std::flush;
        for (int i = 0; i < image_width; i++) {

            // center of our particular pixel
            auto pixel_center = pixel00_loc + (pixel_delta_u * i) + (pixel_delta_v * j);
            
            // pov of camera to pixel direction, ray
            auto ray_direction = pixel_center - camera_center; 
            ray r = {camera_center, ray_direction};
            
            color pixel_color = ray_color(r);
            write_color(std::cout, pixel_color);
        }

        
    }
    std::clog << "\rDone.                 \n";
}
#include <iostream>
#include "libppm.h"
#include <cstdint>
#include<chrono>

using namespace std;
 image_t* S1_smoothen( image_t *input_image)
{
    // TODO
    // remember to allocate space for smoothened_image. See read_ppm_file() in libppm.c for some help.
    
    //allocate space
    int width=input_image->width,height=input_image->height;
    image_t* smooth_img = new image_t;
    smooth_img->image_pixels = new uint8_t**[height];
    smooth_img->height=height;
    smooth_img->width=width;
    for(int i = 0; i < height; i++)
    {
        smooth_img->image_pixels[i] = new uint8_t*[width];
        for(int j = 0; j < width; j++)
            smooth_img->image_pixels[i][j] = new uint8_t[3]();
    }
    

    for(int i=1;i<height-1;i++){
        for(int j=1;j<width-1;j++){
            int r=0,b=0,g=0;
            for(int k=i-1;k<i+2;k++){
                for(int l=j-1;l<j+2;l++){
                    r+=input_image->image_pixels[k][l][0];
                    b+=input_image->image_pixels[k][l][1];
                    g+=input_image->image_pixels[k][l][2];
                }
            }
            smooth_img->image_pixels[i][j][0]=(r)/9;
            smooth_img->image_pixels[i][j][1]=(b)/9;
            smooth_img->image_pixels[i][j][2]=(g)/9;
        }
    }

    return smooth_img;
}
image_t* S2_find_details( image_t *input_image, image_t *smoothened_image)
{
    // TODO
    int width=input_image->width,height=input_image->height;
    image_t* details_img = new image_t;
    details_img->image_pixels = new uint8_t**[height];
    details_img->width=width;
    details_img->height=height;
    for(int i = 0; i < height; i++)
    {
        details_img->image_pixels[i] = new uint8_t*[width];
        for(int j = 0; j < width; j++)
            details_img->image_pixels[i][j] = new uint8_t[3];
    }

    for(int i=0;i<height;i++){
        for(int j=0;j<width;j++){
            details_img->image_pixels[i][j][0]=((input_image->image_pixels[i][j][0]-smoothened_image->image_pixels[i][j][0])<0)? 0:(input_image->image_pixels[i][j][0]-smoothened_image->image_pixels[i][j][0]);
            details_img->image_pixels[i][j][1]=((input_image->image_pixels[i][j][1]-smoothened_image->image_pixels[i][j][1])<0)? 0:(input_image->image_pixels[i][j][1]-smoothened_image->image_pixels[i][j][1]);
            details_img->image_pixels[i][j][2]=((input_image->image_pixels[i][j][2]-smoothened_image->image_pixels[i][j][2])<0)? 0:(input_image->image_pixels[i][j][2]-smoothened_image->image_pixels[i][j][2]);
        }
    }
    return details_img;
}
 image_t* S3_sharpen (image_t *input_image, image_t *details_image)
{
    // TODO
    int width=input_image->width,height=input_image->height;
    image_t* sharp_img = new image_t;
    sharp_img->image_pixels = new uint8_t**[height];
    sharp_img->height=height;
    sharp_img->width=width;
    for(int i = 0; i < height; i++)
    {
        sharp_img->image_pixels[i] = new uint8_t*[width];
        for(int j = 0; j < width; j++)
            sharp_img->image_pixels[i][j] = new uint8_t[3];
    }

    for(int i=0;i<height;i++){
        for(int j=0;j<width;j++){
            sharp_img->image_pixels[i][j][0]=((input_image->image_pixels[i][j][0]+details_image->image_pixels[i][j][0])>255)? 255:(input_image->image_pixels[i][j][0]+details_image->image_pixels[i][j][0]);
            sharp_img->image_pixels[i][j][1]=((input_image->image_pixels[i][j][1]+details_image->image_pixels[i][j][1])>255)? 255:(input_image->image_pixels[i][j][1]+details_image->image_pixels[i][j][1]);
            sharp_img->image_pixels[i][j][2]=((input_image->image_pixels[i][j][2]+details_image->image_pixels[i][j][2])>255)? 255:(input_image->image_pixels[i][j][2]+details_image->image_pixels[i][j][2]);
        }
    }

    return sharp_img; //TODO remove this line when adding your code
}

int main(int argc, char **argv)
{
    if(argc != 3)
    {
        std::cout << "usage: ./a.out <path-to-original-image> <path-to-transformed-image>\n\n";
        exit(0);
    }
    auto start_r = chrono::steady_clock::now();
    image_t *input_image = read_ppm_file(argv[1]);
    auto finish_r = chrono::steady_clock::now();
    chrono::duration<double> elapsed_seconds_read=finish_r - start_r;
    
    auto start = chrono::steady_clock::now();
    image_t *smoothened_image = S1_smoothen(input_image);
    auto finish = chrono::steady_clock::now();
    chrono::duration<double> elapsed_seconds_smooth=finish - start;
    
    auto start_1 = chrono::steady_clock::now();
    image_t *details_image = S2_find_details(input_image, smoothened_image);
    auto finish_1= chrono::steady_clock::now();
    chrono::duration<double> elapsed_seconds_details=finish_1 - start_1;
    
    auto start_2 = chrono::steady_clock::now();
    image_t *sharpened_image = S3_sharpen(input_image, details_image);
    auto finish_2{chrono::steady_clock::now()};
    chrono::duration<double> elapsed_seconds_sharpen=finish_2 - start_2;

    auto start_w = chrono::steady_clock::now();
    write_ppm_file(argv[2], sharpened_image);
    auto finish_w = chrono::steady_clock::now();
    chrono::duration<double> elapsed_seconds_write = finish_w - start_w;
    
    cout<<"file read : "<<elapsed_seconds_read.count()*1000<<" ms\n";
    cout<<"smooth : "<<elapsed_seconds_smooth.count()*1000<<" ms\n";
    cout<<"details : "<<elapsed_seconds_details.count()*1000<<" ms\n";
    cout<<"sharp : "<<elapsed_seconds_sharpen.count()*1000<<" ms\n";
    cout << "File write : " << elapsed_seconds_write.count() * 1000 << " ms\n";
    
    cout<< "Total time: " << (elapsed_seconds_smooth.count() + elapsed_seconds_details.count() + elapsed_seconds_sharpen.count() + elapsed_seconds_read.count()+ elapsed_seconds_write.count()) *1000<< " ms\n";
    return 0;
}

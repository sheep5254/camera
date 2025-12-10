//
// Created by oconnor on 25-11-30.
//
#include <opencv2/opencv.hpp>
#ifndef IMAGEINIT_H
#define IMAGEINIT_H

using namespace cv;
extern cv::Mat src;

int ImageInit();

void imageInit();
void imageUpdating();
void fpsInit();
void fpsUpdating();

#endif //IMAGEINIT_H

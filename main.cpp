// #include <iostream>
// #include "ImageInit.h"
//
// int main() {
//     imageInit();
//
//     int frameCount = 0;
//     do {
//         fpsInit();
//         imageUpdating();
//
//         // 检查图像是否有效
//         if (src.empty()) {
//             std::cout << "警告: 第 " << frameCount << " 帧为空！" << std::endl;
//             continue;  // 跳过无效帧
//         }
//
//
//
//         cv::imshow("src", src);
//
//         // 必须加上 waitKey，否则窗口不会显示也不会刷新
//         char key = cv::waitKey(33);  // 约30fps
//
//         // 按ESC或'q'键退出
//         if (key == 27 || key == 'q') {
//             break;
//         }
//
//         frameCount++;
//     } while (true);
//
//     return 0;
// }


#include <iostream>
#include <filesystem>
#include <chrono>
#include "ImageInit.h"
#include <opencv2/imgproc/types_c.h>
#include<opencv2/opencv.hpp>
namespace fs = std::filesystem;

int main() {
    // 创建保存图片的文件夹
    std::string save_dir = "./captured_images";
    if (!fs::exists(save_dir)) {
        fs::create_directory(save_dir);
    }

    imageInit();

    int frameCount = 0;
    int photoCount = 0;

    std::cout << "=== 相机实时显示与拍照程序 ===" << std::endl;
    std::cout << "按 's' 键拍照并保存" << std::endl;
    std::cout << "按 ESC 或 'q' 键退出" << std::endl;

    do {
        fpsInit();
        imageUpdating();  // 更新图像

        // 检查图像是否有效
        if (src.empty()) {
            std::cout << "警告: 第 " << frameCount << " 帧为空！" << std::endl;
            continue;  // 跳过无效帧
        }

        std::cout << "图像分辨率: " << src.cols << "x" << src.rows << std::endl;

        cv::imshow("src", src);

        // 处理键盘输入
        char key = cv::waitKey(33);  // 约30fps

        // 按 's' 键拍照
        if (key == 's' || key == 'S') {
            photoCount++;

            // 生成唯一的文件名（使用时间戳）
            auto now = std::chrono::system_clock::now();
            auto timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
                now.time_since_epoch()).count();

            std::string filename = save_dir + "/photo_" +
                          std::to_string(timestamp) + ".jpg";

            // 保存图像
            bool success = cv::imwrite(filename, src);
            if (success) {
                std::cout << "照片已保存: " << filename << " (" << photoCount << ")" << std::endl;

;

                // 在图像上显示保存成功的消息
                cv::Mat display_copy = src.clone();
                cv::putText(display_copy, "SAVED! Count: " + std::to_string(photoCount),
                        cv::Point(30, 60), cv::FONT_HERSHEY_SIMPLEX, 1.5,
                        cv::Scalar(0, 255, 0), 3);
                cv::imshow("src", display_copy);
                cv::waitKey(100);  // 短暂显示保存信息
            } else {
                std::cerr << "保存失败！" << std::endl;
            }
        }

        // 按ESC或'q'键退出
        if (key == 27 || key == 'q' || key == 'Q') {
            break;
        }

        frameCount++;
    } while (true);

    std::cout << "程序结束。共处理 " << frameCount << " 帧，保存 " << photoCount << " 张照片。" << std::endl;
    return 0;
}
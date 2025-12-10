// #include <opencv2/imgproc/types_c.h>
// #include <opencv2/opencv.hpp>
// #include <iostream>
// #include <fstream>
// #include <vector>
// #include <string>
//
// using namespace cv;
// using namespace std;
//
// Mat image, img_gray;
// int BOARDSIZE[2]{6, 8}; // 棋盘格每行每列角点个数
//
// int main()
// {
//     vector<vector<Point3f>> objpoints_img; // 保存棋盘格上角点的三维坐标
//     vector<Point3f> obj_world_pts; // 三维世界坐标
//     vector<vector<Point2f>> images_points; // 保存所有角点
//     vector<Point2f> img_corner_points; // 保存每张图检测到的角点
//     vector<string> images_path; // 创建容器存放读取图像路径
//
//     // 从txt文件读取图像路径
//     string txt_file_path = "/home/oconnor/CLion/CLionProjects/camera_calibration/Calibration/file_images.txt";
//
//     // 读取图像路径文件
//     ifstream file_list(txt_file_path);
//     if (!file_list.is_open()) {
//         cerr << "无法打开图像路径文件: " << txt_file_path << endl;
//         return -1;
//     }
//
//     string line;
//     while (getline(file_list, line)) {
//         if (!line.empty()) {
//             images_path.push_back(line);
//             cout << "加载图像: " << line << endl;
//         }
//     }
//     file_list.close();
//
//     cout << "共加载 " << images_path.size() << " 张图像" << endl;
//
//     // 转世界坐标系
//     for (int i = 0; i < BOARDSIZE[1]; i++) {
//         for (int j = 0; j < BOARDSIZE[0]; j++) {
//             obj_world_pts.push_back(Point3f(j, i, 0));
//         }
//     }
//
//     int valid_images = 0; // 统计有效图像数量
//
//     for (int i = 0; i < images_path.size(); i++) {
//         image = imread(images_path[i]);
//
//         // 检查图像是否成功加载
//         if (image.empty()) {
//             cerr << "无法加载图像: " << images_path[i] << endl;
//             continue;
//         }
//
//         cvtColor(image, img_gray, COLOR_BGR2GRAY);
//
//         // 检测角点
//         bool found_success = findChessboardCorners(img_gray, Size(BOARDSIZE[0], BOARDSIZE[1]),
//                                                 img_corner_points,
//                                                 CALIB_CB_ADAPTIVE_THRESH | CALIB_CB_FAST_CHECK | CALIB_CB_NORMALIZE_IMAGE);
//
//         // 显示角点
//         if (found_success) {
//             // 迭代终止条件
//             TermCriteria criteria(TermCriteria::EPS + TermCriteria::MAX_ITER, 30, 0.001);
//
//             // 进一步提取亚像素角点
//             cornerSubPix(img_gray, img_corner_points, Size(11, 11),
//                             Size(-1, -1), criteria);
//
//             // 绘制角点
//             drawChessboardCorners(image, Size(BOARDSIZE[0], BOARDSIZE[1]), img_corner_points,
//                                     found_success);
//
//             objpoints_img.push_back(obj_world_pts); // 从世界坐标系到相机坐标系
//             images_points.push_back(img_corner_points);
//
//             valid_images++;
//             cout << "成功检测角点: " << images_path[i] << endl;
//         } else {
//             cout << "未能在图像中找到角点: " << images_path[i] << endl;
//         }
//
//         imshow("image", image);
//         waitKey(200);
//     }
//
//     cout << "共有 " << valid_images << " 张图像成功检测到角点" << endl;
//
//     // 如果有效图像太少，报错退出
//     if (valid_images < 5) {
//         cerr << "错误: 有效图像数量太少 (" << valid_images << ")，至少需要5张" << endl;
//         return -1;
//     }
//
//     /*
//     计算内参和畸变系数等
//     */
//
//     Mat cameraMatrix, distCoeffs, R, T; // 内参矩阵，畸变系数，旋转量，偏移量
//     double rms = calibrateCamera(objpoints_img, images_points, img_gray.size(),
//                     cameraMatrix, distCoeffs, R, T);
//
//     cout << "重投影误差 RMS: " << rms << endl;
//     cout << "cameraMatrix:" << endl;
//     cout << cameraMatrix << endl;
//
//     cout << "*****************************" << endl;
//     cout << "distCoeffs:" << endl;
//     cout << distCoeffs << endl;
//     cout << "*****************************" << endl;
//
//     cout << "Rotation vector:" << endl;
//     cout << R << endl;
//
//     cout << "*****************************" << endl;
//     cout << "Translation vector:" << endl;
//     cout << T << endl;
//
//     // 保存标定结果
//     FileStorage fs("/home/oconnor/CLion/CLionProjects/camera_calibration/Calibration/camera_params.yml", FileStorage::WRITE);
//     fs << "camera_matrix" << cameraMatrix;
//     fs << "distortion_coeffcients" << distCoeffs;
//     fs << "reprojection_error" << rms;
//     fs.release();
//
//     /*
//     畸变图像校准 - 使用其中一张图像进行验证
//     */
//     Mat src, dst;
//     // 使用第一张成功检测角点的图像进行校正演示
//     src = imread(images_path[0]);
//     if (!src.empty()) {
//         undistort(src, dst, cameraMatrix, distCoeffs);
//
//         imshow("image_dst", dst);
//         waitKey(100);
//
//         // 保存校正后的图像
//         string corrected_path = "/home/oconnor/CLion/CLionProjects/camera_calibration/Calibration/corrected_image.jpg";
//         imwrite(corrected_path, dst);
//         cout << "校正后的图像已保存至: " << corrected_path << endl;
//     }
//
//     destroyAllWindows(); // 销毁显示窗口
//     system("pause");
//     return 0;
// }

#include <opencv2/imgproc/types_c.h>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <filesystem>

using namespace cv;
using namespace std;

Mat image, img_gray;
int BOARDSIZE[2]{6, 8}; // 棋盘格每行每列角点个数

int main()
{
    vector<vector<Point3f>> objpoints_img; // 保存棋盘格上角点的三维坐标
    vector<Point3f> obj_world_pts; // 三维世界坐标
    vector<vector<Point2f>> images_points; // 保存所有角点
    vector<Point2f> img_corner_points; // 保存每张图检测到的角点
    vector<string> images_path; // 创建容器存放读取图像路径

    // 从txt文件读取图像路径
    string txt_file_path = "/home/oconnor/CLion/CLionProjects/camera_calibration/Calibration/file_images.txt";

    // 读取图像路径文件
    ifstream file_list(txt_file_path);
    if (!file_list.is_open()) {
        cerr << "无法打开图像路径文件: " << txt_file_path << endl;
        return -1;
    }

    string line;
    while (getline(file_list, line)) {
        if (!line.empty()) {
            images_path.push_back(line);
            cout << "加载图像: " << line << endl;
        }
    }
    file_list.close();

    cout << "共加载 " << images_path.size() << " 张图像" << endl;

    // 转世界坐标系
    for (int i = 0; i < BOARDSIZE[1]; i++) {
        for (int j = 0; j < BOARDSIZE[0]; j++) {
            obj_world_pts.push_back(Point3f(j, i, 0));
        }
    }

    int valid_images = 0; // 统计有效图像数量
    Size image_size; // 存储图像尺寸
    bool first_image = true;

    for (int i = 0; i < images_path.size(); i++) {
        image = imread(images_path[i]);

        // 检查图像是否成功加载
        if (image.empty()) {
            cerr << "无法加载图像: " << images_path[i] << endl;
            continue;
        }

        // 记录第一张图像的分辨率
        if (first_image) {
            image_size = image.size();
            cout << "\n图像分辨率: " << image_size.width << "x" << image_size.height << endl;
            first_image = false;
        } else {
            // 检查所有图像分辨率是否一致
            if (image.size() != image_size) {
                cout << "警告: 图像 " << images_path[i] << " 的分辨率不同: "
                     << image.cols << "x" << image.rows << endl;
            }
        }

        cvtColor(image, img_gray, COLOR_BGR2GRAY);

        // 检测角点
        bool found_success = findChessboardCorners(img_gray, Size(BOARDSIZE[0], BOARDSIZE[1]),
                                                img_corner_points,
                                                CALIB_CB_ADAPTIVE_THRESH | CALIB_CB_FAST_CHECK | CALIB_CB_NORMALIZE_IMAGE);

        // 显示角点
        if (found_success) {
            // 迭代终止条件
            TermCriteria criteria(TermCriteria::EPS + TermCriteria::MAX_ITER, 30, 0.001);

            // 进一步提取亚像素角点
            cornerSubPix(img_gray, img_corner_points, Size(11, 11),
                            Size(-1, -1), criteria);

            // 绘制角点
            drawChessboardCorners(image, Size(BOARDSIZE[0], BOARDSIZE[1]), img_corner_points,
                                    found_success);

            objpoints_img.push_back(obj_world_pts); // 从世界坐标系到相机坐标系
            images_points.push_back(img_corner_points);

            valid_images++;
            cout << "成功检测角点: " << images_path[i] << endl;
        } else {
            cout << "未能在图像中找到角点: " << images_path[i] << endl;

            // 显示失败图像供检查
            imshow("Failed Image", image);
            waitKey(2000); // 显示2秒
            destroyWindow("Failed Image");
        }

        imshow("image", image);
        waitKey(200);
    }

    cout << "\n========================================" << endl;
    cout << "共有 " << valid_images << " 张图像成功检测到角点" << endl;
    cout << "图像分辨率: " << image_size.width << "x" << image_size.height << endl;
    cout << "棋盘格角点数: " << BOARDSIZE[0] << "x" << BOARDSIZE[1] << endl;
    cout << "========================================\n" << endl;

    // 如果有效图像太少，报错退出
    if (valid_images < 5) {
        cerr << "错误: 有效图像数量太少 (" << valid_images << ")，至少需要5张" << endl;
        return -1;
    }

    /*
    计算内参和畸变系数等
    */
    cout << "正在进行相机标定..." << endl;

    Mat cameraMatrix, distCoeffs;
    vector<Mat> rvecs, tvecs; // 改为vector以存储每张图像的旋转和平移向量

    // 使用更多标定选项以获得更稳定结果
    int calibration_flags = CALIB_FIX_K4 | CALIB_FIX_K5 | CALIB_FIX_K6;

    double rms = calibrateCamera(objpoints_img, images_points, image_size,
                    cameraMatrix, distCoeffs, rvecs, tvecs, calibration_flags);

    cout << "\n========================================" << endl;
    cout << "相机标定结果" << endl;
    cout << "========================================" << endl;
    cout << "图像分辨率: " << image_size.width << "x" << image_size.height << endl;
    cout << "重投影误差 RMS: " << rms << endl;
    cout << "有效标定图像数量: " << valid_images << endl;
    cout << "棋盘格角点数: " << BOARDSIZE[0] << "x" << BOARDSIZE[1] << endl;
    cout << "========================================" << endl;

    cout << "相机内参矩阵 (cameraMatrix):" << endl;
    cout << cameraMatrix << endl;

    // 格式化输出内参
    printf("\n内参矩阵格式化:\n");
    printf("fx = %.2f (焦距x方向像素值)\n", cameraMatrix.at<double>(0, 0));
    printf("fy = %.2f (焦距y方向像素值)\n", cameraMatrix.at<double>(1, 1));
    printf("cx = %.2f (主点x坐标, 图像中心x=%.0f)\n", cameraMatrix.at<double>(0, 2), image_size.width/2.0);
    printf("cy = %.2f (主点y坐标, 图像中心y=%.0f)\n", cameraMatrix.at<double>(1, 2), image_size.height/2.0);

    cout << "\n========================================" << endl;
    cout << "畸变系数 (distCoeffs):" << endl;
    cout << distCoeffs << endl;

    // 检查畸变系数是否合理
    double k1 = distCoeffs.at<double>(0, 0);
    double k2 = distCoeffs.at<double>(0, 1);
    double p1 = distCoeffs.at<double>(0, 2);
    double p2 = distCoeffs.at<double>(0, 3);
    double k3 = distCoeffs.at<double>(0, 4);

    printf("\n畸变系数详细:\n");
    printf("k1 = %.6f (径向畸变1)\n", k1);
    printf("k2 = %.6f (径向畸变2)\n", k2);
    printf("p1 = %.6f (切向畸变1)\n", p1);
    printf("p2 = %.6f (切向畸变2)\n", p2);
    printf("k3 = %.6f (径向畸变3)\n", k3);

    // 警告：畸变系数过大
    if (abs(k2) > 1.0 || abs(k3) > 1.0) {
        cout << "\n⚠️  警告: 畸变系数k2或k3值过大!" << endl;
        cout << "这可能导致后续使用时出现异常。" << endl;
        cout << "建议检查:" << endl;
        cout << "1. 棋盘格是否正确打印和摆放" << endl;
        cout << "2. 棋盘格尺寸参数是否正确" << endl;
        cout << "3. 图像中棋盘格是否清晰可见" << endl;
        cout << "4. 尝试使用更多不同角度的图像" << endl;
    }

    cout << "\n========================================" << endl;
    cout << "标定结果质量评估:" << endl;
    if (rms < 0.5) {
        cout << "✅ 优秀 (RMS < 0.5)" << endl;
    } else if (rms < 1.0) {
        cout << "✓ 良好 (RMS < 1.0)" << endl;
    } else if (rms < 2.0) {
        cout << "⚠️  一般 (RMS < 2.0)" << endl;
    } else {
        cout << "❌ 较差 (RMS >= 2.0)" << endl;
    }

    // 保存标定结果
    string yml_path = "/home/oconnor/CLion/CLionProjects/camera_calibration/Calibration/camera_params.yml";
    FileStorage fs(yml_path, FileStorage::WRITE);
    if (fs.isOpened()) {
        fs << "image_width" << image_size.width;
        fs << "image_height" << image_size.height;
        fs << "camera_matrix" << cameraMatrix;
        fs << "distortion_coefficients" << distCoeffs;
        fs << "reprojection_error" << rms;
        fs << "valid_images" << valid_images;
        fs << "board_width" << BOARDSIZE[0];
        fs << "board_height" << BOARDSIZE[1];
        fs.release();
        cout << "\n标定结果已保存至: " << yml_path << endl;
    } else {
        cerr << "无法保存标定结果到文件!" << endl;
    }

    /*
    畸变图像校准 - 使用其中一张图像进行验证
    */
    Mat src, dst;
    // 使用第一张成功检测角点的图像进行校正演示
    src = imread(images_path[0]);
    if (!src.empty()) {
        undistort(src, dst, cameraMatrix, distCoeffs);

        // 显示对比图
        Mat comparison;
        hconcat(src, dst, comparison);

        // 添加标注
        putText(comparison, "原始图像 (有畸变)", Point(10, 30),
                FONT_HERSHEY_SIMPLEX, 1, Scalar(0, 255, 0), 2);
        putText(comparison, "校正后图像 (无畸变)", Point(src.cols + 10, 30),
                FONT_HERSHEY_SIMPLEX, 1, Scalar(0, 255, 0), 2);

        // 添加分辨率信息
        string resolution_text = "分辨率: " + to_string(image_size.width) + "x" + to_string(image_size.height);
        putText(comparison, resolution_text, Point(10, comparison.rows - 10),
                FONT_HERSHEY_SIMPLEX, 0.7, Scalar(255, 255, 255), 2);

        // 显示图像
        namedWindow("畸变校正对比", WINDOW_NORMAL);
        resizeWindow("畸变校正对比", 1200, 600);
        imshow("畸变校正对比", comparison);

        // 保存校正后的图像
        string corrected_path = "/home/oconnor/CLion/CLionProjects/camera_calibration/Calibration/corrected_image.jpg";
        imwrite(corrected_path, dst);
        cout << "校正后的图像已保存至: " << corrected_path << endl;

        cout << "\n按任意键退出..." << endl;
        waitKey(0);
    }

    destroyAllWindows(); // 销毁显示窗口

    // 输出标定参数使用方法
    cout << "\n========================================" << endl;
    cout << "标定参数使用方法:" << endl;
    cout << "========================================" << endl;
    cout << "1. 在代码中加载YML文件:" << endl;
    cout << "   FileStorage fs(\"" << yml_path << "\", FileStorage::READ);" << endl;
    cout << "   Mat camera_matrix, dist_coeffs;" << endl;
    cout << "   fs[\"camera_matrix\"] >> camera_matrix;" << endl;
    cout << "   fs[\"distortion_coefficients\"] >> dist_coeffs;" << endl;
    cout << "   fs.release();" << endl;
    cout << endl;
    cout << "2. 校正图像:" << endl;
    cout << "   Mat undistorted_image;" << endl;
    cout << "   undistort(original_image, undistorted_image, camera_matrix, dist_coeffs);" << endl;
    cout << "========================================\n" << endl;

    return 0;
}
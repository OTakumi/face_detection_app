#include <iostream>
#include <opencv2/opencv.hpp>

int main() {
  std::cout << "OpenCV Version" << CV_VERSION << std::endl;

  // Create a 100x100 pixel, 3-channel (color) black image in memory
  cv::Mat image(100, 100, CV_8UC3, cv::Scalar(0, 0, 0));

  // Check if the image matrix was created successfully
  if (image.empty()) {
    std::cerr << "Error: Could not create the image." << std::endl;
    return -1;
  }

  // Print the dimensions of the created image
  std::cout << "Successfully created a " << image.cols << "x" << image.rows
            << " image." << std::endl;
  std::cout << "OpenCV is linked and ready! ✅" << std::endl;

  return 0;
}

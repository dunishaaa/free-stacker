#include <fmt/format.h>
#include <fmt/printf.h>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/opencv.hpp>
#include <thread>

#include "utils/Logger.hpp"
#include "utils/Timer.hpp"

cv::Mat& ScanImageAndReduceC(cv::Mat& I, const uchar* const table);
cv::Mat& ScanImageTreshold(cv::Mat& I, const uchar* const table);
cv::Mat& ScanImageTreshold(cv::Mat& I, int treshold);

int main() {
  Timer timer;
  Logger logger;

  std::string image_path = "../img/AMGI0165.tif";
  cv::Mat img = imread(image_path, cv::IMREAD_COLOR);
  if (img.empty()) {
    logger.log("Could not read image", LogMessage::ERROR);
    // fmt::printf("Could not read the image {}\n", 12);
    return 1;
  }
  int divideWith = 40;
  uchar table[256];
  for (int i = 0; i < 256; i++)
    table[i] = (uchar)(divideWith * (i / divideWith));

  cv::Mat lookUpTable(1, 256, CV_8U);
  uchar* p = lookUpTable.ptr();
  for (int i = 0; i < 256; i++)
    p[i] = table[i];

  int new_width = 500;
  double aspect_ratio = static_cast<double>(new_width) / img.cols;
  int new_height = static_cast<int>(img.rows * aspect_ratio);
  cv::Mat resized_image;
  cv::resize(img, resized_image, cv::Size(new_width, new_height));
  // img.release();
  img = resized_image;
  cv::imshow("OG", img);
  cv::Mat og_img = img.clone();

  double t;

  cv::Mat reduced;

  timer.start();
  cv::LUT(img, lookUpTable, reduced);
  logger.logTimeElapsed("LUT", timer.end().getTime());
  cv::imshow("reduced", reduced);

  int treshold = 43;
  p = lookUpTable.ptr();
  for (int i = 0; i < 256; i++) {
    if (i < treshold)
      p[i] = 255;
    else
      p[i] = 0;
  }
  cv::Mat gr_img;
  cv::cvtColor(og_img, gr_img, cv::COLOR_BGR2GRAY);
  cv::Mat tresholded;

  timer.start();
  cv::LUT(gr_img, lookUpTable, tresholded);
  logger.logTimeElapsed("Treshold with LUT", timer.end().getTime());

  timer.start();
  std::this_thread::sleep_for(std::chrono::seconds(1));
  logger.logTimeElapsed("Sleep", timer.end().getTime());

  cv::imshow("tresholded", tresholded);

  int k = 0;
  while (k != 'q') {
    k = cv::waitKey(0);
  }
  return 0;
}

cv::Mat& ScanImageAndReduceC(cv::Mat& I, const uchar* const table) {
  // accept only char type matrices
  CV_Assert(I.depth() == CV_8U);

  int channels = I.channels();

  int nRows = I.rows;
  int nCols = I.cols * channels;

  if (I.isContinuous()) {
    nCols *= nRows;
    nRows = 1;
  }

  int i, j;
  uchar* p;
  for (i = 0; i < nRows; ++i) {
    p = I.ptr<uchar>(i);
    for (j = 0; j < nCols; ++j) {
      p[j] = table[p[j]];
    }
  }
  return I;
}

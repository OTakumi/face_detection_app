#include <chrono>
#include <iostream>
#include <opencv2/core/mat.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <opencv2/videoio.hpp>

int main() {
  // カメラを起動
  cv::VideoCapture cap(0);

  if (!cap.isOpened()) {
    std::cerr << "error: カメラを開けませんでした" << std::endl;
    return -1;
  }

  // 解像度を 640x480 に設定する
  cap.set(cv::CAP_PROP_FRAME_WIDTH, 640);
  cap.set(cv::CAP_PROP_FRAME_HEIGHT, 480);

  cap.set(cv::CAP_PROP_FOURCC, cv::VideoWriter::fourcc('M', 'J', 'P', 'G'));

  // 出力用のウィンドウ
  const std::string window_name = "Live Camera Feed";
  cv::namedWindow(window_name, cv::WINDOW_AUTOSIZE);

  cv::Mat frame;
  auto prev_time = std::chrono::high_resolution_clock::now();
  int frame_count = 0;
  double fps = 0.0;

  while (true) {
    cap >> frame;
    if (frame.empty()) {
      std::cerr << "error: 空フレームを受信しました" << std::endl;
      cap.release();
      return -1;
    }
    // FPS計算
    frame_count++;
    auto current_time = std::chrono::high_resolution_clock::now();
    double elapsed_seconds =
        std::chrono::duration<double>(current_time - prev_time).count();
    if (elapsed_seconds >= 1.0) {
      fps = frame_count / elapsed_seconds;
      frame_count = 0;
      prev_time = current_time;
    }

    // FPSを文字列にして画像に描画
    std::string fps_text = "FPS: " + std::to_string(static_cast<int>(fps));
    cv::putText(frame, fps_text, cv::Point(10, 30), cv::FONT_HERSHEY_SIMPLEX,
                1.0, cv::Scalar(0, 255, 0), 2);

    // FPSをコンソールに出力して確認
    if (elapsed_seconds >= 1.0) {
      // ... (fps計算のifブロックの中)
      prev_time = current_time;
      std::cout << "Capture FPS: " << fps << std::endl; // コンソールに出力
    }

    cv::imshow(window_name, frame);

    // 'ESC'キーが押されたらループを抜ける (27はESCのASCIIコード)
    // waitKey(1) は1ミリ秒待機し、その間にキー入力があればそのコードを返す
    if (cv::waitKey(10) == 27) {
      std::cout << "ESCキーが押されたため、終了します。" << std::endl;
      break;
    }
  }

  // 終了処理
  cap.release();
  cv::destroyAllWindows();

  return 0;
}

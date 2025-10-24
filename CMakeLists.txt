# 推奨される妥当な最低バージョン
cmake_minimum_required(VERSION 3.16)

# プロジェクト名
project(FaceDitectionApp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_EXTENSIONS OFF)

# OpenCVパッケージを探す
find_package(OpenCV REQUIRED)

# 実行可能ファイルを追加
add_executable(main src/main.cpp)

# OpenCVのインクルードディレクトリとライブラリをリンク
target_include_directories(main PUBLIC ${OpenCV_INCLUDE_DIRS})
target_link_libraries(main PRIVATE ${OpenCV_LIBS})

# 実行可能ファイルの出力先を設定
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)


cmake_minimum_required(VERSION 3.10)
project(ArabicOCR)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/main.cpp
    src/ocr_engine.cpp
)

# Find OpenCV
# find_package(OpenCV REQUIRED)
# include_directories(${OpenCV_INCLUDE_DIRS})

# Find ONNX Runtime
# This might require custom find module or setting paths
# set(ONNXRUNTIME_ROOT_DIR "/path/to/onnxruntime")
# include_directories(${ONNXRUNTIME_ROOT_DIR}/include)

add_executable(arabic_ocr ${SOURCES})

# Target linking
# target_link_libraries(arabic_ocr ${OpenCV_LIBS})
# target_link_libraries(arabic_ocr -lonnxruntime)

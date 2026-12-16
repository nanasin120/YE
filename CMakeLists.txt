cmake_minimum_required(VERSION 3.16)
project(safetycam LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. 실행 파일(타겟) 정의
add_executable(safetycam 
    src/main.cpp
    src/vis.cpp
)

# 2. 외부 SDK 경로 설정
set(OpenCV_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/opencv/build")
set(ORT_ROOT   "${CMAKE_CURRENT_SOURCE_DIR}/third_party/onnxruntime")

find_package(OpenCV REQUIRED)

# 3. 컴파일 단계: 헤더(.h / .hpp) 위치 등록
target_include_directories(safetycam PRIVATE
    ${OpenCV_INCLUDE_DIRS}
    "${ORT_ROOT}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# 4. 링크 단계: 임포트 라이브러리(.lib) 연결
target_link_libraries(safetycam PRIVATE
    ${OpenCV_LIBS}
    "${ORT_ROOT}/lib/onnxruntime.lib"
)

# 5. 빌드 직후: 실행에 필요한 .dll을 .exe 옆으로 자동 복사
file(GLOB OPENCV_DLLS "${OpenCV_DIR}/x64/*/bin/*.dll")

add_custom_command(TARGET safetycam POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${ORT_ROOT}/lib/onnxruntime.dll"
        ${OPENCV_DLLS}
        "$<TARGET_FILE_DIR:safetycam>"
)
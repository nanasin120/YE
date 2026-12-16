#pragma once

#include <string>
#include <vector>
#include <opencv2/opencv.hpp>

namespace vis
{
    /// @brief show 함수에서 사용하는 인자 입니다.
    ///                     
    ///
    /// @note c++ 17버전으로 만들어졌기에, 실제 사용할때는
    ///        vis::ShowOptions opt; opt.delay_ms = 1;
    ///        vis::show({...}, {...}, opt); 과 같은 방식으로 사용해야 합니다.
    struct ShowOptions
    {
        std::string win_title = "grid";         ///< 창 제목 (빈 문자열은 표시 생략, 기본값: "grid")
        int cols = 2;                           ///< 한 행에 배치할 최대 열 개수
        cv::Size cell_size = cv::Size(320, 240);///< 한 이미지당 크기 (기본값: (320, 240))
        int delay_ms = 0;                       ///< 키 입력 대기 시간(ms). 
                                                ///< - <= 0 : 정지 이미지 모드. 키 입력까지 무한 대기 후 모든 창을 닫음.
                                                ///< - >  0 : 영상 스트림 모드. 지정 시간만큼 대기하며 창을 유지함.
    };

    /// @brief OpenCV 창에 이미지를 출력하고 키 입력을 대기합니다.
    ///
    /// @param img      출력할 이미지 (비어 있지 않은 BGR/Grayscale cv::Mat)
    /// @param title    창 제목 (빈 문자열 불가, 기본값: "image")
    /// @param delay_ms 키 입력 대기 시간(ms).
    ///                 - <= 0 : 정지 이미지 모드. 키 입력까지 무한 대기 후 모든 창을 닫음.
    ///                 - >  0 : 영상 스트림 모드. 지정 시간만큼 대기하며 창을 유지함.
    /// @return 눌린 키의 ASCII 코드. 입력 오류 또는 제한 시간 내 입력이 없으면 -1.
    /// @note   delay_ms > 0 모드로 호출한 경우, 루프 종료 후 호출자가 직접
    ///         cv::destroyAllWindows() 등으로 창을 정리해야 합니다.
    int show(
        const cv::Mat &img,
        const std::string &title = "image",
        int delay_ms = 0);

    /// @brief OpenCV 창에 여러 이미지를 출력하고 키 입력을 대기합니다.
    ///
    /// @param img      출력할 이미지들 (비어 있지 않은 BGR/Grayscale cv::Mat)
    /// @param titles   각 이미지 제목 (빈 문자열 불가)
    /// @param opt      선택적 인자가 모인 구조체
    ///
    /// @return 눌린 키의 ASCII 코드. 입력 오류 또는 제한 시간 내 입력이 없으면 -1.
    /// @note   delay_ms > 0 모드로 호출한 경우, 루프 종료 후 호출자가 직접
    ///         cv::destroyAllWindows() 등으로 창을 정리해야 합니다.
    int show(
        const std::vector<cv::Mat> &imgs,
        const std::vector<std::string> &titles = {},
        const ShowOptions &opt = {});
}
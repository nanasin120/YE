#include <opencv2/opencv.hpp>

#include "vis.hpp"

int main()
{
    int i = 0;
    vis::ShowOptions opt;
    opt.delay_ms = 1;
    
    while (true)
    {
        i += 1;
        if (i == 255)
            i = 0;
        cv::Mat img1(320, 320, CV_8UC3, cv::Scalar(i, 0, 0));
        cv::Mat img2(320, 320, CV_8UC3, cv::Scalar(0, i, 0));
        cv::Mat img3(320, 320, CV_8UC3, cv::Scalar(0, 0, i));

        int key = vis::show({img1, img2, img3}, {"red", "green", "blue"}, opt);
        if (key == 'q' || key == 27)
        {
            break;
        }
    }

    // 영상 스트림 모드(delay_ms > 0)로 사용한 창 리소스 정리
    cv::destroyAllWindows();
    return 0;
}
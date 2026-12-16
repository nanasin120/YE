#include "vis.hpp"

#include <iostream>
#include <algorithm>

namespace vis
{

    int show(
        const cv::Mat &img,
        const std::string &title,
        int delay_ms)
    {
        if (img.empty())
        {
            std::cerr << "[show] Error: input image is empty.\n";
            return -1;
        }
        if (title.empty())
        {
            std::cerr << "[show] Error: window title is empty.\n";
            return -1;
        }

        // 기본값(WINDOW_AUTOSIZE)은 고해상도 프레임이 모니터 밖으로 잘리고
        // 리사이즈가 불가하므로 WINDOW_NORMAL로 명시
        cv::namedWindow(title, cv::WINDOW_NORMAL);
        cv::imshow(title, img);

        int key = cv::waitKey(delay_ms);

        // 영상 루프(delay_ms > 0)에서는 창 깜빡임을 막기 위해 유지하고,
        // 정지 이미지 모드에서만 즉시 정리
        if (delay_ms <= 0)
        {
            cv::destroyAllWindows();
        }

        return key;
    }

    int show(
        const std::vector<cv::Mat> &imgs,
        const std::vector<std::string> &titles,
        const ShowOptions &opt)
    {
        if (imgs.empty() || opt.cols <= 0 || opt.cell_size.width <= 0 || opt.cell_size.height <= 0 || opt.win_title.empty())
        {
            std::cerr << "[show] Argument Error\n";
            return -1;
        }

        int n = static_cast<int>(imgs.size());
        int actual_cols = std::min(n, opt.cols);

        int rows = (n + actual_cols - 1) / actual_cols;
        cv::Mat canvas(rows * opt.cell_size.height, actual_cols * opt.cell_size.width, CV_8UC3, cv::Scalar(0, 0, 0));

        for (int i = 0; i < n; i++)
        {
            if (imgs[i].empty())
            {
                continue;
            }

            int row = i / actual_cols;
            int col = i % actual_cols;

            int x = col * opt.cell_size.width;
            int y = row * opt.cell_size.height;

            cv::Mat resized;
            cv::resize(imgs[i], resized, opt.cell_size, 0, 0, cv::INTER_LINEAR);
            if (resized.channels() == 1)
            {
                cv::cvtColor(resized, resized, cv::COLOR_GRAY2BGR);
            }
            cv::Rect roiRect(x, y, opt.cell_size.width, opt.cell_size.height);
            cv::Mat roi = canvas(roiRect);
            resized.copyTo(roi);

            if (i < static_cast<int>(titles.size()) && !titles[i].empty())
            {
                cv::putText(roi, titles[i], cv::Point(10, 25), cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(255, 255, 255));
            }
        }

        return show(canvas, opt.win_title, opt.delay_ms);
    }
}
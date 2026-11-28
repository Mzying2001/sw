#pragma once

#include "Control.h"
#include <commctrl.h>

namespace sw
{
    /**
     * @brief 月历控件
     */
    class MonthCalendar : public Control
    {
    public:
        /**
         * @brief 是否显示当前日期
         */
        const Property<bool> ShowToday;

        /**
         * @brief 当前控件表示的时间
         */
        const Property<SYSTEMTIME> Time;

    public:
        /**
         * @brief 初始化月历控件
         */
        MonthCalendar();

        /**
         * @brief 获取当前控件的“今天”部分所表示的时间
         * @param out 输出的SYSTEMTIME结构体
         * @return 若获取成功则返回true，否则返回false
         */
        bool GetToday(SYSTEMTIME &out);

        /**
         * @brief 设置当前控件的“今天”部分所表示的时间
         * @param today 要设置的时间
         * @return 若设置成功则返回true，否则返回false
         */
        bool SetToday(const SYSTEMTIME &today);

        /**
         * @brief 获取当前控件表示的时间
         * @param out 输出的SYSTEMTIME结构体
         * @return 若获取成功则返回true，否则返回false
         */
        bool GetTime(SYSTEMTIME &out);

        /**
         * @brief 设置当前控件表示的时间
         * @param time 要设置的时间
         * @return 若设置成功则返回true，否则返回false
         */
        bool SetTime(const SYSTEMTIME &time);

        /**
         * @brief 设置可选的时间段
         * @param minTime 最早时间
         * @param maxTime 最晚时间
         * @return 若设置成功则返回true，否则返回false
         */
        bool SetRange(const SYSTEMTIME &minTime, const SYSTEMTIME &maxTime);

    protected:
        /**
         * @copydoc sw::UIElement::OnSetBackColor
         */
        virtual void OnSetBackColor(Color color, bool redraw) override;

        /**
         * @copydoc sw::UIElement::OnSetTextColor
         */
        virtual void OnSetTextColor(Color color, bool redraw) override;

        /**
         * @copydoc sw::WndBase::OnNotified
         */
        virtual bool OnNotified(NMHDR *pNMHDR, LRESULT &result) override;

        /**
         * @brief 当前控件表示的时间改变时调用该函数
         * @param pInfo 发生改变的信息
         */
        virtual void OnTimeChanged(NMSELCHANGE *pInfo);
    };
}

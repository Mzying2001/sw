#pragma once

#include "Alignment.h"
#include "LayoutHost.h"

namespace sw
{
    /**
     * @brief 横向堆叠布局
     */
    class StackLayoutH : public LayoutHost
    {
    public:
        /**
         * @copydoc sw::LayoutHost::MeasureOverride
         */
        virtual Size MeasureOverride(const Size &availableSize) override;

        /**
         * @copydoc sw::LayoutHost::ArrangeOverride
         */
        virtual void ArrangeOverride(const Size &finalSize) override;
    };

    /**
     * @brief 纵向堆叠布局
     */
    class StackLayoutV : public LayoutHost
    {
    public:
        /**
         * @copydoc sw::LayoutHost::MeasureOverride
         */
        virtual Size MeasureOverride(const Size &availableSize) override;

        /**
         * @copydoc sw::LayoutHost::ArrangeOverride
         */
        virtual void ArrangeOverride(const Size &finalSize) override;
    };

    /**
     * @brief 堆叠布局
     */
    class StackLayout : public LayoutHost
    {
    public:
        /**
         * @brief 排列方式
         */
        Orientation orientation = Orientation::Vertical;

        /**
         * @brief 子元素之间的间距
         */
        double spacing = 0;

        /**
         * @copydoc sw::LayoutHost::MeasureOverride
         */
        virtual Size MeasureOverride(const Size &availableSize) override;

        /**
         * @copydoc sw::LayoutHost::ArrangeOverride
         */
        virtual void ArrangeOverride(const Size &finalSize) override;
    };
}

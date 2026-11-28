#pragma once

#include "Alignment.h"
#include "LayoutHost.h"

namespace sw
{
    /**
     * @brief 横向自动换行布局
     */
    class WrapLayoutH : public LayoutHost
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
     * @brief 纵向自动换行布局
     */
    class WrapLayoutV : public LayoutHost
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
     * @brief 自动换行布局
     */
    class WrapLayout : public LayoutHost
    {
    public:
        /**
         * @brief 排列方式
         */
        Orientation orientation = Orientation::Horizontal;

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

#pragma once

#include "DockLayout.h"
#include "Splitter.h"

namespace sw
{
    /**
     * @brief 用于在DockLayout布局中调整停靠元素大小的分隔条
     */
    class DockSplitter : public Splitter
    {
    private:
        /**
         * @brief 基类别名，方便调用基类函数实现
         */
        using TBase = Splitter;

        /**
         * @brief 水平分隔条的鼠标样式
         */
        HCURSOR _hCurHorz = NULL;

        /**
         * @brief 垂直分隔条的鼠标样式
         */
        HCURSOR _hCurVert = NULL;

        /**
         * @brief 相关联的停靠元素
         */
        UIElement *_relatedElement = nullptr;

        /**
         * @brief 拖动开始时鼠标的位置
         */
        sw::Point _initialMousePos{};

        /**
         * @brief 拖动开始时相关联的停靠元素的位置和尺寸
         */
        sw::Size _initialRelatedElementSize{};

    public:
        /**
         * @brief 初始化DockSplitter
         */
        DockSplitter();

        /**
         * @brief 取消拖动分隔条
         * @param restoreSize 是否将相关联的元素恢复到拖动开始时的大小
         */
        void CancelDrag(bool restoreSize = false);

    protected:
        /**
         * @copydoc sw::WndBase::OnMouseLeftButtonDown
         */
        virtual bool OnMouseLeftButtonDown(const Point &mousePosition, MouseKey keyState) override;

        /**
         * @copydoc sw::WndBase::OnMouseLeftButtonUp
         */
        virtual bool OnMouseLeftButtonUp(const Point &mousePosition, MouseKey keyState) override;

        /**
         * @copydoc sw::WndBase::OnMouseMove
         */
        virtual bool OnMouseMove(const Point &mousePosition, MouseKey keyState) override;

        /**
         * @copydoc sw::WndBase::OnKillFocus
         */
        virtual bool OnKillFocus(HWND hNextFocus) override;

        /**
         * @copydoc sw::WndBase::OnKeyDown
         */
        virtual bool OnKeyDown(VirtualKey key, const KeyFlags &flags) override;

        /**
         * @copydoc sw::WndBase::OnSetCursor
         */
        virtual bool OnSetCursor(HWND hwnd, HitTestResult hitTest, int message, bool &result) override;

    private:
        /**
         * @brief 当开始拖动分隔条时调用该函数
         */
        void _OnStartDrag();

        /**
         * @brief 当结束拖动分隔条时调用该函数
         */
        void _OnEndDrag(bool restoreSize);

        /**
         * @brief 当拖动分隔条时调用该函数
         */
        void _OnDragMove();

        /**
         * @brief 更新相关联的停靠元素
         */
        void _UpdateRelatedElement();

        /**
         * @brief 在指定父元素中查找指定布局标记的前一个元素
         */
        UIElement *_FindPreviousElement(UIElement *parent, int startIndex, sw::DockLayoutTag tag);
    };
}

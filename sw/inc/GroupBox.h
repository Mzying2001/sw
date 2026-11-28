#pragma once

#include "Panel.h"

namespace sw
{
    /**
     * @brief 组合框
     */
    class GroupBox : public Panel
    {
    private:
        /**
         * @brief 基类别名，方便调用基类函数
         */
        using TBase = Panel;

        /**
         * @brief 标题文本所需大小
         */
        SIZE _textSize;

        /**
         * @brief 默认布局方式
         */
        std::unique_ptr<LayoutHost> _defaultLayout;

    public:
        /**
         * @brief 初始化组合框
         */
        GroupBox();

    protected:
        /**
         * @brief 获取默认布局对象
         */
        virtual LayoutHost *GetDefaultLayout() override;

        /**
         * @copydoc sw::Panel::OnDrawBorder
         */
        virtual void OnDrawBorder(HDC hdc, RECT &rect) override;

        /**
         * @copydoc sw::WndBase::OnTextChanged
         */
        virtual void OnTextChanged() override;

        /**
         * @copydoc sw::WndBase::FontChanged
         */
        virtual void FontChanged(HFONT hfont) override;

        /**
         * @copydoc sw::WndBase::OnSize
         */
        virtual bool OnSize(const Size &newClientSize) override;

        /**
         * @copydoc sw::UIElement::OnSetBackColor
         */
        virtual void OnSetBackColor(Color color, bool redraw) override;

        /**
         * @copydoc sw::UIElement::OnSetTextColor
         */
        virtual void OnSetTextColor(Color color, bool redraw) override;

    public:
        /**
         * @brief 设置默认布局方式
         */
        template <typename TLayout>
        auto SetLayout()
            -> typename std::enable_if<std::is_base_of<LayoutHost, TLayout>::value>::type
        {
            auto layout = std::make_unique<TLayout>();
            layout->Associate(this);
            _defaultLayout = std::move(layout);
            InvalidateMeasure();
        }

        /**
         * @brief 取消通过SetLayout设置的布局方式
         */
        template <std::nullptr_t>
        void SetLayout()
        {
            _defaultLayout.reset(nullptr);
            InvalidateMeasure();
        }

    private:
        /**
         * @brief 更新文本大小
         */
        void _UpdateTextSize();
    };
}

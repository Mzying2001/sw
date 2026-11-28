#pragma once

#include "StaticControl.h"

namespace sw
{
    /**
     * @brief 文本过长时末尾的处理方式
     */
    enum class TextTrimming {
        None,         ///< 不处理
        EndEllipsis,  ///< 按字符截断并显示“...”
        WordEllipsis, ///< 按单词截断并显示“...”
    };

    /**
     * @brief 标签
     */
    class Label : public StaticControl
    {
    private:
        /**
         * @brief 文本所需的尺寸
         */
        Size _textSize;

        /**
         * @brief 是否根据文本自动调整尺寸
         */
        bool _autoSize = true;

    public:
        /**
         * @brief 文本的水平对齐方式，可设为左对齐、中心对齐、右对齐
         */
        const Property<sw::HorizontalAlignment> HorizontalContentAlignment;

        /**
         * @brief 文本的垂直对齐方式，仅支持顶部对齐和中心对齐，当使用中心对齐时会使自动换行失效
         */
        const Property<sw::VerticalAlignment> VerticalContentAlignment;

        /**
         * @brief 文本过长时末尾的处理方式，当使用截断时水平对齐和自动换行将失效
         */
        const Property<sw::TextTrimming> TextTrimming;

        /**
         * @brief 是否自动换行
         */
        const Property<bool> AutoWrap;

        /**
         * @brief 是否根据文本自动调整尺寸
         */
        const Property<bool> AutoSize;

    public:
        /**
         * @brief 初始化标签
         */
        Label();

    protected:
        /**
         * @copydoc sw::WndBase::OnSize
         */
        virtual bool OnSize(const Size &newClientSize) override;

        /**
         * @copydoc sw::WndBase::OnTextChanged
         */
        virtual void OnTextChanged() override;

        /**
         * @copydoc sw::WndBase::FontChanged
         */
        virtual void FontChanged(HFONT hfont) override;

        /**
         * @copydoc sw::UIElement::MeasureOverride
         */
        virtual Size MeasureOverride(const Size &availableSize) override;

    private:
        /**
         * @brief 更新_textSize
         */
        void _UpdateTextSize();

        /**
         * @brief 调整尺寸为_textSize
         */
        void _ResizeToTextSize();

        /**
         * @brief 更新LayoutUpdateCondition属性
         */
        void _UpdateLayoutFlags();

        /**
         * @brief 读取HorizontalContentAlignment属性时调用
         */
        sw::HorizontalAlignment _GetHorzContentAlignment();

        /**
         * @brief 写入HorizontalContentAlignment属性时调用
         */
        void _SetHorzContentAlignment(sw::HorizontalAlignment value);

        /**
         * @brief 读取VerticalContentAlignment属性时调用
         */
        sw::VerticalAlignment _GetVertContentAlignment();

        /**
         * @brief 写入VerticalContentAlignment属性时调用
         */
        void _SetVertContentAlignment(sw::VerticalAlignment value);

        /**
         * @brief 读取TextTrimming属性时调用
         */
        sw::TextTrimming _GetTextTrimming();

        /**
         * @brief 写入TextTrimming属性时调用
         */
        void _SetTextTrimming(sw::TextTrimming value);
    };
}

#pragma once

#include "Control.h"
#include <commctrl.h>

namespace sw
{
    /**
     * @brief 包含链接的文本区域
     */
    class SysLink : public Control
    {
    private:
        /**
         * @brief 文本所需的尺寸
         */
        sw::Size _textSize;

        /**
         * @brief 是否根据文本自动调整尺寸
         */
        bool _autoSize = true;

    public:
        /**
         * @brief 是否忽略回车按键，当该属性为true时按下回车键不会触发单击事件
         */
        const Property<bool> IgnoreReturn;

        /**
         * @brief 是否根据内容自动调整尺寸
         */
        const Property<bool> AutoSize;

    public:
        /**
         * @brief 初始化SysLink
         */
        SysLink();

    protected:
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

        /**
         * @copydoc sw::WndBase::OnNotified
         */
        virtual bool OnNotified(NMHDR *pNMHDR, LRESULT &result) override;

        /**
         * @brief 链接被单击时调用该函数
         * @param pNMLink 包含链接相关信息
         */
        virtual void OnClicked(NMLINK *pNMLink);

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
    };
}

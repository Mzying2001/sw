#pragma once

#include "ButtonBase.h"

namespace sw
{
    /**
     * @brief 按钮
     */
    class Button : public ButtonBase
    {
    public:
        /**
         * @brief 初始化按钮
         */
        Button();

    protected:
        /**
         * @brief 更新按钮样式
         * @param focused 是否处于焦点状态
         */
        virtual void UpdateButtonStyle(bool focused);

        /**
         * @copydoc sw::WndBase::OnSetFocus
         */
        virtual bool OnSetFocus(HWND hPrevFocus) override;

        /**
         * @copydoc sw::WndBase::OnKillFocus
         */
        virtual bool OnKillFocus(HWND hNextFocus) override;

        /**
         * @copydoc sw::WndBase::OnKeyDown
         */
        virtual bool OnKeyDown(VirtualKey key, const KeyFlags &flags) override;
    };
}

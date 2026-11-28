#pragma once

#include "Button.h"

namespace sw
{
    /**
     * @brief 分割按钮
     * @note 下拉箭头部分单击时默认显示ContextMenu
     */
    class SplitButton : public Button
    {
    public:
        /**
         * @brief 初始化分割按钮
         */
        SplitButton();

        /**
         * @brief 显示下拉菜单
         * @return 若成功显示菜单则返回true，否则返回false
         */
        bool ShowDropDownMenu();

    protected:
        /**
         * @brief 当下拉箭头被单击时调用该函数
         * @param pInfo 包含有关下拉事件的信息
         */
        virtual void OnDropDown(NMBCDROPDOWN *pInfo);

        /**
         * @copydoc sw::Button::UpdateButtonStyle
         */
        virtual void UpdateButtonStyle(bool focused) override;

        /**
         * @copydoc sw::WndBase::OnNotified
         */
        virtual bool OnNotified(NMHDR *pNMHDR, LRESULT &result) override;

        /**
         * @copydoc sw::WndBase::OnContextMenu
         */
        virtual bool OnContextMenu(bool isKeyboardMsg, const Point &mousePosition) override;
    };
}

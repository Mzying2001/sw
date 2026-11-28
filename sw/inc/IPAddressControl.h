#pragma once

#include "HwndHost.h"
#include <commctrl.h>

namespace sw
{
    /**
     * @brief IP地址框
     */
    class IPAddressControl : public HwndHost
    {
    private:
        /**
         * @brief 基类别名
         */
        using TBase = HwndHost;

        /**
         * @brief IP地址框的句柄
         */
        HWND _hIPAddrCtrl{NULL};

    public:
        /**
         * @brief 内容是否为空
         */
        const ReadOnlyProperty<bool> IsBlank;

        /**
         * @brief 当前内容所表示的IP地址
         */
        const Property<uint32_t> Address;

    public:
        /**
         * @brief 初始化IP地址框
         */
        IPAddressControl();

    public:
        /**
         * @brief 清空输入的内容
         */
        void Clear();

        /**
         * @brief 限制某个IP段的值范围
         * @param field 要限制的IP段的索引
         * @param min 最小值
         * @param max 最大值
         * @return 若函数成功则返回true，否则返回false
         */
        bool SetRange(int field, uint8_t min, uint8_t max);

    protected:
        /**
         * @copydoc sw::HwndHost::BuildWindowCore
         */
        virtual HWND BuildWindowCore(HWND hParent) override;

        /**
         * @copydoc sw::HwndHost::DestroyWindowCore
         */
        virtual void DestroyWindowCore(HWND hwnd) override;

        /**
         * @copydoc sw::WndBase::OnSize
         */
        virtual bool OnSize(const Size &newClientSize) override;

        /**
         * @copydoc sw::WndBase::OnSetFocus
         */
        virtual bool OnSetFocus(HWND hPrevFocus) override;

        /**
         * @copydoc sw::WndBase::OnNotify
         */
        virtual bool OnNotify(NMHDR *pNMHDR, LRESULT &result) override;

        /**
         * @brief 地址改变时调用该函数
         */
        virtual void OnAddressChanged();

    private:
        /**
         * @brief 处理Tab键按下事件
         */
        void _OnTabKeyDown();

        /**
         * @brief 子类化内部编辑框的窗口过程函数
         */
        static LRESULT CALLBACK _FieldsEditSubclassProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    };
}

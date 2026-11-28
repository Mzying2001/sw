#pragma once

#include "StaticControl.h"

namespace sw
{
    /**
     * @brief 将Win32 window托管为SimpleWindow控件
     */
    class HwndHost : public StaticControl
    {
    private:
        /**
         * @brief 基类别名，方便调用基类函数
         */
        using TBase = StaticControl;

        /**
         * @brief 托管的句柄
         */
        HWND _hWindowCore{NULL};

        /**
         * @brief 是否自动填充托管的内容
         */
        bool _fillContent = true;

        /**
         * @brief 是否同步字体
         */
        bool _syncFont = true;

    public:
        /**
         * @brief 是否自动填充托管的内容
         */
        const Property<bool> FillContent;

        /**
         * @brief 是否发送WM_SETFONT消息以同步字体
         */
        const Property<bool> SyncFont;

    public:
        /**
         * @brief 创建HwndHost对象
         */
        HwndHost();

        /**
         * @brief 析构函数
         */
        ~HwndHost();

    protected:
        /**
         * @brief 子类需要调用该函数以初始化HwndHost，该函数会调用BuildWindowCore
         */
        void InitHwndHost();

        /**
         * @copydoc sw::WndBase::FontChanged
         */
        virtual void FontChanged(HFONT hfont) override;

        /**
         * @copydoc sw::WndBase::OnSize
         */
        virtual bool OnSize(const Size &newClientSize) override;

        /**
         * @copydoc sw::WndBase::OnDestroy
         */
        virtual bool OnDestroy() override;

    private:
        /**
         * @brief 同步托管窗口尺寸
         */
        void _SyncSize(const SIZE &newSize);

        /**
         * @brief 同步托管窗口字体
         */
        void _SyncFont(HFONT hfont);

    protected:
        /**
         * @brief 初始化HwndHost时会调用该函数，需在该函数中创建要被托管的窗口句柄，设置其父窗口并返回被托管的句柄
         * @param hParent 需要给被托管窗口句柄设置的父窗口句柄
         * @return 被托管窗口句柄
         */
        virtual HWND BuildWindowCore(HWND hParent) = 0;

        /**
         * @brief HwndHost被销毁时会调用该函数来销毁被托管的窗口句柄
         * @param hwnd 被托管窗口句柄
         */
        virtual void DestroyWindowCore(HWND hwnd) = 0;
    };
}

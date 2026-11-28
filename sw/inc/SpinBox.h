#pragma once

#include "ObservableCollection.h"
#include "TextBoxBase.h"

namespace sw
{
    /**
     * @brief 数值调节框
     */
    class SpinBox : public TextBoxBase
    {
    private:
        /**
         * @brief UpDown控件的句柄
         */
        HWND _hUpDown = NULL;

        /**
         * @brief 记录UpDown控件的宽度
         */
        int _upDownWidth = 0;

        /**
         * @brief 储存加速信息
         */
        ObservableCollection<UDACCEL> _accels;

    public:
        /**
         * @brief 最小值，默认为0
         */
        const Property<int> Minimum;

        /**
         * @brief 最大值，默认为100
         */
        const Property<int> Maximum;

        /**
         * @brief 当前值，默认为0
         */
        const Property<int> Value;

        /**
         * @brief 是否显示为十六进制，默认为false
         */
        const Property<bool> Hexadecimal;

        /**
         * @brief 每次点击UpDown控件时增量，默认为1
         */
        const Property<uint32_t> Increment;

        /**
         * @brief 加速信息集合，默认为包含一个元素（0秒后增量为1）的集合
         */
        const ReadOnlyProperty<ObservableCollection<UDACCEL> *> Accelerations;

    public:
        /**
         * @brief 初始化数值调节框
         */
        SpinBox();

    protected:
        /**
         * @copydoc sw::WndBase::OnTextChanged
         */
        virtual void OnTextChanged() override;

        /**
         * @copydoc sw::Control::OnHandleChanged
         */
        virtual void OnHandleChanged(HWND hwnd) override;

        /**
         * @copydoc sw::WndBase::OnMove
         */
        virtual bool OnMove(const Point &newClientPosition) override;

        /**
         * @copydoc sw::WndBase::OnSize
         */
        virtual bool OnSize(const Size &newClientSize) override;

        /**
         * @copydoc sw::WndBase::OnKillFocus
         */
        virtual bool OnKillFocus(HWND hNextFocus) override;

    private:
        /**
         * @brief 初始化
         */
        void _InitSpinBox();

        /**
         * @brief 创建UpDown控件
         */
        void _InitUpDownControl();

        /**
         * @brief 获取当前值
         * @return 当前值
         */
        int _GetPos32();

        /**
         * @brief 设置当前值
         * @param pos 新的值
         */
        void _SetPos32(int pos);

        /**
         * @brief 获取最小值和最大值
         * @param min 用于接收最小值的指针
         * @param max 用于接收最大值的指针
         * @note 若不需要获取某个值则传入nullptr
         */
        void _GetRange32(int *min, int *max);

        /**
         * @brief 设置最小值和最大值
         * @param min 新的最小值
         * @param max 新的最大值
         */
        void _SetRange32(int min, int max);

        /**
         * @brief 设置加速信息
         * @param count 加速信息的数量
         * @param pAccels 指向UDACCEL数组的指针
         */
        void _SetAccel(size_t count, UDACCEL *pAccels);

        /**
         * @brief 更新UpDown控件的位置
         */
        void _UpdateUpDownPos();

        /**
         * @brief Accelerations集合变更时调用该函数
         * @param sender 事件的发送者
         * @param args 包含集合变更信息的事件参数
         */
        void _AccelerationCollectionChangedHandler(
            INotifyCollectionChanged &sender, NotifyCollectionChangedEventArgs &args);
    };
};

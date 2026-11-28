#pragma once

#include "Control.h"
#include <commctrl.h>

namespace sw
{
    /**
     * @brief TabControl标签的位置
     */
    enum class TabAlignment {
        Top,    ///< 顶部
        Bottom, ///< 底部
        Left,   ///< 左边
        Right   // 右边
    };

    /**
     * @brief 标签页控件
     */
    class TabControl : public Control
    {
    private:
        /**
         * @brief 基类别名，方便调用基类函数
         */
        using TBase = Control;

        /**
         * @brief 是否自动调整大小
         */
        bool _autoSize = true;

    public:
        /**
         * @brief 内容区域位置与尺寸
         */
        const ReadOnlyProperty<sw::Rect> ContentRect;

        /**
         * @brief 当前页面的索引
         */
        const Property<int> SelectedIndex;

        /**
         * @brief 标签的位置
         */
        const Property<TabAlignment> Alignment;

        /**
         * @brief 是否开启多行标签
         */
        const Property<bool> MultiLine;

        /**
         * @brief 是否自动调整大小以适应当前页面内容，默认为true
         */
        const Property<bool> AutoSize;

    public:
        /**
         * @brief 初始化标签页控件
         */
        TabControl();

        /**
         * @brief 获取标签项的数量
         */
        int GetTabCount();

        /**
         * @brief 更新标签项信息
         */
        void UpdateTab();

        /**
         * @brief 更新指定索引处页面项的文本
         * @param index 要更新的索引
         */
        void UpdateTabText(int index);

    protected:
        /**
         * @copydoc sw::UIElement::OnAddedChild
         */
        virtual void OnAddedChild(UIElement &element) override;

        /**
         * @copydoc sw::UIElement::OnRemovedChild
         */
        virtual void OnRemovedChild(UIElement &element) override;

        /**
         * @copydoc sw::UIElement::MeasureOverride
         */
        virtual Size MeasureOverride(const Size &availableSize) override;

        /**
         * @copydoc sw::UIElement::ArrangeOverride
         */
        virtual void ArrangeOverride(const Size &finalSize) override;

        /**
         * @copydoc sw::WndBase::OnNotified
         */
        virtual bool OnNotified(NMHDR *pNMHDR, LRESULT &result) override;

        /**
         * @brief SelectedIndex属性更改时调用该函数
         */
        virtual void OnSelectedIndexChanged();

    private:
        /**
         * @brief 设置标签位置
         */
        void _SetTabAlignment(TabAlignment value);

        /**
         * @brief 根据选中的tab更新子元素的Visible属性
         */
        void _UpdateChildVisible(bool invalidMeasure = true);

        /**
         * @brief 发送TCM_INSERTITEMW消息
         */
        int _InsertItem(int index, TCITEMW &item);

        /**
         * @brief 发送TCM_SETITEMW消息
         */
        bool _SetItem(int index, TCITEMW &item);

        /**
         * @brief 发送TCM_DELETEITEM消息
         */
        bool _DeleteItem(int index);

        /**
         * @brief 发送TCM_DELETEALLITEMS消息
         */
        bool _DeleteAllItems();

        /**
         * @brief 计算内容区域的位置和尺寸
         */
        void _CalcContentRect(RECT &rect);

        /**
         * @brief 计算指定内容大小时控件的理想大小
         */
        void _CalcIdealSize(SIZE &size);

        /**
         * @brief 获取当前选中的子元素，若没有选中任何子元素则返回nullptr
         */
        UIElement *_GetSelectedItem();
    };
}

#pragma once

#include "ItemsControl.h"
#include "ObservableCollection.h"

namespace sw
{
    /**
     * @brief 列表框
     */
    class ListBox : public ItemsControl
    {
    private:
        /**
         * @brief 基类别名，方便调用基类函数
         */
        using TBase = ItemsControl;

        /**
         * @brief 列表框的默认数据源
         */
        ObservableCollection<std::wstring> _items;

        /**
         * @brief 列表框子项的高度，负值表示根据字体自动计算高度
         */
        double _itemHeight = -1;

        /**
         * @brief 选中项的背景颜色
         */
        Color _selectedItemBackColor{GetSysColor(COLOR_HIGHLIGHT)};

        /**
         * @brief 选中项的文本颜色
         */
        Color _selectedItemTextColor{GetSysColor(COLOR_HIGHLIGHTTEXT)};

    public:
        /**
         * @brief 列表框的子项集合，当未设置ItemsSource时使用该集合作为数据源
         */
        const ReadOnlyProperty<ObservableCollection<std::wstring> *> Items;

        /**
         * @brief 列表框子项的高度，负值表示根据字体自动计算高度
         */
        const Property<double> ItemHeight;

        /**
         * @brief 当前列表框页面第一个子项的索引
         */
        const Property<int> TopIndex;

        /**
         * @brief 选中项的背景颜色
         */
        const Property<Color> SelectedItemBackColor;

        /**
         * @brief 选中项的文本颜色
         */
        const Property<Color> SelectedItemTextColor;

    public:
        /**
         * @brief 初始化列表框
         */
        ListBox();

        /**
         * @brief 刷新控件以反映数据源的当前状态
         */
        void Refresh();

        /**
         * @brief 获取指定点处子项的索引
         * @param point 相对于列表框用户区左上角点的位置
         */
        int GetItemIndexFromPoint(const Point &point);

    protected:
        /**
         * @copydoc sw::ItemsControl::GetDefaultItemsSource
         */
        virtual IList *GetDefaultItemsSource() override final;

        /**
         * @copydoc sw::ItemsControl::OnCurrentItemsSourceChanged
         */
        virtual void OnCurrentItemsSourceChanged(IList *oldItemsSource, IList *newItemsSource) override;

        /**
         * @copydoc sw::ItemsControl::OnCurrentItemsSourceCollectionChanged
         */
        virtual void OnCurrentItemsSourceCollectionChanged(const NotifyCollectionChangedEventArgs &args) override;

        /**
         * @copydoc sw::ItemsControl::GetSelectedIndex
         */
        virtual int GetSelectedIndex() override;

        /**
         * @copydoc sw::ItemsControl::SetSelectedIndex
         */
        virtual void SetSelectedIndex(int index) override;

        /**
         * @copydoc sw::WndBase::FontChanged
         */
        virtual void FontChanged(HFONT hfont) override;

        /**
         * @copydoc sw::WndBase::OnCommand
         */
        virtual void OnCommand(int code) override;

        /**
         * @copydoc sw::WndBase::OnContextMenu
         */
        virtual bool OnContextMenu(bool isKeyboardMsg, const Point &mousePosition) override;

        /**
         * @copydoc sw::WndBase::OnDrawItemSelf
         */
        virtual bool OnDrawItemSelf(DRAWITEMSTRUCT *pDrawItem) override;

        /**
         * @brief 获取子项要显示的文本
         * @param index 子项索引
         * @param item 包含子项数据的Variant对象
         */
        virtual std::wstring GetDisplayText(int index, const Variant &item);

    private:
        /**
         * @brief 设置子项数量
         * @param count 指定列表框中的新项计数
         */
        void _SetCount(int count);

        /**
         * @brief 更新子项数量
         */
        void _UpdateCount();

        /**
         * @brief 更新子项高度
         */
        void _UpdateItemHeight();
    };
}

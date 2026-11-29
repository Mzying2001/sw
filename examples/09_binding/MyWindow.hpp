#pragma once

#include "SimpleWindow.h"

/**
 * @brief 自定义值转换器，将int转换为std::wstring
 */
class MyCustomConverter : public sw::IValueConverter<int, std::wstring>
{
public:
    std::wstring Convert(int source) override
    {
        return L"Current Value: " + std::to_wstring(source);
    }
    int ConvertBack(const std::wstring &target) override
    {
        throw std::runtime_error("ConvertBack is not implemented.");
    }
};

/**
 * @brief 自定义窗口类，继承自sw::Window
 */
class MyWindow : public sw::Window
{
private:
    sw::Label label;
    sw::Slider slider;
    sw::SpinBox spinBox;

    /**
     * @brief 初始化窗口和控件
     */
    void InitializeComponent()
    {
        Width = 500;
        Height = 350;
        SetLayout<sw::StackLayout>();

        label.Margin = 10;
        slider.Margin = {10, 0, 10, 10};
        spinBox.Margin = {10, 0, 10, 10};
        AddChildren(slider, spinBox, label);

        // 创建slider与spinBox之间的双向绑定
        slider.AddBinding(sw::Binding::To(&sw::Slider::Value)
                              .From(&spinBox, &sw::SpinBox::Value)
                              .Mode(sw::BindingMode::TwoWay));

        // 使用默认的OneWay模式，将spinBox的值转换为label的文本
        // WithConverter接管转换器，构造绑定时将其所有权转交给绑定对象
        // 也可使用内置的sw::IntToStringConverter
        label.AddBinding(sw::Binding::To(&sw::Label::Text)
                             .From(&spinBox, &sw::SpinBox::Value)
                             .WithConverter(std::make_unique<MyCustomConverter>()));
    }

public:
    /**
     * @brief MyWindow构造函数
     */
    MyWindow()
    {
        InitializeComponent();
    }
};

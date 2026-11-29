#include "Test.h"

#include "Binding.h"
#include "Converters.h"
#include "DataBinding.h"
#include "FrameworkElement.h"
#include "ObservableObject.h"
#include "SelfBinding.h"

#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace
{
    enum class SmallEnum {
        Zero = 0,
        Two  = 2,
    };

    struct NoCast {
    };

    struct BindableObject : sw::ObservableObject {
        bool HasBindingHandlers()
        {
            return GetPropertyChangedEventDelegate() || GetObjectDeadEventDelegate();
        }

        int value = 0;
        int other = 0;
        std::wstring text;
        sw::Variant variant;

        sw::Property<int> Value{
            sw::Property<int>::Init(this).Getter<&BindableObject::value>().Setter<&BindableObject::SetValue>()};

        sw::Property<int> Other{
            sw::Property<int>::Init(this).Getter<&BindableObject::other>().Setter<&BindableObject::SetOther>()};

        sw::Property<std::wstring> Text{
            sw::Property<std::wstring>::Init(this).Getter<&BindableObject::text>().Setter<&BindableObject::SetText>()};

        sw::Property<sw::Variant> VariantValue{
            sw::Property<sw::Variant>::Init(this).Getter<&BindableObject::variant>().Setter<&BindableObject::SetVariant>()};

        void SetValue(int newValue)
        {
            if (value != newValue) {
                value = newValue;
                RaisePropertyChanged(&BindableObject::Value);
            }
        }

        void SetOther(int newValue)
        {
            if (other != newValue) {
                other = newValue;
                RaisePropertyChanged(&BindableObject::Other);
            }
        }

        void SetText(const std::wstring &newText)
        {
            if (text != newText) {
                text = newText;
                RaisePropertyChanged(&BindableObject::Text);
            }
        }

        void SetVariant(const sw::Variant &newValue)
        {
            variant = newValue;
            RaisePropertyChanged(&BindableObject::VariantValue);
        }
    };

    // 使用没有窗口句柄的叶元素验证控件绑定和数据上下文。
    struct BindingElement : sw::FrameworkElement {
        int value = 0;

        sw::Property<int> Value{
            sw::Property<int>::Init(this).Getter<&BindingElement::value>().Setter<&BindingElement::SetValue>()};

        void SetValue(int newValue)
        {
            if (value != newValue) {
                value = newValue;
                RaisePropertyChanged(&BindingElement::Value);
            }
        }

        sw::FrameworkElement *GetParent() const override { return nullptr; }
        int GetChildCount() const override { return 0; }
        sw::FrameworkElement &GetChildAt(int) const override { throw std::out_of_range("no children"); }
    };

    template <typename Builder>
    auto CanAttach(int) -> decltype(std::declval<BindingElement &>().AddBinding(std::declval<Builder>()), std::true_type{});
    template <typename>
    auto CanAttach(...) -> std::false_type;

    template <typename BindingType, typename Builder>
    auto CanCreateBinding(int) -> decltype(BindingType::Create(std::declval<Builder>()), std::true_type{});
    template <typename, typename>
    auto CanCreateBinding(...) -> std::false_type;

    template <typename Builder, typename Converter>
    auto CanUseConverter(int) -> decltype(std::declval<Builder>().WithConverter(std::declval<std::unique_ptr<Converter>>()), std::true_type{});
    template <typename, typename>
    auto CanUseConverter(...) -> std::false_type;

    class CountingStringIntConverter : public sw::IValueConverter<std::wstring, int>
    {
    public:
        explicit CountingStringIntConverter(int *convertCalls, int *convertBackCalls, int *destructCalls)
            : _convertCalls(convertCalls), _convertBackCalls(convertBackCalls), _destructCalls(destructCalls)
        {
        }

        ~CountingStringIntConverter() override
        {
            ++*_destructCalls;
        }

        int Convert(const std::wstring &source) override
        {
            ++*_convertCalls;
            return static_cast<int>(source.size());
        }

        std::wstring ConvertBack(int target) override
        {
            ++*_convertBackCalls;
            return std::wstring(static_cast<size_t>(target), L'x');
        }

    private:
        int *_convertCalls;
        int *_convertBackCalls;
        int *_destructCalls;
    };
}

TEST_CASE("Converters handle numeric boolean enum and reverse conversions")
{
    sw::IntToDoubleConverter intToDouble;
    CHECK_EQ(5.0, intToDouble.Convert(5));
    CHECK_EQ(3, intToDouble.ConvertBack(3.75));

    sw::NumericNegationConverter<int> negation;
    CHECK_EQ(-9, negation.Convert(9));
    CHECK_EQ(9, negation.ConvertBack(-9));

    sw::BoolNegationConverter boolNegation;
    CHECK_FALSE(boolNegation.Convert(true));
    CHECK(boolNegation.ConvertBack(false));

    sw::IntToBoolConverter intToBool;
    CHECK_FALSE(intToBool.Convert(0));
    CHECK(intToBool.Convert(-2));
    CHECK_EQ(1, intToBool.ConvertBack(true));
    CHECK_EQ(0, intToBool.ConvertBack(false));

    sw::BoolToIntConverter boolToInt;
    CHECK_EQ(1, boolToInt.Convert(true));
    CHECK_FALSE(boolToInt.ConvertBack(0));

    sw::EnumToIntConverter<SmallEnum> enumToInt;
    CHECK_EQ(2, enumToInt.Convert(SmallEnum::Two));
    CHECK(enumToInt.ConvertBack(2) == SmallEnum::Two);

    sw::IntToEnumConverter<SmallEnum> intToEnum;
    CHECK(intToEnum.Convert(2) == SmallEnum::Two);
    CHECK_EQ(2, intToEnum.ConvertBack(SmallEnum::Two));

    sw::ReverseConverter<sw::IntToStringConverter> reversed(7);
    CHECK_EQ(42, reversed.Convert(L"42"));
    CHECK_EQ(std::wstring(L"5"), reversed.ConvertBack(5));
    CHECK_EQ(7, reversed.Convert(L"bad"));
}

TEST_CASE("Converters parse strings and return defaults for invalid input")
{
    sw::IntToStringConverter intToString(99);
    CHECK_EQ(std::wstring(L"12"), intToString.Convert(12));
    CHECK_EQ(12, intToString.ConvertBack(L"12"));
    CHECK_EQ(99, intToString.ConvertBack(L"bad"));

    sw::StringToIntConverter stringToInt(77);
    CHECK_EQ(42, stringToInt.Convert(L"42"));
    CHECK_EQ(77, stringToInt.Convert(L"bad"));
    CHECK_EQ(std::wstring(L"42"), stringToInt.ConvertBack(42));

    sw::FloatToStringConverter floatToString(1.5f);
    CHECK_EQ(std::wstring(L"2.5"), floatToString.Convert(2.5f));
    CHECK_EQ(2.5f, floatToString.ConvertBack(L"2.5"));
    CHECK_EQ(1.5f, floatToString.ConvertBack(L"bad"));

    sw::StringToDoubleConverter stringToDouble(9.25);
    CHECK_EQ(3.5, stringToDouble.Convert(L"3.5"));
    CHECK_EQ(9.25, stringToDouble.Convert(L"bad"));
    CHECK_EQ(std::wstring(L"3.5"), stringToDouble.ConvertBack(3.5));

    sw::AnsiStringToIntConverter ansiToInt(8);
    CHECK_EQ(11, ansiToInt.Convert("11"));
    CHECK_EQ(8, ansiToInt.Convert("bad"));
    CHECK_EQ(std::string("11"), ansiToInt.ConvertBack(11));

    sw::IntToAnsiStringConverter intToAnsi(6);
    CHECK_EQ(std::string("15"), intToAnsi.Convert(15));
    CHECK_EQ(15, intToAnsi.ConvertBack("15"));
    CHECK_EQ(6, intToAnsi.ConvertBack("bad"));
}

TEST_CASE("Converters translate narrow wide and UTF-8 strings")
{
    sw::Utils::UseUtf8Encoding(true);

    sw::StringToAnsiStringConverter wideToAnsi;
    CHECK_EQ(std::string("hello"), wideToAnsi.Convert(L"hello"));
    CHECK_EQ(std::wstring(L"hello"), wideToAnsi.ConvertBack("hello"));

    sw::AnsiStringToStringConverter ansiToWide;
    CHECK_EQ(std::wstring(L"hello"), ansiToWide.Convert("hello"));
    CHECK_EQ(std::string("hello"), ansiToWide.ConvertBack(L"hello"));

    sw::StringToUtf8StringConverter wideToUtf8;
    sw::Utf8StringToStringConverter utf8ToWide;
    CHECK_EQ(std::string("hello"), wideToUtf8.Convert(L"hello"));
    CHECK_EQ(std::wstring(L"hello"), wideToUtf8.ConvertBack("hello"));
    CHECK_EQ(std::wstring(L"hello"), utf8ToWide.Convert("hello"));
    CHECK_EQ(std::string("hello"), utf8ToWide.ConvertBack(L"hello"));

    sw::Utils::UseUtf8Encoding(true);
}

TEST_CASE("BindingCastHelper supports default casts and Variant bridges")
{
    static_assert(sw::BindingCastHelper<int, int>::value, "Same type should be supported");
    static_assert(sw::BindingCastHelper<int, double>::value, "Bidirectional static casts should be supported");
    static_assert(sw::BindingCastHelper<int, sw::Variant>::value, "Value to Variant should be supported");
    static_assert(sw::BindingCastHelper<sw::Variant, int>::value, "Variant to value should be supported");
    static_assert(!sw::BindingCastHelper<NoCast, int>::value, "Uncastable values should not be supported");

    const int sameType = sw::BindingCastHelper<int, int>::Convert(4);
    const double castToDouble = sw::BindingCastHelper<int, double>::Convert(4);
    const int castBackToInt = sw::BindingCastHelper<int, double>::ConvertBack(4.5);

    CHECK_EQ(4, sameType);
    CHECK_EQ(4.0, castToDouble);
    CHECK_EQ(4, castBackToInt);

    sw::Variant boxed = sw::BindingCastHelper<int, sw::Variant>::Convert(9);
    CHECK(boxed.IsType<int>());
    CHECK_EQ(9, boxed.DynamicCast<int>());

    const int unboxed = sw::BindingCastHelper<sw::Variant, int>::Convert(boxed);
    CHECK_EQ(9, unboxed);
    REQUIRE_THROWS_AS((sw::BindingCastHelper<sw::Variant, int>::Convert(sw::Variant{})), std::bad_cast);
}

TEST_CASE("Binding performs initial updates for all modes")
{
    BindableObject target;
    BindableObject source;
    target.value = 1;
    source.value = 9;

    {
        std::unique_ptr<sw::Binding> binding(
            sw::Binding::Create(&target, &BindableObject::Value, &source, &BindableObject::Value, sw::BindingMode::OneTime));
        CHECK_EQ(9, target.value);
        source.Value = 10;
        CHECK_EQ(9, target.value);
    }

    target.value = 1;
    source.value = 9;
    {
        std::unique_ptr<sw::Binding> binding(
            sw::Binding::Create(&target, &BindableObject::Value, &source, &BindableObject::Value, sw::BindingMode::OneWay));
        CHECK_EQ(9, target.value);
    }

    target.value = 3;
    source.value = 9;
    {
        std::unique_ptr<sw::Binding> binding(
            sw::Binding::Create(&target, &BindableObject::Value, &source, &BindableObject::Value, sw::BindingMode::OneWayToSource));
        CHECK_EQ(3, source.value);
    }

    target.value = 1;
    source.value = 8;
    {
        std::unique_ptr<sw::Binding> binding(
            sw::Binding::Create(&target, &BindableObject::Value, &source, &BindableObject::Value, sw::BindingMode::TwoWay));
        CHECK_EQ(8, target.value);
    }
}

TEST_CASE("Binding responds to matching property notifications according to mode")
{
    BindableObject target;
    BindableObject source;
    target.value = 1;
    source.value = 2;

    std::unique_ptr<sw::Binding> binding(
        sw::Binding::Create(&target, &BindableObject::Value, &source, &BindableObject::Value, sw::BindingMode::OneWay));

    CHECK_EQ(2, target.value);

    source.Value = 5;
    CHECK_EQ(5, target.value);

    target.Value = 7;
    CHECK_EQ(5, source.value);

    source.Other = 99;
    CHECK_EQ(7, target.value);

    binding->SetBindingMode(sw::BindingMode::OneWayToSource);
    target.Value = 11;
    CHECK_EQ(11, source.value);

    source.Value = 13;
    CHECK_EQ(11, target.value);

    binding->SetBindingMode(sw::BindingMode::TwoWay);
    source.Value = 17;
    CHECK_EQ(17, target.value);
    target.Value = 19;
    CHECK_EQ(19, source.value);
}

TEST_CASE("Binding handles null and object death without stale notifications")
{
    BindableObject target;
    target.value = 1;

    std::unique_ptr<sw::Binding> binding;
    {
        auto source = std::make_unique<BindableObject>();
        source->value = 5;
        binding.reset(sw::Binding::Create(
            &target, &BindableObject::Value, source.get(), &BindableObject::Value, sw::BindingMode::OneWay));

        CHECK_EQ(5, target.value);
        CHECK(binding->GetSourceObject() == source.get());
        source.reset();
    }

    CHECK(binding->GetSourceObject() == nullptr);
    CHECK_FALSE(binding->UpdateTarget());

    target.value = 2;
    BindableObject newSource;
    newSource.value = 8;
    binding->SetSourceObject(&newSource);
    CHECK_EQ(8, target.value);

    binding->SetTargetObject(nullptr);
    newSource.Value = 10;
    CHECK_EQ(nullptr, binding->GetTargetObject());
    CHECK_EQ(8, target.value);
    CHECK_FALSE(binding->UpdateTarget());
}

TEST_CASE("Binding uses custom converters and owns converter lifetime")
{
    int convertCalls = 0;
    int convertBackCalls = 0;
    int destructCalls = 0;

    BindableObject target;
    BindableObject source;
    source.text = L"abcd";

    {
        std::unique_ptr<sw::Binding> binding(sw::Binding::Create(
            &target,
            &BindableObject::Value,
            &source,
            &BindableObject::Text,
            sw::BindingMode::TwoWay,
            new CountingStringIntConverter(&convertCalls, &convertBackCalls, &destructCalls)));

        CHECK_EQ(4, target.value);
        CHECK_GE(convertCalls, 1);

        const int initialConvertCalls = convertCalls;
        source.Text = L"xy";
        CHECK_EQ(2, target.value);
        CHECK_GT(convertCalls, initialConvertCalls);

        const int initialConvertBackCalls = convertBackCalls;
        target.Value = 3;
        CHECK_EQ(std::wstring(L"xxx"), source.text);
        CHECK_GT(convertBackCalls, initialConvertBackCalls);
    }

    CHECK_EQ(1, destructCalls);
}

TEST_CASE("Binding can bridge Variant properties by default")
{
    BindableObject target;
    BindableObject source;
    source.variant = sw::Variant(42);

    std::unique_ptr<sw::Binding> binding(
        sw::Binding::Create(&target, &BindableObject::Value, &source, &BindableObject::VariantValue, sw::BindingMode::TwoWay));

    CHECK_EQ(42, target.value);

    target.Value = 7;
    CHECK(source.variant.IsType<int>());
    CHECK_EQ(7, source.variant.DynamicCast<int>());
}

TEST_CASE("SelfBinding synchronizes properties on one object and can retarget")
{
    BindableObject first;
    first.value = 3;
    first.other = 1;

    std::unique_ptr<sw::SelfBinding> binding(
        sw::SelfBinding::Create(&BindableObject::Other, &BindableObject::Value, sw::BindingMode::TwoWay));

    CHECK(binding->GetTargetObject() == nullptr);
    CHECK_FALSE(binding->UpdateTarget());

    binding->SetTargetObject(&first);
    CHECK_EQ(3, first.other);

    first.Value = 8;
    CHECK_EQ(8, first.other);

    first.Other = 10;
    CHECK_EQ(10, first.value);

    BindableObject second;
    second.value = 12;
    second.other = 0;
    binding->SetTargetObject(&second);
    CHECK_EQ(12, second.other);

    first.Value = 20;
    CHECK_EQ(10, first.other);
}

TEST_CASE("SelfBinding builder defers both endpoints and transfers its converter")
{
    BindableObject first;
    first.text = L"abc";
    first.value = 1;
    BindableObject second;
    second.text = L"hello";
    second.value = 2;

    int calls = 0;
    int backCalls = 0;
    int destroyed = 0;
    {
        sw::SelfBinding binding(sw::Binding::To(&first, &BindableObject::Value)
                                    .From(&second, &BindableObject::Text)
                                    .Mode(sw::BindingMode::TwoWay)
                                    .WithConverter(std::make_unique<CountingStringIntConverter>(&calls, &backCalls, &destroyed)));

        CHECK_EQ(nullptr, binding.GetTargetObject());
        CHECK(binding.GetBindingMode() == sw::BindingMode::TwoWay);
        CHECK_FALSE(binding.UpdateTarget());
        CHECK_FALSE(binding.UpdateSource());
        CHECK_FALSE(first.HasBindingHandlers());
        CHECK_FALSE(second.HasBindingHandlers());
        CHECK_EQ(0, calls);
        CHECK_EQ(0, backCalls);
        CHECK_EQ(1, first.value);
        CHECK_EQ(std::wstring(L"hello"), second.text);

        binding.SetTargetObject(&first);
        CHECK_EQ(3, first.value);
        first.Value = 4;
        CHECK_EQ(std::wstring(L"xxxx"), first.text);

        binding.SetTargetObject(&second);
        CHECK_EQ(5, second.value);
        CHECK_FALSE(first.HasBindingHandlers());
        first.Text = L"x";
        CHECK_EQ(4, first.value);
        second.Text = L"xx";
        CHECK_EQ(2, second.value);
        CHECK_EQ(0, destroyed);
    }
    CHECK_EQ(1, destroyed);
    CHECK_FALSE(second.HasBindingHandlers());
}

TEST_CASE("AddBinding attaches a SelfBinding built from a property pair")
{
    BindingElement firstContext;
    BindingElement secondContext;
    BindingElement element;
    element.DataContext = sw::Variant::MakeRef(firstContext);

    REQUIRE(element.AddBinding(sw::SelfBinding::Create(
        sw::Binding::To(&BindingElement::Tag).From(&BindingElement::DataContext))));
    CHECK(element.Tag.Get().Object() == &firstContext);

    element.Tag = sw::Variant(13);
    CHECK(element.DataContext.Get().Object() == &firstContext);

    element.DataContext = sw::Variant::MakeRef(secondContext);
    CHECK(element.Tag.Get().Object() == &secondContext);
}

TEST_CASE("Binding builder enforces property conversion types")
{
    using Target = decltype(sw::Binding::To(&BindableObject::Value));
    using Builder = decltype(std::declval<Target>().From(&BindableObject::Text));
    using Ready = decltype(std::declval<Builder>().WithConverter(std::declval<std::unique_ptr<CountingStringIntConverter>>()));

    static_assert(!std::is_constructible<sw::Binding, Target>::value, "Source property is required");
    static_assert(!std::is_constructible<sw::Binding, Builder>::value, "Uncastable properties need a converter");
    static_assert(!std::is_constructible<sw::SelfBinding, Builder>::value, "SelfBinding requires a converter for uncastable properties");
    static_assert(!decltype(CanCreateBinding<sw::SelfBinding, Builder>(0))::value, "SelfBinding::Create requires a complete builder");
    static_assert(!std::is_constructible<sw::DataBinding, Builder>::value, "DataBinding requires a converter for uncastable properties");
    static_assert(!decltype(CanCreateBinding<sw::DataBinding, Builder>(0))::value, "DataBinding::Create requires a complete builder");
    static_assert(!decltype(CanAttach<Builder>(0))::value, "AddBinding also requires a converter");
    static_assert(!decltype(CanUseConverter<Builder, sw::IntToStringConverter>(0))::value, "Conversion direction must match");
    static_assert(std::is_constructible<sw::Binding, Ready>::value, "Converter completes the builder");
    static_assert(std::is_constructible<sw::SelfBinding, Ready>::value, "A completed builder can construct a SelfBinding");
    static_assert(decltype(CanCreateBinding<sw::SelfBinding, Ready>(0))::value, "A completed builder can be passed to SelfBinding::Create");
    static_assert(std::is_constructible<sw::DataBinding, Ready>::value, "A completed builder can construct a DataBinding");
    static_assert(decltype(CanCreateBinding<sw::DataBinding, Ready>(0))::value, "A completed builder can be passed to DataBinding::Create");
    static_assert(decltype(CanAttach<Ready>(0))::value, "Completed builder can be attached");
    static_assert(!std::is_copy_constructible<Ready>::value, "Converter ownership is exclusive");
}

TEST_CASE("Binding builder defers updates until construction and uses the selected direction")
{
    for (auto mode : {sw::BindingMode::OneTime, sw::BindingMode::OneWay, sw::BindingMode::OneWayToSource, sw::BindingMode::TwoWay}) {
        BindableObject target;
        BindableObject source;
        target.value = 1;
        source.value = 5;
        auto builder = sw::Binding::To(&target, &BindableObject::Value).From(&source, &BindableObject::Value);
        builder.Mode(mode);
        source.Value = 9;
        CHECK_EQ(1, target.value);
        sw::Binding binding(std::move(builder));
        CHECK(binding.GetBindingMode() == mode);
        const int expected = mode == sw::BindingMode::OneWayToSource ? 1 : 9;
        CHECK_EQ(expected, target.value);
        CHECK_EQ(expected, source.value);
    }

    BindableObject target;
    BindableObject source;
    sw::Binding deferred(sw::Binding::To(&BindableObject::Other).From(&BindableObject::Value));
    CHECK(deferred.GetBindingMode() == sw::BindingMode::OneWay);
    CHECK_FALSE(deferred.UpdateTarget());
    source.value = 7;
    deferred.SetBindingObjects(&target, &source);
    CHECK_EQ(7, target.other);
    target.Other = 2;
    CHECK_EQ(7, source.value);
    source.Value = 4;
    CHECK_EQ(4, target.other);
}

TEST_CASE("Binding builder transfers and releases its converter")
{
    int calls = 0;
    int backCalls = 0;
    int destroyed = 0;
    BindableObject target;
    BindableObject source;
    source.text = L"abc";
    auto makeBuilder = [&]() {
        return sw::Binding::To(&target, &BindableObject::Value)
            .From(&source, &BindableObject::Text)
            .WithConverter(std::make_unique<CountingStringIntConverter>(&calls, &backCalls, &destroyed));
    };

    makeBuilder();
    CHECK_EQ(1, destroyed);
    CHECK_EQ(0, calls);
    {
        auto builder = makeBuilder();
        sw::Binding binding(std::move(builder).Mode(sw::BindingMode::TwoWay));
        CHECK_EQ(3, target.value);
        target.Value = 2;
        CHECK_EQ(std::wstring(L"xx"), source.text);
        CHECK_GT(backCalls, 0);
        CHECK_EQ(1, destroyed);
    }
    CHECK_EQ(2, destroyed);

    source.value = 6;
    sw::Binding negated(sw::Binding::To(&target, &BindableObject::Value)
                            .From(&source, &BindableObject::Value)
                            .WithConverter(std::make_unique<sw::NumericNegationConverter<int>>()));
    CHECK_EQ(-6, target.value);
}

TEST_CASE("An exception during the initial update releases the converter and subscriptions")
{
    class ThrowingConverter : public CountingStringIntConverter
    {
    public:
        using CountingStringIntConverter::CountingStringIntConverter;

        int Convert(const std::wstring &) override { throw std::runtime_error("conversion failed"); }
    };

    int calls = 0;
    int backCalls = 0;
    int destroyed = 0;
    BindableObject target;
    BindableObject source;
    auto builder = sw::Binding::To(&target, &BindableObject::Value)
                       .From(&source, &BindableObject::Text)
                       .WithConverter(std::make_unique<ThrowingConverter>(&calls, &backCalls, &destroyed));
    REQUIRE_THROWS_AS(sw::Binding(std::move(builder)), std::runtime_error);
    CHECK_EQ(1, destroyed);
    CHECK_FALSE(source.HasBindingHandlers());
    CHECK_FALSE(target.HasBindingHandlers());
}

TEST_CASE("Legacy factories preserve explicit null converter behavior")
{
    BindableObject target;
    BindableObject source;
    source.value = 8;
    std::unique_ptr<sw::Binding> castable(sw::Binding::Create(
        &BindableObject::Value, &source, &BindableObject::Value, sw::BindingMode::OneWay, nullptr));
    castable->SetTargetObject(&target);
    CHECK_EQ(8, target.value);

    std::unique_ptr<sw::Binding> uncastable(sw::Binding::Create(
        &BindableObject::Other, &BindableObject::Text, sw::BindingMode::TwoWay, nullptr));
    uncastable->SetBindingObjects(&target, &source);
    CHECK_FALSE(uncastable->UpdateTarget());
    CHECK_FALSE(uncastable->UpdateSource());

    std::unique_ptr<sw::SelfBinding> selfBinding(sw::SelfBinding::Create(
        &BindableObject::Other, &BindableObject::Text, sw::BindingMode::TwoWay, nullptr));
    selfBinding->SetTargetObject(&target);
    CHECK_FALSE(selfBinding->UpdateTarget());
    CHECK_FALSE(selfBinding->UpdateSource());

    BindingElement element;
    element.DataContext = sw::Variant::MakeRef(source);
    std::unique_ptr<sw::DataBinding> dataBinding(sw::DataBinding::Create(
        &BindingElement::Value, &BindableObject::Text, sw::BindingMode::TwoWay, nullptr));
    dataBinding->SetTargetObject(&element);
    CHECK_FALSE(dataBinding->UpdateTarget());
    CHECK_FALSE(dataBinding->UpdateSource());
}

TEST_CASE("DataBinding builder defers updates and uses the mounted element's context")
{
    BindableObject configuredSource;
    configuredSource.text = L"unused";
    BindableObject firstContext;
    firstContext.text = L"abc";
    BindableObject secondContext;
    secondContext.text = L"hello";
    BindingElement configuredTarget;
    BindingElement element;
    element.DataContext = sw::Variant::MakeRef(firstContext);

    int calls = 0;
    int backCalls = 0;
    int destroyed = 0;
    {
        sw::DataBinding binding(sw::Binding::To(&configuredTarget, &BindingElement::Value)
                                    .From(&configuredSource, &BindableObject::Text)
                                    .Mode(sw::BindingMode::TwoWay)
                                    .WithConverter(std::make_unique<CountingStringIntConverter>(&calls, &backCalls, &destroyed)));

        CHECK_EQ(nullptr, binding.GetTargetObject());
        CHECK_FALSE(binding.UpdateTarget());
        CHECK_EQ(0, calls);
        CHECK_EQ(0, configuredTarget.value);
        CHECK_FALSE(configuredSource.HasBindingHandlers());

        binding.SetTargetObject(&element);
        CHECK_EQ(3, element.value);
        element.Value = 4;
        CHECK_EQ(std::wstring(L"xxxx"), firstContext.text);

        element.DataContext = sw::Variant::MakeRef(secondContext);
        CHECK_EQ(5, element.value);
        CHECK_FALSE(firstContext.HasBindingHandlers());
        secondContext.Text = L"hi";
        CHECK_EQ(2, element.value);
        CHECK_EQ(std::wstring(L"unused"), configuredSource.text);
        CHECK_EQ(0, destroyed);
    }
    CHECK_EQ(1, destroyed);
    CHECK_FALSE(secondContext.HasBindingHandlers());
}

TEST_CASE("AddBinding attaches a DataBinding built from a property pair")
{
    BindableObject source;
    source.value = 7;
    BindingElement element;

    REQUIRE(element.AddBinding(sw::DataBinding::Create(
        sw::Binding::To(&BindingElement::Value).From(&BindableObject::Value))));
    CHECK_EQ(0, element.value);

    element.DataContext = sw::Variant::MakeRef(source);
    CHECK_EQ(7, element.value);
    element.Value = 10;
    CHECK_EQ(7, source.value);
    source.Value = 11;
    CHECK_EQ(11, element.value);

    REQUIRE(element.RemoveBinding(&BindingElement::Value));
    CHECK_FALSE(source.HasBindingHandlers());
}

TEST_CASE("AddBinding uses the receiving element and follows data context changes")
{
    BindableObject first;
    BindableObject second;
    BindingElement other;
    BindingElement element;
    first.value = 11;
    second.value = 20;
    element.DataContext = sw::Variant::MakeRef(first);
    REQUIRE(element.AddBinding(sw::Binding::To(&other, &BindingElement::Tag).From(&BindableObject::Value)));
    CHECK(other.Tag.Get().IsNull());
    CHECK_EQ(11, element.Tag.Get().DynamicCast<int>());

    element.DataContext = sw::Variant::MakeRef(second);
    CHECK_EQ(20, element.Tag.Get().DynamicCast<int>());
    first.Value = 12;
    CHECK_EQ(20, element.Tag.Get().DynamicCast<int>());
    second.Value = 21;
    CHECK_EQ(21, element.Tag.Get().DynamicCast<int>());

    REQUIRE(element.AddBinding(sw::Binding::To(&other, &BindingElement::Tag).From(&first, &BindableObject::Value)));
    CHECK(other.Tag.Get().IsNull());
    CHECK_EQ(12, element.Tag.Get().DynamicCast<int>());
    second.Value = 22;
    CHECK_EQ(12, element.Tag.Get().DynamicCast<int>());
    first.Value = 13;
    CHECK_EQ(13, element.Tag.Get().DynamicCast<int>());
    CHECK_FALSE(element.AddBinding(sw::Binding::To(&BindableObject::Other).From(&first, &BindableObject::Value)));
}

TEST_CASE("Destroying an element detaches its data context binding")
{
    BindableObject source;
    {
        BindingElement element;
        element.DataContext = sw::Variant::MakeRef(source);
        REQUIRE(element.AddBinding(sw::Binding::To(&BindingElement::Tag).From(&BindableObject::Value)));
        CHECK(source.HasBindingHandlers());
    }
    CHECK_FALSE(source.HasBindingHandlers());
}

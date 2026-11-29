#pragma once

#include "Binding.h"

namespace sw
{
    /**
     * @brief 自绑定类，用于同一对象内部属性之间的绑定
     */
    class SelfBinding final : public BindingBase
    {
    private:
        /**
         * @brief 内部绑定对象
         */
        std::unique_ptr<Binding> _innerBinding;

    public:
        /**
         * @brief 使用绑定初始化器构造自绑定对象
         * @tparam TTarget 目标属性配置类型
         * @tparam TSource 源属性配置类型
         * @param builder 已指定源属性和目标属性的绑定初始化器
         * @note 忽略初始化器中的对象指针。通过SetTargetObject设置对象或将自绑定添加到控件时，才设置两端并首次同步
         * @note 值转换器的生命周期由绑定对象管理
         */
        template <typename TTarget, typename TSource>
        explicit SelfBinding(Binding::Builder<TTarget, TSource, true> builder)
        {
            Binding::ClearBuilderObjects(builder);
            _innerBinding = std::make_unique<Binding>(std::move(builder));
        }

        /**
         * @copydoc sw::BindingBase::UpdateTarget
         */
        virtual bool UpdateTarget() override
        {
            return _innerBinding->UpdateTarget();
        }

        /**
         * @copydoc sw::BindingBase::UpdateSource
         */
        virtual bool UpdateSource() override
        {
            return _innerBinding->UpdateSource();
        }

        /**
         * @copydoc sw::BindingBase::GetTargetPropertyId
         */
        virtual FieldId GetTargetPropertyId() const override
        {
            return _innerBinding->GetTargetPropertyId();
        }

        /**
         * @copydoc sw::BindingBase::GetSourcePropertyId
         */
        virtual FieldId GetSourcePropertyId() const override
        {
            return _innerBinding->GetSourcePropertyId();
        }

        /**
         * @brief 获取绑定模式
         */
        BindingMode GetBindingMode() const
        {
            return _innerBinding->GetBindingMode();
        }

        /**
         * @brief 设置绑定模式
         */
        void SetBindingMode(BindingMode mode)
        {
            _innerBinding->SetBindingMode(mode);
        }

        /**
         * @brief 获取目标对象
         */
        DynamicObject *GetTargetObject() const
        {
            return _innerBinding->GetTargetObject();
        }

        /**
         * @brief 将源和目标设为同一个对象
         * @param target 绑定对象指针，传入nullptr时解除挂载
         * @note 对象更换时，按绑定模式尝试同步属性
         */
        void SetTargetObject(DynamicObject *target)
        {
            _innerBinding->SetBindingObjects(target, target);
        }

    public:
        /**
         * @brief 使用绑定初始化器创建延迟挂载的自绑定对象
         * @tparam TTarget 目标属性配置类型
         * @tparam TSource 源属性配置类型
         * @param builder 已指定源属性和目标属性的绑定初始化器
         * @return 自绑定对象指针，可交由FrameworkElement::AddBinding接管
         * @note 挂载时使用同一个对象作为源和目标
         */
        template <typename TTarget, typename TSource>
        static SelfBinding *Create(Binding::Builder<TTarget, TSource, true> builder)
        {
            return new SelfBinding(std::move(builder));
        }

        /**
         * @brief 创建自绑定对象
         * @param targetProperty 目标属性成员指针
         * @param sourceProperty 源属性成员指针
         * @param mode 绑定模式
         * @param converter 值转换器指针
         * @return 绑定对象指针
         * @note 转换器的生命周期将由绑定对象管理，请勿与其他对象共享
         */
        template <
            typename TTargetObject,
            typename TTargetProperty,
            typename TSourceObject,
            typename TSourceProperty>
        static auto Create(TTargetProperty TTargetObject::*targetProperty,
                           TSourceProperty TSourceObject::*sourceProperty,
                           BindingMode mode,
                           IValueConverter<typename TSourceProperty::TValue, typename TTargetProperty::TValue> *converter = nullptr)
            -> typename std::enable_if<
                _IsProperty<TTargetProperty>::value &&
                    _IsProperty<TSourceProperty>::value &&
                    std::is_base_of<DynamicObject, TTargetObject>::value &&
                    std::is_base_of<DynamicObject, TSourceObject>::value &&
                    BindingCastHelper<typename TSourceProperty::TValue, typename TTargetProperty::TValue>::value,
                SelfBinding *>::type
        {
            return Create(Binding::MakeBuilderWithConverter(targetProperty, sourceProperty, mode, converter));
        }

        /**
         * @brief 创建自绑定对象
         * @param targetProperty 目标属性成员指针
         * @param sourceProperty 源属性成员指针
         * @param mode 绑定模式
         * @param converter 值转换器指针
         * @return 绑定对象指针
         * @note 转换器的生命周期将由绑定对象管理，请勿与其他对象共享
         */
        template <
            typename TTargetObject,
            typename TTargetProperty,
            typename TSourceObject,
            typename TSourceProperty>
        static auto Create(TTargetProperty TTargetObject::*targetProperty,
                           TSourceProperty TSourceObject::*sourceProperty,
                           BindingMode mode,
                           IValueConverter<typename TSourceProperty::TValue, typename TTargetProperty::TValue> *converter)
            -> typename std::enable_if<
                _IsProperty<TTargetProperty>::value &&
                    _IsProperty<TSourceProperty>::value &&
                    std::is_base_of<DynamicObject, TTargetObject>::value &&
                    std::is_base_of<DynamicObject, TSourceObject>::value &&
                    !BindingCastHelper<typename TSourceProperty::TValue, typename TTargetProperty::TValue>::value,
                SelfBinding *>::type
        {
            return Create(Binding::MakeBuilderWithConverter(targetProperty, sourceProperty, mode, converter));
        }
    };
}

#pragma once

#include "FrameworkElement.h"

namespace sw
{
    /**
     * @brief 数据绑定，用于UI元素与DataContext之间的属性绑定
     */
    class DataBinding final : public BindingBase
    {
    private:
        /**
         * @brief 目标元素
         */
        FrameworkElement *_targetElement;

        /**
         * @brief 内部绑定对象
         */
        std::unique_ptr<Binding> _innerBinding;

    private:
        /**
         * @brief 构造函数
         * @param targetElement 目标元素，传入nullptr时延迟设置目标元素
         * @param binding 由DataBinding接管的内部绑定对象
         */
        DataBinding(FrameworkElement *targetElement, std::unique_ptr<Binding> binding)
            : _targetElement(targetElement), _innerBinding(std::move(binding))
        {
            UpdateDataContextBinding();

            try {
                RegisterNotifications();
            } catch (...) {
                UnregisterNotifications();
                throw;
            }
        }

    public:
        /**
         * @brief 使用绑定初始化器构造数据绑定对象
         * @tparam TTarget 目标属性配置类型
         * @tparam TSource 源属性配置类型
         * @param builder 已指定源属性和目标属性的绑定初始化器
         * @note 忽略初始化器中的对象指针。目标元素由SetTargetObject或控件挂载指定
         * @note 源对象随目标元素的CurrentDataContext更新，值转换器的生命周期由绑定对象管理
         */
        template <typename TTarget, typename TSource>
        explicit DataBinding(Binding::Builder<TTarget, TSource, true> builder)
            : DataBinding(nullptr, Binding::MakeDeferredBinding(std::move(builder)))
        {
        }

        /**
         * @brief 析构函数
         */
        virtual ~DataBinding()
        {
            UnregisterNotifications();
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
         * @brief 获取目标元素
         * @return 目标元素指针
         */
        FrameworkElement *GetTargetObject() const
        {
            return _targetElement;
        }

        /**
         * @brief 设置目标元素
         * @param element 目标元素指针
         */
        void SetTargetObject(FrameworkElement *element)
        {
            if (_targetElement != element) {
                UnregisterNotifications();
                _targetElement = element;
                UpdateDataContextBinding();
                RegisterNotifications();
            }
        }

    private:
        /**
         * @brief 注册事件通知
         */
        void RegisterNotifications()
        {
            if (_targetElement == nullptr) {
                return;
            }

            _targetElement->ObjectDead +=
                ObjectDeadEventHandler(*this, &DataBinding::OnTargetElementDead);

            _targetElement->DataContextChanged +=
                DataContextChangedEventHandler(*this, &DataBinding::OnTargetElementDataContextChanged);
        }

        /**
         * @brief 注销事件通知
         */
        void UnregisterNotifications()
        {
            if (_targetElement == nullptr) {
                return;
            }

            _targetElement->ObjectDead -=
                ObjectDeadEventHandler(*this, &DataBinding::OnTargetElementDead);

            _targetElement->DataContextChanged -=
                DataContextChangedEventHandler(*this, &DataBinding::OnTargetElementDataContextChanged);
        }

        /**
         * @brief 更新数据上下文绑定
         */
        void UpdateDataContextBinding()
        {
            if (_targetElement == nullptr) {
                _innerBinding->SetBindingObjects(nullptr, nullptr);
            } else {
                _innerBinding->SetBindingObjects(_targetElement, _targetElement->CurrentDataContext);
            }
        }

        /**
         * @brief 目标元素销毁事件处理函数
         */
        void OnTargetElementDead(INotifyObjectDead &sender, EventArgs &e)
        {
            SetTargetObject(nullptr);
        }

        /**
         * @brief 目标元素数据上下文更改事件处理函数
         */
        void OnTargetElementDataContextChanged(FrameworkElement &sender, DataContextChangedEventArgs &e)
        {
            UpdateDataContextBinding();
        }

    public:
        /**
         * @brief 使用绑定初始化器创建延迟挂载的数据绑定对象
         * @tparam TTarget 目标属性配置类型
         * @tparam TSource 源属性配置类型
         * @param builder 已指定源属性和目标属性的绑定初始化器
         * @return 数据绑定对象指针，可交由FrameworkElement::AddBinding接管
         * @note 挂载时使用目标元素的CurrentDataContext作为源对象
         */
        template <typename TTarget, typename TSource>
        static DataBinding *Create(Binding::Builder<TTarget, TSource, true> builder)
        {
            return new DataBinding(std::move(builder));
        }

        /**
         * @brief 创建数据绑定对象
         * @param targetElement 目标元素
         * @param binding 内部绑定对象
         * @return 绑定对象指针
         * @note 绑定对象不能为nullptr，其生命周期将由DataBinding管理，请勿与其他对象共享
         */
        static DataBinding *Create(FrameworkElement *targetElement, Binding *binding)
        {
            assert(binding != nullptr);
            std::unique_ptr<Binding> owned(binding);
            return new DataBinding(targetElement, std::move(owned));
        }

        /**
         * @brief 创建数据绑定对象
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
                DataBinding *>::type
        {
            return Create(Binding::MakeBuilderWithConverter(targetProperty, sourceProperty, mode, converter));
        }

        /**
         * @brief 创建数据绑定对象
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
                DataBinding *>::type
        {
            return Create(Binding::MakeBuilderWithConverter(targetProperty, sourceProperty, mode, converter));
        }
    };
}

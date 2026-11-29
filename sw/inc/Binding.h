#pragma once

#include "BindingCastHelper.h"
#include "INotifyObjectDead.h"
#include "INotifyPropertyChanged.h"
#include "IValueConverter.h"
#include <memory>

namespace sw
{
    /**
     * @brief 绑定模式枚举
     */
    enum class BindingMode {
        /// 一次性绑定，在绑定创建时更新目标属性值
        OneTime,

        /// 单向，从源到目标
        OneWay,

        /// 单向，从目标到源
        OneWayToSource,

        /// 双向，源和目标相互更新
        TwoWay,
    };

    /**
     * @brief 数据绑定基类
     */
    class BindingBase
    {
    public:
        /**
         * @brief 默认析构函数
         */
        virtual ~BindingBase() = default;

    public:
        /**
         * @brief 更新目标属性的值
         * @return 如果更新成功则返回true，否则返回false
         */
        virtual bool UpdateTarget() = 0;

        /**
         * @brief 更新源属性的值
         * @return 如果更新成功则返回true，否则返回false
         */
        virtual bool UpdateSource() = 0;

        /**
         * @brief 获取目标属性ID
         */
        virtual FieldId GetTargetPropertyId() const = 0;

        /**
         * @brief 获取源属性ID
         */
        virtual FieldId GetSourcePropertyId() const = 0;
    };

    /**
     * @brief 数据绑定类
     * @note 可通过Binding::To和Endpoint::From创建绑定初始化器，再用其构造绑定对象
     */
    class Binding final : public BindingBase
    {
        friend class DataBinding;
        friend class SelfBinding;

    private:
        /**
         * @brief 绑定模式
         */
        BindingMode _mode;

        /**
         * @brief 目标对象
         */
        DynamicObject *_targetObject;

        /**
         * @brief 源对象
         */
        DynamicObject *_sourceObject;

        /**
         * @brief 目标属性ID
         */
        FieldId _targetPropertyId;

        /**
         * @brief 源属性ID
         */
        FieldId _sourcePropertyId;

        /**
         * @brief 绑定对象持有的自定义值转换器，供两个更新委托共用
         */
        std::unique_ptr<void, void (*)(void *)> _converter;

        /**
         * @brief 属性更新委托，依次接受读取对象和写入对象
         */
        using UpdateAction = Action<DynamicObject &, DynamicObject &>;

        /**
         * @brief 将源属性值写入目标属性的委托
         */
        UpdateAction _updateTargetFunc;

        /**
         * @brief 将目标属性值写回源属性的委托
         */
        UpdateAction _updateSourceFunc;

    private:
        // 删除拷贝构造函数
        Binding(const Binding &) = delete;

        // 删除移动构造函数
        Binding(Binding &&) = delete;

        // 删除拷贝赋值运算符
        Binding &operator=(const Binding &) = delete;

        // 删除移动赋值运算符
        Binding &operator=(Binding &&) = delete;

        /**
         * @brief 绑定初始化器的配置项
         * @tparam TTarget 目标属性配置类型
         * @tparam TSource 源属性配置类型
         * @note 调用WithConverter时整体移动配置，以保留已设置的选项
         */
        template <typename TTarget, typename TSource>
        struct BuilderOptions {
            using Converter = IValueConverter<typename TSource::TValue, typename TTarget::TValue>;

            TTarget target;
            TSource source;
            BindingMode mode = BindingMode::OneWay;
            std::unique_ptr<Converter> converter;
        };

    public:
        template <typename T, typename TProperty>
        class Endpoint;

        /**
         * @brief 绑定初始化器，用于设置绑定模式和值转换器
         * @tparam TTarget 目标属性配置类型
         * @tparam TSource 源属性配置类型
         * @tparam Ready 支持默认转换或已调用WithConverter时为true
         * @note 通过Binding::To指定目标属性，再通过Endpoint::From指定源属性
         * @note 默认使用BindingMode::OneWay
         * @note 初始化器仅支持移动，传递命名的初始化器时需使用std::move
         */
        template <typename TTarget, typename TSource, bool Ready>
        class Builder
        {
            friend class Binding;
            friend class FrameworkElement;

            template <typename, typename>
            friend class Endpoint;

            template <typename, typename, bool>
            friend class Builder;

            using Options = BuilderOptions<TTarget, TSource>;
            Options _options;

            explicit Builder(Options options)
                : _options(std::move(options))
            {
            }

        public:
            /**
             * @brief 设置绑定模式
             * @param mode 绑定模式
             * @return 当前初始化器的引用
             */
            Builder &Mode(BindingMode mode) &
            {
                _options.mode = mode;
                return *this;
            }

            /**
             * @brief 设置绑定模式
             * @param mode 绑定模式
             * @return 当前初始化器的右值引用
             */
            Builder &&Mode(BindingMode mode) &&
            {
                _options.mode = mode;
                return std::move(*this);
            }

            /**
             * @brief 设置自定义值转换器
             * @param converter 与源属性和目标属性值类型匹配的转换器
             * @return 包含转换器的绑定初始化器
             * @note 返回的初始化器接管转换器的生命周期，构造绑定时将其所有权转交给绑定对象
             * @note 传入空指针时使用可用的默认转换。属性类型之间没有默认转换时，应传入有效的转换器
             */
            Builder<TTarget, TSource, true> WithConverter(std::unique_ptr<typename Options::Converter> converter) &&
            {
                _options.converter = std::move(converter);
                return Builder<TTarget, TSource, true>(std::move(_options));
            }
        };

        /**
         * @brief 绑定一端的属性配置，包含属性成员指针及其所属对象
         * @tparam T 属性所属类类型
         * @tparam TProperty 属性类型
         */
        template <typename T, typename TProperty>
        class Endpoint
        {
            friend class Binding;
            friend class FrameworkElement;

            template <typename, typename>
            friend class Endpoint;

            static_assert(
                std::is_base_of<DynamicObject, T>::value && _IsProperty<TProperty>::value,
                "Binding requires a property of a DynamicObject");

            /**
             * @brief 属性所属对象，延迟设置时为nullptr
             */
            DynamicObject *_object;

            /**
             * @brief 属性成员指针
             */
            TProperty T::*_property;

            Endpoint(DynamicObject *object, TProperty T::*property)
                : _object(object), _property(property)
            {
            }

        public:
            /**
             * @brief 属性所属类类型
             */
            using TObject = T;

            /**
             * @brief 属性值类型
             */
            using TValue = typename TProperty::TValue;

            /**
             * @brief 指定源对象和源属性
             * @tparam S 源属性所属类类型
             * @tparam P 源属性类型
             * @param source 源对象指针，传入nullptr时延迟设置源对象
             * @param property 源属性成员指针
             * @return 绑定初始化器
             * @note 属性类型之间没有BindingCastHelper提供的默认转换时，需调用WithConverter
             */
            template <typename S, typename P>
            auto From(typename Endpoint<S, P>::TObject *source, P S::*property) const
            {
                using Source = Endpoint<S, P>;
                using Caster = BindingCastHelper<typename P::TValue, TValue>;
                return Builder<Endpoint, Source, Caster::value>({*this, Source(source, property)});
            }

            /**
             * @brief 指定源属性，延迟设置源对象
             * @tparam S 源属性所属类类型
             * @tparam P 源属性类型
             * @param property 源属性成员指针
             * @return 绑定初始化器
             * @note 独立构造绑定后可通过Binding::SetSourceObject设置源对象
             * @note 通过FrameworkElement::AddBinding添加绑定时，源对象随CurrentDataContext更新
             */
            template <typename S, typename P>
            auto From(P S::*property) const
            {
                return From(nullptr, property);
            }
        };

        /**
         * @brief 指定目标对象和目标属性，开始配置绑定
         * @tparam T 目标属性所属类类型
         * @tparam TProperty 目标属性类型
         * @param target 目标对象指针，传入nullptr时延迟设置目标对象
         * @param property 目标属性成员指针
         * @return 目标属性配置，可通过Endpoint::From指定源属性
         */
        template <typename T, typename TProperty>
        static Endpoint<T, TProperty> To(typename Endpoint<T, TProperty>::TObject *target, TProperty T::*property)
        {
            return {target, property};
        }

        /**
         * @brief 指定目标属性，延迟设置目标对象
         * @tparam T 目标属性所属类类型
         * @tparam TProperty 目标属性类型
         * @param property 目标属性成员指针
         * @return 目标属性配置，可通过Endpoint::From指定源属性
         * @note 独立构造绑定后可通过Binding::SetTargetObject设置目标对象
         * @note 通过FrameworkElement::AddBinding添加绑定时，当前元素作为目标对象
         */
        template <typename T, typename TProperty>
        static Endpoint<T, TProperty> To(TProperty T::*property)
        {
            return To(nullptr, property);
        }

        /**
         * @brief 使用绑定初始化器构造绑定对象
         * @tparam TTarget 目标属性配置类型
         * @tparam TSource 源属性配置类型
         * @param builder 已指定源属性和目标属性的绑定初始化器
         * @note 构造时注册可用的通知。当两个对象均已指定时，按绑定模式尝试首次同步
         * @note 值转换器的生命周期由绑定对象管理，源对象和目标对象的生命周期由调用方管理
         */
        template <typename TTarget, typename TSource>
        explicit Binding(Builder<TTarget, TSource, true> builder)
            : _mode(builder._options.mode),
              _targetObject(builder._options.target._object),
              _sourceObject(builder._options.source._object),
              _targetPropertyId(Reflection::GetFieldId(builder._options.target._property)),
              _sourcePropertyId(Reflection::GetFieldId(builder._options.source._property)),
              _converter(builder._options.converter.release(), [](void *ptr) {
                  delete static_cast<typename BuilderOptions<TTarget, TSource>::Converter *>(ptr);
              })
        {
            using Converter = typename BuilderOptions<TTarget, TSource>::Converter;
            using Caster    = BindingCastHelper<typename TSource::TValue, typename TTarget::TValue>;

            auto target = builder._options.target._property;
            auto source = builder._options.source._property;

            if (auto converter = static_cast<Converter *>(_converter.get())) {
                _updateTargetFunc = MakeUpdate(source, target, [converter](auto &&value) { return converter->Convert(value); });
                _updateSourceFunc = MakeUpdate(target, source, [converter](auto &&value) { return converter->ConvertBack(value); });
            } else {
                SetDefaultUpdates<Caster>(target, source, std::integral_constant<bool, Caster::value>{});
            }

            try {
                RegisterNotifications();
                OnBindingChanged();
            } catch (...) {
                UnregisterNotifications();
                throw;
            }
        }

        /**
         * @brief 析构函数
         */
        virtual ~Binding()
        {
            UnregisterNotifications();
        }

        /**
         * @copydoc sw::BindingBase::UpdateTarget
         */
        virtual bool UpdateTarget() override
        {
            if (_targetObject && _sourceObject && _updateTargetFunc) {
                _updateTargetFunc(*_sourceObject, *_targetObject);
                return true;
            }
            return false;
        }

        /**
         * @copydoc sw::BindingBase::UpdateSource
         */
        virtual bool UpdateSource() override
        {
            if (_targetObject && _sourceObject && _updateSourceFunc) {
                _updateSourceFunc(*_targetObject, *_sourceObject);
                return true;
            }
            return false;
        }

        /**
         * @copydoc sw::BindingBase::GetTargetPropertyId
         */
        virtual FieldId GetTargetPropertyId() const override
        {
            return _targetPropertyId;
        }

        /**
         * @copydoc sw::BindingBase::GetSourcePropertyId
         */
        virtual FieldId GetSourcePropertyId() const override
        {
            return _sourcePropertyId;
        }

        /**
         * @brief 获取绑定模式
         */
        BindingMode GetBindingMode() const
        {
            return _mode;
        }

        /**
         * @brief 获取目标对象
         */
        DynamicObject *GetTargetObject() const
        {
            return _targetObject;
        }

        /**
         * @brief 获取源对象
         */
        DynamicObject *GetSourceObject() const
        {
            return _sourceObject;
        }

        /**
         * @brief 修改绑定模式
         */
        void SetBindingMode(BindingMode mode)
        {
            if (_mode != mode) {
                _mode = mode;
                OnBindingChanged();
            }
        }

        /**
         * @brief 修改目标对象
         */
        void SetTargetObject(DynamicObject *target)
        {
            if (_targetObject != target) {
                UnregisterNotifications();
                _targetObject = target;
                RegisterNotifications();
                OnBindingChanged();
            }
        }

        /**
         * @brief 修改源对象
         */
        void SetSourceObject(DynamicObject *source)
        {
            if (_sourceObject != source) {
                UnregisterNotifications();
                _sourceObject = source;
                RegisterNotifications();
                OnBindingChanged();
            }
        }

        /**
         * @brief 修改目标对象和源对象
         */
        void SetBindingObjects(DynamicObject *target, DynamicObject *source)
        {
            if (_targetObject != target ||
                _sourceObject != source) //
            {
                UnregisterNotifications();
                _targetObject = target;
                _sourceObject = source;
                RegisterNotifications();
                OnBindingChanged();
            }
        }

    private:
        /**
         * @brief 注册属性更改通知
         */
        void RegisterNotifications()
        {
            INotifyPropertyChanged *targetNotifObj = nullptr;
            INotifyPropertyChanged *sourceNotifObj = nullptr;

            if (_targetObject != nullptr && _targetObject->IsType(&targetNotifObj)) {
                targetNotifObj->PropertyChanged +=
                    PropertyChangedEventHandler(*this, &Binding::OnTargetPropertyChanged);
            }
            if (_sourceObject != nullptr && _sourceObject->IsType(&sourceNotifObj)) {
                sourceNotifObj->PropertyChanged +=
                    PropertyChangedEventHandler(*this, &Binding::OnSourcePropertyChanged);
            }

            INotifyObjectDead *targetNotifObjDead = nullptr;
            INotifyObjectDead *sourceNotifObjDead = nullptr;

            if (_targetObject != nullptr && _targetObject->IsType(&targetNotifObjDead)) {
                targetNotifObjDead->ObjectDead +=
                    ObjectDeadEventHandler(*this, &Binding::OnTargetObjectDead);
            }
            if (_sourceObject != nullptr && _sourceObject->IsType(&sourceNotifObjDead)) {
                sourceNotifObjDead->ObjectDead +=
                    ObjectDeadEventHandler(*this, &Binding::OnSourceObjectDead);
            }
        }

        /**
         * @brief 注销属性更改通知
         */
        void UnregisterNotifications()
        {
            INotifyPropertyChanged *targetNotifObj = nullptr;
            INotifyPropertyChanged *sourceNotifObj = nullptr;

            if (_targetObject != nullptr && _targetObject->IsType(&targetNotifObj)) {
                targetNotifObj->PropertyChanged -=
                    PropertyChangedEventHandler(*this, &Binding::OnTargetPropertyChanged);
            }
            if (_sourceObject != nullptr && _sourceObject->IsType(&sourceNotifObj)) {
                sourceNotifObj->PropertyChanged -=
                    PropertyChangedEventHandler(*this, &Binding::OnSourcePropertyChanged);
            }

            INotifyObjectDead *targetNotifObjDead = nullptr;
            INotifyObjectDead *sourceNotifObjDead = nullptr;

            if (_targetObject != nullptr && _targetObject->IsType(&targetNotifObjDead)) {
                targetNotifObjDead->ObjectDead -=
                    ObjectDeadEventHandler(*this, &Binding::OnTargetObjectDead);
            }
            if (_sourceObject != nullptr && _sourceObject->IsType(&sourceNotifObjDead)) {
                sourceNotifObjDead->ObjectDead -=
                    ObjectDeadEventHandler(*this, &Binding::OnSourceObjectDead);
            }
        }

        /**
         * @brief 目标属性更改处理函数
         */
        void OnTargetPropertyChanged(INotifyPropertyChanged &sender, PropertyChangedEventArgs &e)
        {
            if (e.propertyId != _targetPropertyId) {
                return;
            }

            if (_mode == BindingMode::TwoWay ||
                _mode == BindingMode::OneWayToSource) {
                UpdateSource();
            }
        }

        /**
         * @brief 源属性更改处理函数
         */
        void OnSourcePropertyChanged(INotifyPropertyChanged &sender, PropertyChangedEventArgs &e)
        {
            if (e.propertyId != _sourcePropertyId) {
                return;
            }

            if (_mode == BindingMode::TwoWay ||
                _mode == BindingMode::OneWay) {
                UpdateTarget();
            }
        }

        /**
         * @brief 目标对象销毁处理函数
         */
        void OnTargetObjectDead(INotifyObjectDead &sender, EventArgs &e)
        {
            SetTargetObject(nullptr);
        }

        /**
         * @brief 源对象销毁处理函数
         */
        void OnSourceObjectDead(INotifyObjectDead &sender, EventArgs &e)
        {
            SetSourceObject(nullptr);
        }

        /**
         * @brief 绑定创建和发生更改时调用
         */
        void OnBindingChanged()
        {
            switch (_mode) {
                case BindingMode::OneTime:
                case BindingMode::OneWay:
                case BindingMode::TwoWay: {
                    UpdateTarget();
                    break;
                }
                case BindingMode::OneWayToSource: {
                    UpdateSource();
                    break;
                }
            }
        }

        /**
         * @brief 创建从一个属性读取、转换并写入另一个属性的委托
         * @param readProperty 读取端的属性成员指针
         * @param writeProperty 写入端的属性成员指针
         * @param convert 属性值转换函数
         * @return 属性更新委托，读取端不可读或写入端不可写时返回空委托
         */
        template <typename TRead, typename TWrite, typename TConvert>
        static UpdateAction MakeUpdate(TRead readProperty, TWrite writeProperty, TConvert convert)
        {
            auto getter = Reflection::GetPropertyGetter(readProperty);
            auto setter = Reflection::GetPropertySetter(writeProperty);

            if (!getter || !setter) {
                return nullptr;
            }
            return [getter = std::move(getter), setter = std::move(setter), convert](DynamicObject &from, DynamicObject &to) {
                setter(to, convert(getter(from)));
            };
        }

        /**
         * @brief 使用BindingCastHelper设置两个方向的默认更新委托
         */
        template <typename Caster, typename TTarget, typename TSource>
        void SetDefaultUpdates(TTarget target, TSource source, std::true_type)
        {
            _updateTargetFunc = MakeUpdate(source, target, [](auto &&value) { return Caster::Convert(std::forward<decltype(value)>(value)); });
            _updateSourceFunc = MakeUpdate(target, source, [](auto &&value) { return Caster::ConvertBack(std::forward<decltype(value)>(value)); });
        }

        /**
         * @brief 属性类型之间没有默认转换时保留空委托
         * @note 保留旧Create接口在显式传入空转换器时两个方向均无法更新的行为
         */
        template <typename Caster, typename TTarget, typename TSource>
        void SetDefaultUpdates(TTarget, TSource, std::false_type)
        {
        }

        /**
         * @brief 使用初始化器创建延迟挂载的绑定对象
         * @param builder 绑定初始化器
         * @return 尚未指定源对象和目标对象的绑定对象
         * @note 构造前清空对象指针，属性和其他选项随初始化器一并传入
         */
        template <typename TTarget, typename TSource>
        static std::unique_ptr<Binding> MakeDeferredBinding(Builder<TTarget, TSource, true> &&builder)
        {
            builder._options.target._object = nullptr;
            builder._options.source._object = nullptr;
            return std::make_unique<Binding>(std::move(builder));
        }

        /**
         * @brief 将旧Create接口的属性、模式和转换器转为绑定初始化器
         * @param targetProperty 目标属性成员指针
         * @param sourceProperty 源属性成员指针
         * @param mode 绑定模式
         * @param converter 转交给初始化器的值转换器指针
         * @return 绑定初始化器
         */
        template <typename TTarget, typename TSource, typename TConverter>
        static auto MakeBuilderWithConverter(TTarget targetProperty, TSource sourceProperty,
                                             BindingMode mode, TConverter *converter)
        {
            return To(targetProperty).From(sourceProperty).Mode(mode).WithConverter(std::unique_ptr<TConverter>(converter));
        }

        /**
         * @brief 使用旧Create接口的参数创建绑定对象
         * @param target 目标对象指针
         * @param targetProperty 目标属性成员指针
         * @param source 源对象指针
         * @param sourceProperty 源属性成员指针
         * @param mode 绑定模式
         * @param converter 转交给绑定对象的值转换器指针
         * @return 绑定对象指针
         */
        template <typename TTarget, typename TSource, typename TConverter>
        static Binding *CreateWithConverter(DynamicObject *target, TTarget targetProperty,
                                            DynamicObject *source, TSource sourceProperty,
                                            BindingMode mode, TConverter *converter)
        {
            auto builder = MakeBuilderWithConverter(targetProperty, sourceProperty, mode, converter);

            builder._options.target._object = target;
            builder._options.source._object = source;
            return new Binding(std::move(builder));
        }

        /**
         * @brief 按属性类型和默认转换的可用性约束旧Create重载
         */
        template <typename TTargetObject, typename TTargetProperty, typename TSourceObject, typename TSourceProperty, bool DefaultCast>
        using EnableCreate = typename std::enable_if<
            _IsProperty<TTargetProperty>::value && _IsProperty<TSourceProperty>::value &&
                std::is_base_of<DynamicObject, TTargetObject>::value && std::is_base_of<DynamicObject, TSourceObject>::value &&
                (BindingCastHelper<typename TSourceProperty::TValue, typename TTargetProperty::TValue>::value == DefaultCast),
            Binding *>::type;

    public:
        /**
         * @brief 创建绑定对象
         * @param target 目标对象指针
         * @param targetProperty 目标属性成员指针
         * @param source 源对象指针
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
        static auto Create(DynamicObject *target, TTargetProperty TTargetObject::*targetProperty,
                           DynamicObject *source, TSourceProperty TSourceObject::*sourceProperty,
                           BindingMode mode,
                           IValueConverter<typename TSourceProperty::TValue, typename TTargetProperty::TValue> *converter = nullptr)
            -> EnableCreate<TTargetObject, TTargetProperty, TSourceObject, TSourceProperty, true>
        {
            return CreateWithConverter(target, targetProperty, source, sourceProperty, mode, converter);
        }

        /**
         * @brief 创建延迟绑定对象
         * @param targetProperty 目标属性成员指针
         * @param source 源对象指针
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
                           DynamicObject *source,
                           TSourceProperty TSourceObject::*sourceProperty,
                           BindingMode mode,
                           IValueConverter<typename TSourceProperty::TValue, typename TTargetProperty::TValue> *converter = nullptr)
            -> EnableCreate<TTargetObject, TTargetProperty, TSourceObject, TSourceProperty, true>
        {
            return Create(nullptr, targetProperty, source, sourceProperty, mode, converter);
        }

        /**
         * @brief 创建延迟绑定对象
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
            -> EnableCreate<TTargetObject, TTargetProperty, TSourceObject, TSourceProperty, true>
        {
            return Create(nullptr, targetProperty, nullptr, sourceProperty, mode, converter);
        }

        /**
         * @brief 创建绑定对象
         * @param target 目标对象指针
         * @param targetProperty 目标属性成员指针
         * @param source 源对象指针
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
        static auto Create(DynamicObject *target, TTargetProperty TTargetObject::*targetProperty,
                           DynamicObject *source, TSourceProperty TSourceObject::*sourceProperty,
                           BindingMode mode,
                           IValueConverter<typename TSourceProperty::TValue, typename TTargetProperty::TValue> *converter)
            -> EnableCreate<TTargetObject, TTargetProperty, TSourceObject, TSourceProperty, false>
        {
            return CreateWithConverter(target, targetProperty, source, sourceProperty, mode, converter);
        }

        /**
         * @brief 创建延迟绑定对象
         * @param targetProperty 目标属性成员指针
         * @param source 源对象指针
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
                           DynamicObject *source,
                           TSourceProperty TSourceObject::*sourceProperty,
                           BindingMode mode,
                           IValueConverter<typename TSourceProperty::TValue, typename TTargetProperty::TValue> *converter)
            -> EnableCreate<TTargetObject, TTargetProperty, TSourceObject, TSourceProperty, false>
        {
            return Create(nullptr, targetProperty, source, sourceProperty, mode, converter);
        }

        /**
         * @brief 创建延迟绑定对象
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
            -> EnableCreate<TTargetObject, TTargetProperty, TSourceObject, TSourceProperty, false>
        {
            return Create(nullptr, targetProperty, nullptr, sourceProperty, mode, converter);
        }
    };
}

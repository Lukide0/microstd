#ifndef MICROSTD_TYPES_TRAITS_H
#define MICROSTD_TYPES_TRAITS_H

namespace microstd::types {

/**
 * @brief Represents a compile-time true boolean value.
 */
struct true_type {
    static constexpr bool value = true;
};

/**
 * @brief Represents a compile-time false boolean value.
 */
struct false_type {
    static constexpr bool value = false;
};

//-- is_same ------------------------------------------------------------------

/**
 * @brief Compile-time check if two types are the same.
 * @tparam T First type
 * @tparam V Second type
 */
template <typename T, typename V> struct are_same : false_type { };

/**
 * @brief Compile-time check if two types are the same.
 * @tparam T First type
 * @tparam V Second type
 */
template <typename T> struct are_same<T, T> : true_type { };

/** @brief Helper constant for `are_same` */
template <typename T, typename V> constexpr auto are_same_v = are_same<T, V>::value;

//-- remove_ref ---------------------------------------------------------------

/**
 * @brief Remove reference qualifiers from a type.
 *
 * @tparam T Type to process
 */
template <typename T> struct remove_ref {
    using type = T;
};

template <typename T> struct remove_ref<T&> {
    using type = T;
};

template <typename T> struct remove_ref<T&&> {
    using type = T;
};

/** @brief Helper alias for `remove_ref` */
template <typename T> using remove_ref_t = remove_ref<T>::type;

//-- remove_const -------------------------------------------------------------

/**
 * @brief Remove const qualifier from a type.
 *
 * @tparam T Type to process
 */
template <typename T> struct remove_const {
    using type = T;
};

template <typename T> struct remove_const<const T> {
    using type = T;
};

/** @brief Helper alias for `remove_const` */
template <typename T> using remove_const_t = remove_const<T>::type;

//-- remove_ptrs --------------------------------------------------------------
/**
 * @brief Remove all pointers from a type.
 * @tparam T Type to process
 */
template <typename T> struct remove_ptrs {
    using type = T;
};

template <typename T> struct remove_ptrs<T*> {
    using type = remove_ptrs<T>;
};

template <typename T> struct remove_ptrs<T* const> {
    using type = remove_ptrs<T>;
};

template <typename T> struct remove_ptrs<T* volatile> {
    using type = remove_ptrs<T>;
};

template <typename T> struct remove_ptrs<T* const volatile> {
    using type = remove_ptrs<T>;
};

/** @brief Helper alias for `remove_ptrs` */
template <typename T> using remove_ptrs_t = remove_ptrs<T>::type;

//-- remove_cref --------------------------------------------------------------

/**
 * @brief Remove const and reference qualifiers from a type.
 *
 * @tparam T Type to process
 */
template <typename T> struct remove_cref {
    using type = remove_const<T>::type;
};

template <typename T> struct remove_cref<T&&> {
    using type = remove_const<T>::type;
};

template <typename T> struct remove_cref<T&> {
    using type = remove_const<T>::type;
};

/** @brief Helper alias for `remove_cref` */
template <typename T> using remove_cref_t = remove_cref<T>::type;

//-- declval -------------------------------------------------------------------

/**
 * @brief Obtain a reference to an object of type T without constructing it.
 *
 * @tparam T Type to obtain
 * @return Rvalue reference to T
 */
template <typename T> constexpr T&& declval() { static_assert(sizeof(T) == 0); }

//-- are_similar ---------------------------------------------------------------

/**
 * @brief Compile-time check if two types are "similar".
 *
 * Similarity ignores const and reference qualifiers.
 *
 * @tparam T First type
 * @tparam V Second type
 */
template <typename T, typename V> struct are_similar {
    static constexpr bool value = are_same_v<remove_cref_t<T>, remove_cref_t<V>>;
};

/** @brief Helper constant for `are_similar` */
template <typename T, typename V> constexpr auto are_similar_v = are_similar<T, V>::value;

//-- is_convertible_to ---------------------------------------------------------

/**
 * @brief Compile-time check if `From` is convertible to `To`.
 *
 * @tparam From Source type
 * @tparam To Target type
 */
template <typename From, typename To> struct is_convertible {
private:
    static void test(To);

    template <typename F> static auto check(int) -> decltype(test(declval<F>()), char(0));

    template <typename> static auto check(...) -> int;

public:
    static constexpr bool value = sizeof(check<From>(0)) == sizeof(char);
};

/** @brief Helper constant for `is_convertible` */
template <typename From, typename To> constexpr bool is_convertible_v = is_convertible<From, To>::value;

//-- is_destructible -----------------------------------------------------------

/**
 * @brief Compile-time check if a type has a valid destructor.
 * @tparam T Type to check
 */
template <typename T> struct is_destructible {
    static constexpr bool value = requires(T obj) { obj.~T(); };
};

/** @brief Helper constant for `is_destructible` */
template <typename T> inline constexpr bool is_destructible_v = is_destructible<T>::value;

}

#endif

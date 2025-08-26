#ifndef __sets_h__
#define __sets_h__
#include <functional>
#include <vector>
#include <list>

namespace sets
{
    template <class T>
    class Wrap
    {
        T value;
    public:
        Wrap(T value) : value{ value } { }
        T operator*() const { return value; }
        operator T() const { return value; }
    };

    template <class Src, class Predicate>
    struct WhereStratC
    {
        Src src;
        Predicate predicate;

        size_t Count() const
        {
            size_t result = 0;
            src.ForEach([this, &result](const auto& element) { if (predicate(element)) ++result; });
            return result;
        }

        template <class Action>
        void ForEach(const Action& action) const
        {
            src.ForEach(
                [this, &action](auto&& element) {
                    if(predicate(element))
                        action(element);
                }
            );
        }
    };

    template <class Src, class Converter>
    struct SelectStratC
    {
        Src src;
        Converter converter;

        size_t Count() const
        {
            return src.Count();
        }

        template <class Action>
        void ForEach(const Action& action) const
        {
            src.ForEach([this, &action](auto&& element) { action(converter(std::forward<decltype(element)>(element)));});
        }
    };
    
    template <class ForEachT, class CountT>
    struct SetStratC
    {
        CountT count;
        ForEachT forEach;
        
        size_t Count() const { return count(); }
        
        template <class Action>
        void ForEach(const Action& action) const { forEach(action); }
    };

    template <class ForEach, class CountT>
    SetStratC<ForEach, CountT> CreateSetStrat(CountT count, ForEach forEach)
    { return { std::move(count), std::move(forEach) }; }

    template <class Strat>
    struct SetC;

    template <class Strat>
    SetC<Strat> CreateSet(Strat&& strat) { return { std::move(strat) }; }

    template <class Strat>
    struct SetC : public Strat
    {
        SetC(Strat&& strat) : Strat{ std::move(strat) } { }

        template <class Predicate>
        SetC<WhereStratC<const Strat&, const Predicate&>> Where(const Predicate& predicate) const
        { return { { *this, predicate } }; }

        template <class Converter>
        SetC<SelectStratC<const Strat&, const Converter&>> Select(const Converter& converter) const
        { return { { *this, converter } }; }

        template <class Converter>
        SetC<SelectStratC<const Strat&, Converter>> Select(Converter&& converter) const
        {
            return { { *this, std::move(converter) } };
        }

        template <class T>
        std::vector<T> ToVector() const
        {
            std::vector<T> result;
            result.reserve(Strat::Count());
            Strat::ForEach(
                [&result](auto&& element) {
                    result.push_back(std::forward<decltype(element)>(element));
                }
            );
            return result;
        }

        template <class T>
        std::list<T> ToList() const
        {
            std::list<T> result;
            Strat::ForEach([&result](auto&& element) { result.push_back(element); });
            return result;
        }

        template <class T, class Func>
        T Aggregate(T initial, const Func& func)
        {
            T result = std::move(initial);
            Strat::ForEach([&func, &result](auto&& e) { func(e, result); });
            return result;
        }
    };

    template <class Src>
    struct StdContainerStratC
    {
        Src src;

        size_t Count() const
        {
            return src.size();
        }

        template <class Action>
        void ForEach(const Action& action) const
        {
            for (auto i = src.begin(); i != src.end(); ++i)
                action(*i);
        }
    };

    template <class Src>
    struct VectorStratC
    {
        Src src;

        size_t Count() const
        {
            return src.size();
        }

        template <class Action>
        void ForEach(const Action& action) const
        {
            for (auto i = src.begin(); i != src.end(); ++i)
                action(*i);
        }

        auto Slice(size_t parts) const
        {
            return
                CreateSet(
                    CreateSetStrat(
                        [parts]() { return parts; },
                        [parts, &src = this->src](const auto& action) {
                            for (size_t i = 0; i < parts; ++i) {
                                auto begin = src.begin() + size_t(double(src.size()) / parts * i);
                                auto end   = src.begin() + size_t(double(src.size()) / parts * (i + 1));
                                action(
                                    CreateSet(
                                        CreateSetStrat(
                                            [size = end - begin]() -> size_t { return size; },
                                            [begin, end](const auto& action) {
                                                for (auto i = begin; i != end; ++i)
                                                    action(*i);
                                            }
                                        )
                                    )
                                );
                            }
                        }
                    )
                );
        }
    };

    template <class T>
    SetC<VectorStratC<std::vector<T>&>> Set(std::vector<T>& src)
    {
        return { { src } };
    }


    template <class T>
    SetC<VectorStratC<const std::vector<T>&>> Set(const std::vector<T>& src)
    {
        return { { src } };
    }

    template <class T>
    SetC<VectorStratC<std::vector<T>>> Set(std::vector<T>&& init)
    {
        return { { std::move(init) } };
    }

    template <class T>
    SetC<StdContainerStratC<std::list<T>&>> Set(std::list<T>& src)
    {
        return { { src } };
    }


    template <class T>
    SetC<StdContainerStratC<const std::list<T>&>> Set(const std::list<T>& src)
    {
        return { { src } };
    }

    template <class T>
    auto Range(T begin, T end)
    {
        return
            CreateSet(
                CreateSetStrat(
                    [begin, end]() -> size_t { return end - begin; },
                    [begin, end](const auto& action) { for (T i = begin; i != end; ++i) action(i); }
                )
            );
    }
}
#endif

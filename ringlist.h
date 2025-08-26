#ifndef __ringlist_h__
#define __ringlist_h__
#include <functional>

template <class T>
struct RingListNode
{
    T value;
    RingListNode<T>* next;
    RingListNode<T>* prev;

    RingListNode()
    {
        next = this;
        prev = this;
    }

    template <class ... Args>
    RingListNode(Args&& ... args) : value(std::forward<Args>(args)...)
    {
        next = this;
        prev = this;
    }

    RingListNode(const T& value) : value(value)
    {
        next = this;
        prev = this;
    }

    RingListNode(T&& value) : value{std::move(value)}
    {
        next = this;
        prev = this;
    }

    ~RingListNode()
    {
        prev->next = nullptr;
        delete next;
    }

    inline void Add(RingListNode<T>* node)
    {
        node->next = this;
        node->prev = prev;
        prev->next = node;
        prev = node;
    }

    void Add(const T& value) { Add(new RingListNode<T>(value)); }

    void Add(T&& value) { Add(new RingListNode<T>(std::move(value))); }

    template <class ... Args>
    void Add(Args&& ... args) { Add(new RingListNode<T>(std::forward<Args>(args)...)); }
};

template <class T>
class RingListEnumerator
{
    mutable RingListNode<T>* first;
    int nodesCount;
public:
    RingListEnumerator(RingListNode<T>* first, int nodesCount) : first{ first }, nodesCount{ nodesCount }
    { }

    int Count() const { return nodesCount; }

    T& Current() const { return first->value; }

    void Next() const { first = first->next; }

    void ForEach(std::function<void(T&)> func) const
    {
        for(int i = 0; i < nodesCount; ++i)
        {
            func(first->value);
            Next();
        }
    }
};

struct NoAddStrat
{
    template <class T>
    void Add(const T&, int) { }
};

template <class T, class AddStrat = NoAddStrat>
class RingList : public AddStrat
{
    RingListNode<T>* first;
    int nodesCount;
public:
    typedef RingListEnumerator<T> Enumerator;
    RingList() : first{ nullptr }, nodesCount{ 0 } {}

    RingList(const RingList<T, AddStrat>& other) : first{ nullptr }, nodesCount{ 0 }, AddStrat { other }
    { other.GetEnumerator().ForEach([this](const T& value) { Add(value); }); }

    RingList(RingList<T, AddStrat>&& other) : first{ other.first }, nodesCount{ other.nodesCount }, AddStrat{ (AddStrat&&)other }
    {
        other.first = nullptr;
        other.nodesCount = 0;
    }

    RingList<T, AddStrat>& operator=(const RingList<T, AddStrat>& other)
    {
        if (nodesCount) delete first;
        ((AddStrat&)*this) = other;
        nodesCount = 0;
        other.ForEach([this](const T& value) { Add(value); });
        return *this;
    }

    RingList<T, AddStrat>& operator=(RingList<T, AddStrat>&& other)
    {
        std::swap(first, other.first);
        std::swap(nodesCount, other.nodesCount);
        std::swap((AddStrat&)*this, (AddStrat&)other);
        return *this;
    }

    RingList(std::initializer_list<T> init) : first{ nullptr }, nodesCount{ 0 }
    {
        for (auto i = init.begin(); i != init.end(); ++i)
            Add(*i);
    }

    ~RingList()
    { if(nodesCount) delete first; }

    int Count() const { return nodesCount; }

    void Add(RingListNode<T>* node)
    {
        AddStrat::Add(node->value, this->nodesCount);
        if(this->nodesCount)
            this->first->Add(node);
        else
            this->first = node;
        ++this->nodesCount;
    }

    void Add(const T& value) { Add(new RingListNode<T>(value)); }

    void Add(T&& value) { Add(new RingListNode<T>(std::move(value))); }

    template <class ... Args>
    void Add(Args&& ... args) { Add(new RingListNode<T>(std::forward<Args>(args)...)); }
    
    Enumerator GetEnumerator() const { return { first, nodesCount }; }

    operator Enumerator() const { return GetEnumerator(); }

    void ForEach(std::function<void(T&)> func)
    { GetEnumerator().ForEach(std::move(func)); }

    void ForEach(std::function<void(const T&)> func) const
    { GetEnumerator().ForEach(std::move(func)); }
};

#endif
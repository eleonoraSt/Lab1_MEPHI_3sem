#ifndef ISET_H
#define ISET_H

#include <string>
#include <functional>

template <class T>
class ISet {
public:
    virtual ~ISet() {}

    virtual int GetCount() = 0;
    virtual bool IsEmpty();
    virtual bool HasElement(T element) = 0;
    virtual bool IsSubsetOf(ISet<T>* set) = 0;

    virtual ISet<T>* Union(ISet<T>* set) = 0;
    virtual ISet<T>* Intersect(ISet<T>* set) = 0;
    virtual ISet<T>* Difference(ISet<T>* set) = 0;

    virtual ISet<T>* Map(const std::function<T(T)>& func) = 0;
    virtual ISet<T>* Where(const std::function<bool(T)>& func) = 0;
    virtual T Reduce(const std::function<T(T, T)>& func, T initial) = 0;

    virtual std::string ToString(const std::function<std::string(T)>& toText) = 0;
    virtual void FromString(std::string text, const std::function<T(std::string)>& fromText) = 0;

    virtual bool operator==(ISet<T>& set) = 0;
};

template <class T>
bool ISet<T>::IsEmpty() {
    return GetCount() == 0;
}

#endif // ISET_H

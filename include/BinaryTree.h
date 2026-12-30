#ifndef BINARYTREE_H
#define BINARYTREE_H

#include <string>
#include <sstream>
#include <utility>  // move
#include <functional>
#include "UnqPtr.h"

#define ARBITRARY_ORDER "LCR"  // для случаев, когда обход неважен

template <class T>
class BinaryTree {
private:
    struct Node {
        T val;
        UnqPtr<Node> left;
        UnqPtr<Node> right;
        int height;
    };

    UnqPtr<Node> head;
    std::function<int(T, T)> cmp;
    /*
     * -1 - a < b
     * 0  - a = b
     * 1  - a > b
     */

    static int nodeHeight(UnqPtr<Node>& node) {return node.isNull() ? 0 : node->height;}

    static int updateNodeHeight(UnqPtr<Node>& node) {
        int leftHeight = nodeHeight(node->left), rightHeight = nodeHeight(node->right);
        node->height = leftHeight > rightHeight ? ++leftHeight : ++rightHeight;
    }

    void Reset() {head = UnqPtr<Node>();}

    void Add(T item, UnqPtr<Node>& place) {
        Node node = {item, UnqPtr<Node>(), UnqPtr<Node>(), 1};
        place = make_unq<Node>(std::move(node));
    }

    UnqPtr<Node>* SearchNode(T item, UnqPtr<Node>& root) {
        UnqPtr<Node>* address = &root;
        int compared;
        while (!(address->isNull())) {
            compared = cmp(item, (*address)->val);
            if (compared == 0) return address;
            address = compared == -1 ? &((*address)->left) : &((*address)->right);
        }
        return nullptr;  // не нашлось
    }

    UnqPtr<Node>* SearchNodeWToBalance(T item, UnqPtr<UnqPtr<Node>*>* toBalance, int* size) {
        // поиск для целей удаления начинается всегда с корня
        *size = 0;
        UnqPtr<Node>* address = &head;
        int compared;
        while (!(address->isNull())) {
            compared = cmp(item, (*address)->val);
            if (compared == 0) return address;
            (*toBalance)[*size] = address;  // в противном случае добавляем в список пройденных узлов
            (*size)++;
            address = compared == -1 ? &((*address)->left) : &((*address)->right);
        }
        return nullptr;  // не нашлось
    }

    void BalanceNode(UnqPtr<Node>& node) {  // возвращает высоту ветки
        int leftHeight = nodeHeight(node->left);
        int rightHeight = nodeHeight(node->right);
        if (leftHeight > rightHeight + 1) {
            UnqPtr<Node> newRoot = std::move(node->left);
            node->left = std::move(newRoot->right);
            newRoot->right = std::move(node);
            node = std::move(newRoot);
            updateNodeHeight(node->right);
        } else if (rightHeight > leftHeight + 1) {
            UnqPtr<Node> newRoot = std::move(node->right);
            node->right = std::move(newRoot->left);
            newRoot->left = std::move(node);
            node = std::move(newRoot);
            updateNodeHeight(node->left);
        }
        updateNodeHeight(node);
    }

    /*void Balance() {  // автоматическая балансировка
        BalanceNode(head);
    }*/

    int Balance(UnqPtr<UnqPtr<Node>*>& toBalance, int size) {
        for (int index = size - 1; index >= 0; size++) {
            BalanceNode(*(toBalance[index]));
        }
    }

    int CountAfter(UnqPtr<Node>& node) {
        int left = node->left.isNull() ? 0 : CountAfter(node->left);
        int right = node->right.isNull() ? 0 : CountAfter(node->right);
        return left + right + 1;
    }

    void Traverse(UnqPtr<Node>& node, std::function<void(T)> func, const char* order) {
        if (node.isNull()) return;
        for (int index = 0; index < 3; index++) {
            switch (order[index]) {
            case 'L':
                Traverse(node->left, func, order);
                break;
            case 'R':
                Traverse(node->right, func, order);
                break;
            default:
                func(node->val);
                break;
            }
        }
    }

    void ToStringPair(UnqPtr<Node>& node, std::ostringstream& textOut, std::function<std::string(T)> toText) {
        // Формат: "{parent : child}, "
        if (!(node->left.isNull())) {
            textOut << "{" << toText(node->val) << " : " << toText(node->left->val) << "}, ";
            ToStringPair(node->left, textOut, toText);
        }
        if (!(node->right.isNull())) {
            textOut << "{" << toText(node->val) << " : " << toText(node->right->val) << "}, ";
            ToStringPair(node->right, textOut, toText);
        }
    }

    bool IsSubTreeNode(UnqPtr<Node>& node, UnqPtr<Node>& lookFor) {
        if (cmp(node->val, lookFor->val) != 0) return false;  // вершины не совпали
        if (lookFor->left.isNull()) {
            if (!(node->left.isNull())) return false;
        } else {
            if (node->left.isNull()) return false;
            if (!IsSubTreeNode(node->left, lookFor->left)) return false;
        }
        if (lookFor->right.isNull()) {
            if (!(node->right.isNull())) return false;
        } else {
            if (node->right.isNull()) return false;
            if (!IsSubTreeNode(node->right, lookFor->right)) return false;
        }
        return true;
    }
public:
    BinaryTree(): head(UnqPtr<Node>()) {
        cmp = [&](T a, T b) {
            if (a == b) return 0;
            if (a < b) return -1;
            return 1;
        };
    }

    BinaryTree(std::function<int(T, T)> cmp): head(UnqPtr<Node>()), cmp(cmp) {}

    BinaryTree(BinaryTree<T>& tree): cmp(tree.cmp) {
        auto append = [&](T item) {Insert(item);};
        tree.Traverse(tree.head, append, ARBITRARY_ORDER);
    }

    BinaryTree(BinaryTree<T>&& tree): head(std::move(tree.head)), cmp(tree.cmp) {}

    ~BinaryTree() {
        head = UnqPtr<Node>();
    }

    /*void Insert(T item) {
        if (head.isNull()) {
            Add(item, head);
            return;
        }
        UnqPtr<Node>* parent = &head;
        bool finished = false;
        int compared;
        while (!finished) {
            compared = cmp(item, (*parent)->val);
            if (compared == 0) return;  // повторяющееся значение
            if (compared == -1) {
                finished = (*parent)->left.isNull();
                if (finished) {
                    ((*parent)->height)++;
                    Add(item, (*parent)->left);
                } else {
                    parent = &((*parent)->left);
                }
            } else {
                finished = (*parent)->right.isNull();
                if (finished) {
                    ((*parent)->height)++;
                    Add(item, (*parent)->right);
                } else {
                    parent = &((*parent)->right);
                }
            }
        }
        Balance();
    }*/

    void Insert(T item) {
        if (head.isNull()) {
            Add(item, head);
            return;
        }
        UnqPtr<Node>* parent = &head;
        bool finished = false;
        int compared;
        UnqPtr<UnqPtr<Node>*> toBalance = make_unq_array<UnqPtr<Node>*>(head->height);
        int index = 0;
        while (!finished) {
            compared = cmp(item, (*parent)->val);
            if (compared == 0) return;  // повторяющееся значение
            if (compared < 0) {
                toBalance[index] = parent;
                index++;
                finished = (*parent)->left.isNull();
                if (finished) {
                    ((*parent)->height)++;
                    Add(item, (*parent)->left);
                } else {
                    parent = &((*parent)->left);
                }
            } else {
                toBalance[index] = parent;
                index++;
                finished = (*parent)->right.isNull();
                if (finished) {
                    ((*parent)->height)++;
                    Add(item, (*parent)->right);
                } else {
                    parent = &((*parent)->right);
                }
            }
        }
        Balance(toBalance, index);
    }

    bool Search(T item) {
        return SearchNode(item, head) != nullptr;
    }

    /*void Delete(T item) {
        UnqPtr<Node>* node = SearchNode(item, head);
        if (node == nullptr) return;  // значения нет
        UnqPtr<Node> moveBuf;  // чтобы не стёрлось при перемещении из ребёнка в родителя
        if ((*node)->right.isNull()) {
            moveBuf = std::move((*node)->left);
            (*node) = std::move(moveBuf);
        } else {
            UnqPtr<Node> leftBranchBuf = std::move((*node)->left);
            moveBuf = std::move((*node)->right);
            (*node) = std::move(moveBuf);
            (*node)->left = std::move(leftBranchBuf);
        }
        Balance();
    }*/

    void Delete(T item) {
        UnqPtr<UnqPtr<Node>*> toBalance;
        int size;
        UnqPtr<Node>* node = SearchNodeWToBalance(item, head, &toBalance, &size);
        if (node == nullptr) return;  // значения нет
        UnqPtr<Node> moveBuf;  // чтобы не стёрлось при перемещении из ребёнка в родителя
        if ((*node)->right.isNull()) {
            moveBuf = std::move((*node)->left);
            (*node) = std::move(moveBuf);
        } else {
            UnqPtr<Node> leftBranchBuf = std::move((*node)->left);
            moveBuf = std::move((*node)->right);
            (*node) = std::move(moveBuf);
            (*node)->left = std::move(leftBranchBuf);
        }
        updateNodeHeight(*(toBalance[size - 1]));
        Balance(toBalance, size);
    }

    BinaryTree<T> Map(std::function<T(T)> func, const char* order) {
        BinaryTree<T> result = BinaryTree<T>(cmp);
        auto append = [&](T val) {result.Insert(func(val));};
        Traverse(head, append, order);
        return result;
    }

    template <class U>
    BinaryTree<U> Map(std::function<U(T)> func, const char* order) {
        auto cmpU = [&](T a, T b) {
            if (a == b) return 0;
            if (a < b) return -1;
            return 1;
        };
        BinaryTree<U> result = BinaryTree<T>(cmpU);
        auto append = [&](T val) {result.Insert(func(val));};
        Traverse(head, append, order);
        return result;
    }

    template <class U>
    BinaryTree<U> Map(std::function<U(T)> func, const char* order, std::function<int(U, U)> cmpU) {
        BinaryTree<U> result = BinaryTree<T>(cmpU);
        auto append = [&](T val) {result.Insert(func(val));};
        Traverse(head, append, order);
        return result;
    }

    BinaryTree<T> Where(std::function<bool(T)> func, const char* order) {
        BinaryTree<T> result = BinaryTree<T>(cmp);
        auto append = [&](T val) {if (func(val)) result.Insert(val);};
        Traverse(head, append, order);
        return result;
    }

    T Reduce(std::function<T(T, T)> func, T initial, const char* order) {
        auto calculate = [&](T val) {initial = func(initial, val);};
        Traverse(head, calculate, order);
        return initial;
    }

    template <class U>
    U Reduce(std::function<U(U, T)> func, U initial, const char* order) {
        auto calculate = [&](T val) {initial = func(initial, val);};
        Traverse(head, calculate, order);
        return initial;
    }

    std::string ToString(std::function<std::string(T)> toText, const char* order) {
        std::ostringstream textOut;
        auto output = [&](T val) {textOut << toText(val) << " ";};
        Traverse(head, output, order);
        return textOut.str();
    }

    std::string ToStringInPairs(std::function<std::string(T)> toText) {
        std::ostringstream textOut;
        ToStringPair(head, textOut, toText);
        return textOut.str();
    }

    void FromString(std::string text, std::function<T(std::string)> fromText) {
        Reset();
        std::istringstream textIn(text);
        std::string buf;
        T val;
        while (textIn >> buf) {
            val = fromText(buf);
            Insert(val);
        }
    }

    void FromStringInPairs(std::string text, std::function<T(std::string)> fromText) {
        Reset();
        int length = text.size();
        int bufLength;
        std::istringstream textIn(text);
        std::string buf;
        T val;
        while (!textIn.eof()) {
            textIn.ignore(length, '{');
            if (!(textIn >> buf)) return;  // строка кончилась
            if (head.isNull()) {
                val = fromText(buf);
                Insert(val);
            }
            textIn >> buf;
            if (buf != ":") throw std::invalid_argument("Incorrect string format");
            if (!(textIn >> buf)) throw std::invalid_argument("Incorrect string format");  // нет ребёнка в паре
            bufLength = buf.size();
            if (bufLength < 3) throw std::invalid_argument("Incorrect string format");  // нет },
            if (buf[bufLength - 2] != '}' || buf[bufLength - 1] != ',') {
                throw std::invalid_argument("Incorrect string format");
            }
            buf.erase(bufLength - 2, bufLength - 1);
            val = fromText(buf);
            Insert(val);
        }
    }

    BinaryTree<T> SubTree(T root) {
        UnqPtr<Node>* rootNodePtr = SearchNode(root, head);
        if (rootNodePtr == nullptr) throw std::invalid_argument("No root with given value");
        BinaryTree<T> result = BinaryTree<T>(cmp);
        auto append = [&](T val) {result.Insert(val);};
        Traverse(*rootNodePtr, append, ARBITRARY_ORDER);
        return result;
    }

    bool IsSubTree(BinaryTree<T>& subtree) {  // подаётся предполагаемое поддерево
        UnqPtr<Node>* rootNodePtr = SearchNode(subtree.head->val, head);
        if (rootNodePtr == nullptr) return false;
        return IsSubTreeNode(*rootNodePtr, subtree.head);
    }

    BinaryTree<T> operator=(BinaryTree<T>& tree) {
        head = UnqPtr<T>();
        auto append = [&](T val) {Insert(val);};
        tree.Traverse(tree.head, append, ARBITRARY_ORDER);
        cmp = tree.cmp;
        return *this;
    }

    BinaryTree<T> operator=(BinaryTree<T>&& tree) {
        head = std::move(tree.head);
        cmp = tree.cmp;
        return *this;
    }

    bool operator==(BinaryTree<T>& tree) {
        // Может быть небольшой перекос балансировки, поэтому сравнение не "в лоб"
        auto countReduce = [&](int initial, T val) {return ++initial;};
        if (Reduce(countReduce, 1, ARBITRARY_ORDER) != tree.Reduce(countReduce, 1, ARBITRARY_ORDER)) {
            return false;
        }
        auto containsReduce = [&](bool initial, T val) {return initial && tree.Search(val);};
        return Reduce(containsReduce, true, ARBITRARY_ORDER);
    }
};

#endif // BINARYTREE_H

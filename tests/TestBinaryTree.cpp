#include <string>
#include <sstream>
#include <iostream>
#include <QTest>
#include "..\include\BinaryTree.h"

#define RANGE_FROM 2
#define RANGE_TO 21
#define STEP 2

class TestBinaryTree: public QObject {
    Q_OBJECT
private:
    BinaryTree<int> tree;

    static int intCmp(int a, int b) {
        if (a == b) return 0;
        if (a < b) return -1;
        return 1;
    }

    static int countReduce(int initial, int x) {return ++initial;}

    static int intMap(int x) {return x * 2;}

    static bool intWhere(int x) {return x % 3 == 0;}

    static int intReduce(int initial, int x) {return initial + x;}

    static std::string intToString(int x) {
        std::ostringstream out;
        out << x;
        return out.str();
    }

    static int intFromString(std::string str) {
        std::istringstream in(str);
        int x;
        in >> x;
        return x;
    }
private slots:
    void initTestCase() {
        tree = BinaryTree<int>();
        for (int item = RANGE_FROM; item < RANGE_TO; item += STEP) {
            tree.Insert(item);
        }
    }

    void insertSearch() {
        QCOMPARE(tree.Search(2), true);
        QCOMPARE(tree.Search(8), true);
        QCOMPARE(tree.Search(20), true);
        QCOMPARE(tree.Search(11), false);
        tree.Insert(11);
        QCOMPARE(tree.Search(11), true);
    }

    void deleteSearch() {
        tree.Delete(5);
        tree.Delete(11);
        QCOMPARE(tree.Search(5), false);
        QCOMPARE(tree.Search(11), false);
    }

    void map() {
        BinaryTree<int> mapped = tree.Map(intMap, "LCR");
        QCOMPARE(mapped.Reduce(countReduce, 0, "LCR"), RANGE_TO / STEP);  // количество
        for (int item = RANGE_FROM * 2; item < RANGE_TO * 2; item += STEP * 2) {
            QCOMPARE(mapped.Search(item), true);
        }
    }

    void where() {
        BinaryTree<int> sorted = tree.Where(intWhere, "LCR");
        for (int item = RANGE_FROM * 3; item < RANGE_TO; item += STEP * 3) {
            QCOMPARE(sorted.Search(item), true);
            QCOMPARE(sorted.Search(item - 2), false);
        }
    }

    void reduce() {
        QCOMPARE(tree.Reduce(intReduce, 0, "LCR"), 110);
    }

    void string() {
        std::string text = tree.ToString(intToString, "LCR");
        QCOMPARE(text, "2 4 6 8 10 12 14 16 18 20 ");
        BinaryTree<int> restored = BinaryTree<int>(intCmp);
        restored.FromString(text, intFromString);
        QCOMPARE(tree == restored, true);
    }

    void stringCLRprint() {
        std::string text = tree.ToString(intToString, "CLR");
        std::cout << "Tree in CLR order:\n" << text << "\n";
    }

    void stringPairs() {
        std::string text = tree.ToStringInPairs(intToString);
        BinaryTree<int> restored = BinaryTree<int>(intCmp);
        restored.FromStringInPairs(text, intFromString);
        QCOMPARE(tree == restored, true);
    }

    void stringPairsPrint() {
        std::string text = tree.ToStringInPairs(intToString);
        std::cout << "Tree in pairs:\n" << text << "\n";
    }

    void subtrees() {
        BinaryTree<int> branch2 = tree.SubTree(2);
        BinaryTree<int> branch12 = tree.SubTree(12);
        QVERIFY_THROWS_EXCEPTION(std::invalid_argument, tree.SubTree(5));
        QCOMPARE(tree.IsSubTree(branch2), true);
        QCOMPARE(tree.IsSubTree(branch12), true);
    }

    void nonSubtrees() {
        BinaryTree<int> other = BinaryTree<int>(intCmp);
        other.Insert(5);
        QCOMPARE(tree.IsSubTree(other), false);
    }
};

QTEST_MAIN(TestBinaryTree)
#include "TestBinaryTree.moc"
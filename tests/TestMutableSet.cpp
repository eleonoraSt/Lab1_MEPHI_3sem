#include <iostream>
#include <QTest>
#include "..\include\MutableSet.h"

class TestMutableSet: public QObject {
    Q_OBJECT
private:
    ISet<int>* set;

    static int intMap(int x) {return x / 2;}

    static bool intWhere(int x) {return x % 4 == 0;}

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
        int sourceArray[] = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};
        set = new MutableSet<int>(sourceArray, 10);
    }

    void getCount() {
        QCOMPARE(set->GetCount(), 10);
    }

    void isEmpty() {
        QCOMPARE(set->IsEmpty(), false);
        MutableSet<int> empty;
        QCOMPARE(empty.IsEmpty(), true);
    }

    void hasElement() {
        QCOMPARE(set->HasElement(10), true);
        QCOMPARE(set->HasElement(15), false);
    }

    void minimalSubsetOf() {
        MutableSet<int> subset(12);
        QCOMPARE(subset.IsSubsetOf(set), true);
        MutableSet<int> notSubset(11);
        QCOMPARE(notSubset.IsSubsetOf(set), false);
    }

    void biggerSubsetOf() {
        int subsetSource[] = {2, 6, 20};
        MutableSet<int> subset(subsetSource, 3);
        QCOMPARE(subset.IsSubsetOf(set), true);
        int notSubsetSource[] = {4, 5};
        MutableSet<int> notSubset(notSubsetSource, 2);
        QCOMPARE(notSubset.IsSubsetOf(set), false);
    }

    void unionSubset() {
        MutableSet<int> old(*static_cast<MutableSet<int>*>(set));
        MutableSet<int> subset(6);
        QCOMPARE(set->Union(&subset)->GetCount(), 10);
    }

    void unionNotSubset() {
        MutableSet<int> old(*static_cast<MutableSet<int>*>(set));
        int source[] = {6, 7};
        MutableSet<int> notSubset(source, 2);
        set->Union(&notSubset);
        QCOMPARE(set->GetCount(), 11);
        QCOMPARE(old.IsSubsetOf(set), true);
        QCOMPARE(old.IsSubsetOf(set), true);
        delete set;
        set = new MutableSet<int>(old);
    }

    void intersectNoOverlap() {
        MutableSet<int> old(*static_cast<MutableSet<int>*>(set));
        MutableSet<int> noOverlap(3);
        set->Intersect(&noOverlap);
        QCOMPARE(set->IsEmpty(), true);
        delete set;
        set = new MutableSet<int>(old);
    }

    void intersectOverlap() {
        MutableSet<int> old(*static_cast<MutableSet<int>*>(set));
        int source[] = {2, 4, 5};
        MutableSet<int> overlap(source, 3);
        set->Intersect(&overlap);
        QCOMPARE(set->GetCount(), 2);
        QCOMPARE(set->IsSubsetOf(&old), true);
        QCOMPARE(set->IsSubsetOf(&overlap), true);
        delete set;
        set = new MutableSet<int>(old);
    }

    void differenceEqual() {
        MutableSet<int> sameSet(*static_cast<MutableSet<int>*>(set));
        set->Difference(&sameSet);
        QCOMPARE(set->IsEmpty(), true);
        delete set;
        set = new MutableSet<int>(sameSet);
    }

    void differenceNotEqual() {
        MutableSet<int> old(*static_cast<MutableSet<int>*>(set));
        int source[] = {6, 7};
        MutableSet<int> detract(source, 2);
        set->Difference(&detract);
        QCOMPARE(set->GetCount(), 9);
        QCOMPARE(set->IsSubsetOf(&old), true);
        delete set;
        set = new MutableSet<int>(old);
    }

    void map() {
        MutableSet<int>* mapped = static_cast<MutableSet<int>*>(set->Map(intMap));
        QCOMPARE(mapped->GetCount(), 10);
        for (int item = 1; item < 11; item++) {
            QCOMPARE(mapped->HasElement(item), true);
        }
        delete mapped;
    }

    void where() {
        MutableSet<int>* sorted = static_cast<MutableSet<int>*>(set->Where(intWhere));
        QCOMPARE(sorted->GetCount(), 5);
        for (int item = 4; item < 21; item += 4) {
            QCOMPARE(sorted->HasElement(item), true);
        }
        delete sorted;
    }

    void reduce() {
        QCOMPARE(set->Reduce(intReduce, 0), 110);
    }

    void string() {
        std::string text = set->ToString(intToString);
        MutableSet<int> restored;
        restored.FromString(text, intFromString);
        QCOMPARE(*set == restored, true);
    }

    void stringPrint() {
        std::string text = set->ToString(intToString);
        std::cout << "Set in text form:\n" << text << "\n";
    }

    void cleanupTestCase() {
        delete set;
    }
};

QTEST_MAIN(TestMutableSet)
#include "TestMutableSet.moc"

//#include <iostream>
#include <QTest>
#include "..\include\MutableSet.h"

void timeTest(ISet<long>* set, long range) {
    MutableSet<long>* append;
    for (long element = 0; element < range; element++) {
        append = new MutableSet<long>(element);
        set->Union(append);
        delete append;
    }
}

class TestBenchmark: public QObject {
    Q_OBJECT
private:
    ISet<long>* set;
private slots:
    void initTest() {
        set = new MutableSet<long>();
    }

    void benchmark_1e4() {
        QBENCHMARK {
            timeTest(set, 10000);
        }
    }

    void benchmark_1e5() {
        QBENCHMARK {
            timeTest(set, 100000);
        }
    }

    void benchmark_1e6() {
        QBENCHMARK {
            timeTest(set, 1000000);
        }
    }

    void benchmark_1e7() {
        QBENCHMARK {
            timeTest(set, 10000000);
        }
    }

    void cleanupTest() {
        delete set;
    }
};

void initMain() {
    qputenv("QTEST_FUNCTION_TIMEOUT", "1800000");
}

//QTEST_MAIN(TestBenchmark)
int main(int argc, char* argv[]) {
    //QByteArray howLongIsTimeout = qgetenv("QTEST_FUNCTION_TIMEOUT");
    //std::cout << howLongIsTimeout.toStdString() << "\n";

    qputenv("QTEST_FUNCTION_TIMEOUT", "1800000");

    //howLongIsTimeout = qgetenv("QTEST_FUNCTION_TIMEOUT");
    //std::cout << howLongIsTimeout.toStdString() << "\n";

    QCoreApplication app(argc, argv);
    TestBenchmark testInstance;
    return QTest::qExec(&testInstance, argc, argv);
}
#include "Benchmark.moc"

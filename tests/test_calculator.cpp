#include "calc/CalculatorEngine.hpp"
#include "calc/HistoryList.hpp"
#include "calc/Operations.hpp"
#include <cmath>
#include <cstdio>
#include <gtest/gtest.h>
#include <string>

namespace {
constexpr double PI = 3.14159265358979323846;
constexpr double E  = 2.71828182845904523536;
} // namespace

TEST(BinaryOperationsTest, ArithmeticAndDivisionByZero) {
    BinaryOperation add(BinaryOperation::Add);
    BinaryOperation sub(BinaryOperation::Sub);
    BinaryOperation mul(BinaryOperation::Mul);
    BinaryOperation div(BinaryOperation::Div);
    BinaryOperation powOp(BinaryOperation::Pow);

    EXPECT_EQ(add.arity(), 2);
    EXPECT_NEAR(add.execute({2.0, 3.0}), 5.0, 1e-9);
    EXPECT_NEAR(sub.execute({10.0, 4.0}), 6.0, 1e-9);
    EXPECT_NEAR(mul.execute({3.0, 5.0}), 15.0, 1e-9);
    EXPECT_NEAR(div.execute({12.0, 3.0}), 4.0, 1e-9);
    EXPECT_NEAR(div.execute({12.0, 0.0}), 0.0, 1e-9);
    EXPECT_NEAR(powOp.execute({2.0, 4.0}), 16.0, 1e-9);
}

TEST(UnaryLogTaylorTest, LnLog10Log2AndDomainErrors) {
    UnaryOperation ln(UnaryOperation::Ln);
    UnaryOperation log10(UnaryOperation::Log10);
    UnaryOperation log2(UnaryOperation::Log2);

    EXPECT_EQ(ln.arity(), 1);
    EXPECT_NEAR(ln.execute({1.0}), 0.0, 1e-5);
    EXPECT_NEAR(ln.execute({E}), 1.0, 1e-5);
    EXPECT_NEAR(ln.execute({-5.0}), 0.0, 1e-9);  

    EXPECT_NEAR(log10.execute({100.0}), 2.0, 1e-4);
    EXPECT_NEAR(log10.execute({0.0}), 0.0, 1e-9);  

    EXPECT_NEAR(log2.execute({8.0}), 3.0, 1e-5);
    EXPECT_NEAR(log2.execute({-2.0}), 0.0, 1e-9);
}

TEST(UnaryTrigTaylorTest, DirectTrigAndSingularities) {
    UnaryOperation sinOp(UnaryOperation::Sin);
    UnaryOperation cosOp(UnaryOperation::Cos);
    UnaryOperation tanOp(UnaryOperation::Tan);
    UnaryOperation cotOp(UnaryOperation::Cot);
    UnaryOperation secOp(UnaryOperation::Sec);
    UnaryOperation cscOp(UnaryOperation::Csc);

    EXPECT_NEAR(sinOp.execute({0.0}), 0.0, 1e-9);
    EXPECT_NEAR(sinOp.execute({PI / 6.0}), 0.5, 1e-6);
    EXPECT_NEAR(cosOp.execute({0.0}), 1.0, 1e-9);
    EXPECT_NEAR(cosOp.execute({PI / 3.0}), 0.5, 1e-6);
    EXPECT_NEAR(tanOp.execute({PI / 4.0}), 1.0, 1e-6);
    EXPECT_NEAR(cotOp.execute({PI / 4.0}), 1.0, 1e-6);
    EXPECT_NEAR(secOp.execute({0.0}), 1.0, 1e-6);
    EXPECT_NEAR(cscOp.execute({PI / 2.0}), 1.0, 1e-6);

    EXPECT_NEAR(tanOp.execute({PI / 2.0}), 0.0, 1e-9);
    EXPECT_NEAR(cotOp.execute({0.0}), 0.0, 1e-9);
}

TEST(UnaryInverseTrigTest, InverseTrigAndDomainErrors) {
    UnaryOperation asinOp(UnaryOperation::Asin);
    UnaryOperation acosOp(UnaryOperation::Acos);
    UnaryOperation atanOp(UnaryOperation::Atan);
    UnaryOperation acotOp(UnaryOperation::Acot);
    UnaryOperation asecOp(UnaryOperation::Asec);
    UnaryOperation acscOp(UnaryOperation::Acsc);

    EXPECT_NEAR(asinOp.execute({0.5}), PI / 6.0, 1e-4);
    EXPECT_NEAR(acosOp.execute({0.5}), PI / 3.0, 1e-4);
    EXPECT_NEAR(atanOp.execute({1.0}), PI / 4.0, 1e-2);
    EXPECT_NEAR(acotOp.execute({1.0}), PI / 4.0, 1e-2);
    EXPECT_NEAR(asecOp.execute({2.0}), PI / 3.0, 1e-2);
    EXPECT_NEAR(acscOp.execute({2.0}), PI / 6.0, 1e-2);

    EXPECT_NEAR(asinOp.execute({2.0}), 0.0, 1e-9);
    EXPECT_NEAR(acosOp.execute({-2.0}), 0.0, 1e-9);
    EXPECT_NEAR(asecOp.execute({0.5}), 0.0, 1e-9);
    EXPECT_NEAR(acscOp.execute({-0.5}), 0.0, 1e-9);
}

TEST(UnaryHyperbolicTest, HyperbolicFunctions) {
    UnaryOperation sinhOp(UnaryOperation::Sinh);
    UnaryOperation coshOp(UnaryOperation::Cosh);
    UnaryOperation tanhOp(UnaryOperation::Tanh);
    UnaryOperation cothOp(UnaryOperation::Coth);
    UnaryOperation sechOp(UnaryOperation::Sech);
    UnaryOperation cschOp(UnaryOperation::Csch);

    EXPECT_NEAR(sinhOp.execute({0.0}), 0.0, 1e-9);
    EXPECT_NEAR(coshOp.execute({0.0}), 1.0, 1e-9);
    EXPECT_NEAR(tanhOp.execute({0.0}), 0.0, 1e-9);
    EXPECT_NEAR(sechOp.execute({0.0}), 1.0, 1e-9);
    EXPECT_NEAR(cothOp.execute({1.0}), std::cosh(1.0) / std::sinh(1.0), 1e-6);
    EXPECT_NEAR(cschOp.execute({1.0}), 1.0 / std::sinh(1.0), 1e-6);

    EXPECT_NEAR(cothOp.execute({0.0}), 0.0, 1e-9);
    EXPECT_NEAR(cschOp.execute({0.0}), 0.0, 1e-9);
}

TEST(HistoryListTest, PushFindRemovePopClear) {
    DoublyLinkedList<int> list;
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);

    list.pushBack(10);
    list.pushBack(20);
    list.pushBack(30);
    EXPECT_EQ(list.size(), 3);
    EXPECT_FALSE(list.empty());

    int found = 0;
    EXPECT_TRUE(list.findIf([](int x) { return x == 20; }, found));
    EXPECT_EQ(found, 20);

    EXPECT_TRUE(list.removeIf([](int x) { return x == 20; }));
    EXPECT_EQ(list.size(), 2);
    EXPECT_FALSE(list.findIf([](int x) { return x == 20; }, found));

    EXPECT_TRUE(list.popBack());
    EXPECT_EQ(list.size(), 1);

    list.clear();
    EXPECT_TRUE(list.empty());
}

TEST(CalculatorEngineTest, RunHistoryTextAndBinaryIo) {
    CalculatorEngine engine;
    EXPECT_NEAR(engine.runOperation("add", {2.0, 3.0}), 5.0, 1e-9);
    EXPECT_NEAR(engine.runOperation("ln", {1.0}), 0.0, 1e-9);

    EXPECT_TRUE(engine.hasUsedOperation("add"));
    EXPECT_TRUE(engine.hasUsedOperation("ln"));
    EXPECT_EQ(engine.history().size(), 2U);
    EXPECT_EQ(engine.customHistorySize(), 2);
    EXPECT_FALSE(engine.listOperationsSorted().empty());

    const std::string txtPath = "gtest_history.txt";
    const std::string binPath = "gtest_history.bin";

    engine.saveText(txtPath);
    CalculatorEngine loadedTxt;
    loadedTxt.loadText(txtPath);
    ASSERT_EQ(loadedTxt.history().size(), 2U);
    EXPECT_NEAR(loadedTxt.history()[0].result, 5.0, 1e-9);

    engine.saveBinary(binPath);
    CalculatorEngine loadedBin;
    loadedBin.loadBinary(binPath);
    ASSERT_EQ(loadedBin.history().size(), 2U);
    EXPECT_NEAR(loadedBin.history()[1].result, 0.0, 1e-9);

    std::remove(txtPath.c_str());
    std::remove(binPath.c_str());
}
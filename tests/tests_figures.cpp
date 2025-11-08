#include <gtest/gtest.h>
#include <memory>
#include <cmath>
#include "pentagon.h"
#include "hexagon.h"
#include "octagon.h"
#include "array.h"

using PentD = Pentagon<double>;
using HexD  = Hexagon<double>;
using OctD  = Octagon<double>;
using FigD  = Figure<double>;

TEST(PolygonTest, HexagonAreaUnit) {
    HexD h(Point<double>{0.0, 0.0}, 1.0);
    double s = static_cast<double>(h);
    double s_theor = 3.0 * std::sqrt(3.0) / 2.0;
    EXPECT_NEAR(s, s_theor, 1e-2);
}

TEST(PolygonTest, CenterNearInput) {
    PentD p(Point<double>{2.0, -1.0}, 3.0);
    auto c = p.Center();
    EXPECT_NEAR(c.x, 2.0, 1e-3);
    EXPECT_NEAR(c.y, -1.0, 1e-3);
}

TEST(PolygonTest, EqualityByAreaAndCenter) {
    PentD p1(Point<double>{0.0, 0.0}, 2.0);
    PentD p2(Point<double>{0.0, 0.0}, 2.0);
    EXPECT_TRUE(p1.IsEqual(p2));
    EXPECT_TRUE(p1 == p2);
}

TEST(ArrayTest, SharedPtrArraySumAndErase) {
    Array<std::shared_ptr<FigD>> a;

    auto p1 = std::make_shared<PentD>(Point<double>{0.0, 0.0}, 1.0);
    auto p2 = std::make_shared<HexD>(Point<double>{1.0, 1.0}, 1.0);

    a.PushBack(p1);
    a.PushBack(p2);

    double s_before = SumAreasPtrs(a);
    EXPECT_GT(s_before, 0.0);

    a.Erase(0);
    EXPECT_EQ(a.Size(), 1u);

    double s_after = SumAreasPtrs(a);
    EXPECT_NEAR(s_after, static_cast<double>(*p2), 1e-6);
}

TEST(ArrayTest, ValueArrayOctagon) {
    Array<OctD> a;
    OctD o1(Point<double>{0.0, 0.0}, 1.0);
    OctD o2(Point<double>{1.0, 1.0}, 2.0);

    a.PushBack(o1);
    a.PushBack(o2);

    double s = SumAreasValues(a);
    EXPECT_GT(s, static_cast<double>(o1));
    EXPECT_GT(s, static_cast<double>(o2));
}
